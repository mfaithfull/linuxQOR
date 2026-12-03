// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/pipeconnector/pipeconnector.md

#include "src/configuration/configuration.h"

#include "src/platform/platform.h"
#include "src/framework/io/filesystem/ifilesystem.h"
#include "pipeconnector.h"
#include "pipesink.h"
#include "pipesource.h"

namespace qor{ namespace io { namespace components{

    PipeConnector::PipeConnector() : Plug()
    {
        m_name = "";
        m_sink = new_ref<PipeSink>();
        m_source = new_ref<PipeSource>();
        m_sink->SetPlug(this);
        m_source->SetPlug(this);
    }

    PipeConnector::PipeConnector(
        ref_of<io::Pipe>::type connectedPipe,
        ref_of<async::Context::Session>::type session
        ) : PipeConnector()
    {
        m_pipe = connectedPipe;
        m_Session = session;
        m_connected = true;
    }

    PipeConnector::~PipeConnector() noexcept
    {
        if (m_connected)
        {
            PipeConnector::Disconnect();
        }
    }

    qor::pipeline::Element* PipeConnector::GetSink() const
    {
        return m_sink;
    }

    qor::pipeline::Element* PipeConnector::GetSource() const
    {
        return m_source;
    }

    bool PipeConnector::Connect()
    {
        if(m_pipe.IsNull())
        {
            //Client role: open the named pipe through the framework factory,
            //then enroll the handle on the session when one is attached.
            m_connected = ConnectToName(m_name);
            if(m_connected && m_Session.IsNotNull())
            {
                m_Session->Enroll(*m_pipe);
            }
        }
        else if(m_Session.IsNotNull())
        {
            //Server role: the platform factory already created the pipe
            //instance; drive the async connect seam on the attached session.
            m_connected = sync_wait(m_Session->Connect(m_pipe, CancellationToken())) == 0;
        }
        return m_connected;
    }

    bool PipeConnector::ConnectToName(const std::string& name)
    {
        filesystem::PipeIndex index(filesystem::Path("\\\\.\\pipe"), name);
        m_pipe = io::Pipe::Open(index, OpenFor::ReadWrite, io::Pipe::cClientOpen | (m_Session.IsNotNull() ? WithFlags::NonBlock : 0));
        m_connected = m_pipe.IsNotNull();
        m_isClient = m_connected;
        return m_connected;
    }

    void PipeConnector::Disconnect()
    {
        if(m_connected && m_pipe.IsNotNull())
        {
            if(!m_isClient)
            {
                m_pipe->Disconnect();
            }
            m_pipe.Dispose();
            m_connected = false;
        }
    }

    int64_t PipeConnector::Read(byte* buffer, size_t byteCount, int64_t offset)
    {
        return m_pipe.IsNotNull() ? m_pipe->Read(buffer, byteCount, offset) : 0;
    }

    int64_t PipeConnector::Write(byte* buffer, size_t byteCount, int64_t offset)
    {
        return m_pipe.IsNotNull() ? m_pipe->Write(buffer, byteCount, offset) : 0;
    }

    task<int> PipeConnector::AsyncRead(const async::Interface& ioContext, byte* buffer, size_t byteCount, off_t offset)
    {
        if(m_pipe.IsNull())
        {
            co_return 0;
        }
        co_return co_await m_pipe->AsyncRead(ioContext, buffer, byteCount, offset);
    }

    task<int> PipeConnector::AsyncWrite(const async::Interface& ioContext, byte* buffer, size_t byteCount, off_t offset)
    {
        if(m_pipe.IsNull())
        {
            co_return 0;
        }
        co_return co_await m_pipe->AsyncWrite(ioContext, buffer, byteCount, offset);
    }

}}}//qor::io::components
