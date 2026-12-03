// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/pipeconnector/pipeconnector.md

#ifndef QOR_PP_H_COMPONENTS_PIPELINE_CONNECTIONS_PIPE
#define QOR_PP_H_COMPONENTS_PIPELINE_CONNECTIONS_PIPE

#include "src/qor/essentials/current/currentthread.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/framework/data/pipeline/connection.h"
#include "src/framework/io/async/context.h"

namespace qor{ namespace io{ namespace components{

    class qor_pp_module_interface_gcc(QOR_PIPECONNECTOR) PipeConnector : public pipeline::Plug
    {
    public:

		qor_pp_module_interface(QOR_PIPECONNECTOR) PipeConnector();
        qor_pp_module_interface(QOR_PIPECONNECTOR) PipeConnector(ref_of<io::Pipe>::type connectedPipe, ref_of<async::Context::Session>::type session);
		qor_pp_module_interface(QOR_PIPECONNECTOR) virtual ~PipeConnector() noexcept;

        //Plug interface
        qor_pp_module_interface(QOR_PIPECONNECTOR) virtual bool Connect();													//Device specific connection
        qor_pp_module_interface(QOR_PIPECONNECTOR) virtual void Disconnect(void);											//Device specific disconnection
        qor_pp_module_interface(QOR_PIPECONNECTOR) virtual qor::pipeline::Element* GetSink() const;
        qor_pp_module_interface(QOR_PIPECONNECTOR) virtual qor::pipeline::Element* GetSource() const;
        qor_pp_module_interface(QOR_PIPECONNECTOR) bool ConnectToName(const std::string& name);
        qor_pp_module_interface(QOR_PIPECONNECTOR) ref_of<async::Context::Session>::type GetSession() const { return m_Session; }

        qor_pp_module_interface(QOR_PIPECONNECTOR) int64_t Read(byte* buffer, size_t byteCount, int64_t offset = -1);
        qor_pp_module_interface(QOR_PIPECONNECTOR) int64_t Write(byte* buffer, size_t byteCount, int64_t offset = -1);
        qor_pp_module_interface(QOR_PIPECONNECTOR) task<int> AsyncRead(const async::Interface& ioContext, byte* buffer, size_t byteCount, off_t offset);
        qor_pp_module_interface(QOR_PIPECONNECTOR) task<int> AsyncWrite(const async::Interface& ioContext, byte* buffer, size_t byteCount, off_t offset);

	protected:

        std::string m_name;
        bool m_isClient{false};
        qor::ref_of<qor::pipeline::Sink>::type m_sink;
        qor::ref_of<qor::pipeline::Source>::type m_source;
        ref_of<async::Context::Session>::type m_Session;

    private:

        ref_of<io::Pipe>::type m_pipe;

    };

}}}//qor::io::components

#endif//QOR_PP_H_COMPONENTS_PIPELINE_CONNECTIONS_PIPE
