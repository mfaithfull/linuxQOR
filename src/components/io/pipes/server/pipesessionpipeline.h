// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipes/server/pipesessionpipeline.md

#ifndef QOR_PP_H_COMPONENTS_PIPE_SESSION_PIPELINE
#define QOR_PP_H_COMPONENTS_PIPE_SESSION_PIPELINE

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/protocol.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipesource.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipesink.h"

namespace qor{ namespace io{ namespace components {

    class PipeSessionPipeline : public pipeline::Pipeline
    {
    public:

        PipeSessionPipeline(
            ref_of<io::Pipe>::type pipe,
            ref_of<async::Context::Session>::type ioSession,
            ref_of<pipeline::Protocol>::type protocol
        ) : m_filter(protocol->GetNewRequestFilter()), m_pipe(pipe), m_ioSession(ioSession), m_pipeSessionConnector(m_pipe, m_ioSession)
        {
            //Setup the pipeline
            SetFlowMode(pipeline::Element::FlowMode::Push);

            //The source comes from the pipe connector and uses the protocol filter as it's write buffer
            m_pipeSource.SetPlug(&m_pipeSessionConnector);
            SetSource(&m_pipeSource, m_filter.operator->());

            //The sink goes back to the pipe connector and uses the protocol filter as it's read buffer
            m_pipeSink.SetPlug(&m_pipeSessionConnector);
            SetSink(&m_pipeSink, m_filter.operator->());

            //Connect the source and the sink
            m_pipeSource.SetSink(&m_pipeSink);
            m_pipeSink.SetSource(&m_pipeSource);

            //Connect the pipe session. In practice this is a no-op as we are
            //passed an already connected pipe instance.
            m_pipeSessionConnector.Connect();
        }

        virtual ~PipeSessionPipeline()
        {
            m_pipeSessionConnector.Disconnect();
        }

        //Whether the protocol filter wants the pipe kept open for another
        //exchange after the last request it handled.
        bool KeepAlive() const
        {
            return m_filter->KeepAlive();
        }

        //Whether the protocol filter still has response output to produce
        //that has not reached the pipe (D77).
        bool HasPendingOutput() const
        {
            return m_filter->HasPendingOutput() || m_filter->ReadCapacity() > 0;
        }

        //Drain a streaming response before reading again from the client:
        //a body larger than the filter buffer spans several pumps, and a
        //normal pump would block on the pipe instead of flushing it.
        virtual pipeline::FlowState PumpSome(size_t& unitsPumped) override
        {
            if(HasPendingOutput())
            {
                if(m_filter->HasPendingOutput())
                {
                    m_filter->ProducePendingOutput();
                }
                size_t toWrite = m_filter->ReadCapacity();
                if(toWrite == 0)
                {
                    unitsPumped = 0;
                    return pipeline::FlowState::Ok;
                }
                size_t unitsWritten = toWrite;
                pipeline::FlowState flowState = m_pipeSink.Write(unitsWritten, toWrite);
                unitsPumped = unitsWritten;
                return flowState;
            }
            return pipeline::Pipeline::PumpSome(unitsPumped);
        }

    private:

        ref_of<pipeline::InlineFilter<byte>>::type m_filter;
        ref_of<io::Pipe>::type m_pipe;
        ref_of<async::Context::Session>::type m_ioSession;
        PipeConnector m_pipeSessionConnector;
        PipeSource m_pipeSource;
        PipeSink m_pipeSink;

    };

}}}//qor::io::components

#endif//QOR_PP_H_COMPONENTS_PIPE_SESSION_PIPELINE
