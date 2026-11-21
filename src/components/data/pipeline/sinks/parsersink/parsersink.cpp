// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdio>

#include "src/qor/flyers/error/error.h"
#include "parsersink.h"
#include "src/framework/data/pipeline/source.h"
#include "src/qor/flyers/interception/functioncontext.h"

namespace qor{ namespace pipeline{ namespace components{

    BaseParserSink::~BaseParserSink() = default;

    BaseParserSink::BaseParserSink() :
        m_parser(){ }


    qor::data::Parser& BaseParserSink::Parser()
    {
        return m_parser;
    }

    pipeline::FlowState BaseParserSink::Push(size_t& unitsWritten, size_t unitsToWrite)
    {
        qor_pp_ofcontext;
        pipeline::FlowState flowResult = pipeline::FlowState::Empty;
        if(unitsToWrite > 0)
        {
            pipeline::Buffer* buffer = GetBuffer();
            if(buffer)
            {
                unitsWritten = Parse();//Parse will read buffer incrementally through context
                if(unitsWritten > 0)
                {
                    flowResult = pipeline::FlowState::Ok;
                    OnWriteSuccess(unitsWritten);
                }
                else if(buffer->GetEOS())
                {
                    flowResult = pipeline::FlowState::EndOfStream;
                }
            }
            else
            {
                serious("No buffer on Parser Sink.");
                flowResult = pipeline::FlowState::Error;
            }
        }
        else
        {
            log::debug("Nothing to Push!");
        }
        return flowResult;
    }

    size_t BaseParserSink::Parse()
    {
        fatal("Empty base called. Please overrride bool Parse(byte*, size_t); in your BaseParserSink derived class.");
        return 0;
    }
}}}//qor::parser::components
