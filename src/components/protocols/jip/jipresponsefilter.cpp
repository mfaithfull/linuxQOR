// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipresponsefilter.md

#include "src/configuration/configuration.h"
#include "jipresponsefilter.h"
#include "src/components/data/formats/json/parser/states/_4/value.h"
#include "src/components/data/formats/json/parser/nodes/value.h"
#include "src/qor/flyers/error/error.h"

using namespace qor;
using namespace qor::components;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace jip {

    //Client side protocol filter

    JipResponseFilter::JipResponseFilter(size_t itemCount) :
        qor::pipeline::InlineFilter<qor::byte>(itemCount),
        m_codeBuffer(itemCount),
        m_codeContext(&m_codeBuffer),
        m_responseParser(&m_codeContext)
    {
        //D87: a self-delimiting JSON value is the message boundary, so the
        //initial step accepts any JSON value (batch array replies ride
        //through too).
        ref_of<json::value>::type valueState = new_ref<json::value>(&m_responseParser);
        m_responseParser.SetInitialStep(valueState);
    }

    JipResponseFilter::~JipResponseFilter() = default;

    size_t JipResponseFilter::WriteAcknowledge(size_t& itemCount)
    {
        m_sourceBuffer.WriteAcknowledge(itemCount);

        FeedParser();

        //Handle every complete JSON value sitting in the code buffer, not
        //just the first: one TCP segment can carry several responses, and the
        //filter must not wait for another Receive to see them.
        for(;;)
        {
            m_responseParser.Parse();

            if(!m_responseParser.IsComplete())
            {
                m_responseParser.DrainParse();

                //The JSON grammar's end-object/end-array carry a trailing ws
                //that parks in MORE_DATA when the value ends exactly at the
                //last fed code point, and ZeroOrMore only unwinds on
                //HasData() || IsFinal(). With the code buffer drained the
                //only thing left to resolve is that lookahead ambiguity, so
                //drive a final parse - a genuinely partial document stays
                //parked and is picked up by the next Parse, which clears the
                //final flag.
                bool finalParseAttempted = false;
                if(!m_responseParser.IsComplete() && !m_codeContext.HasData())
                {
                    m_responseParser.FinalParse();
                    finalParseAttempted = true;
                }

                //The client side answers nothing: a malformed stream just
                //stops here, and the facade that owns the connection decides
                //what to do with it.
                if(m_responseParser.IsInError() || (finalParseAttempted && !m_responseParser.IsComplete()))
                {
                    break;
                }

                if(!m_responseParser.IsComplete())
                {
                    break;
                }
            }

            auto popped = m_responseParser.PopNode();
            auto valueNode = popped.IsNotNull() ? popped.template AsRef<json::ValueNode>() : ref_of<json::ValueNode>::type();

            //A completed parse that does not yield a JSON value node is a
            //malformed document: final-parse can fabricate completion for a
            //truncated object, leaving a non-value node on the stack.
            if(valueNode.IsNull())
            {
                break;
            }

            ref_of<JipResponse>::type response = new_ref<JipResponse>();
            response->SetValue(valueNode->GetObject());
            m_lastResponse = response;
            m_complete = true;

            //D65: re-arm for the next message.
            m_responseParser.Reset();
            ref_of<json::value>::type valueState = new_ref<json::value>(&m_responseParser);
            m_responseParser.SetInitialStep(valueState);

            if(!m_codeContext.HasData())
            {
                break;
            }
        }

        //The InlineFilter contract reports through itemCount how many units the
        //filter placed in the sink buffer, so the pipeline pushes the response
        //size to the socket rather than the request size it read.
        itemCount = m_sinkBuffer.UnreadCount();

        return m_sourceBuffer.WriteCapacity();
    }

    //The JSON grammar matches uint32_t code points, so widen the byte stream
    //from the source buffer into the code buffer before parsing, as the
    //service filter does. The original wire bytes are forwarded to the sink
    //unchanged on the way through, before the source read is acknowledged,
    //so a caller pipeline still sees the response bytes on the stream.
    void JipResponseFilter::FeedParser()
    {
        for(;;)
        {
            size_t count = m_sourceBuffer.UnreadCount();
            if(count == 0)
            {
                return;
            }
            byte* data = m_sourceBuffer.ReadRequest(count);
            if(data == nullptr || count == 0)
            {
                return;
            }
            size_t moveCount = count;
            uint32_t* write = reinterpret_cast<uint32_t*>(m_codeBuffer.WriteRequest(moveCount));
            if(write != nullptr && moveCount > 0)
            {
                for(size_t i = 0; i < moveCount; ++i)
                {
                    write[i] = static_cast<uint32_t>(static_cast<unsigned char>(data[i]));
                }
                m_codeBuffer.WriteAcknowledge(moveCount);
            }
            if(moveCount > 0)
            {
                size_t sinkCount = moveCount;
                byte* space = m_sinkBuffer.WriteRequest(sinkCount);
                if(space != nullptr && sinkCount > 0)
                {
                    memcpy(space, data, sinkCount);
                    m_sinkBuffer.WriteAcknowledge(sinkCount);
                }
            }
            m_sourceBuffer.ReadAcknowledge(moveCount);
            if(moveCount == 0)
            {
                //The code buffer is full and the parser has made no room for more.
                return;
            }
        }
    }

}}}}//qor::components::protocols::jip
