// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/socketconnector/socketsource.md

#ifndef QOR_PP_H_COMPONENTS_PIPELINE_SOURCES_SOCKET
#define QOR_PP_H_COMPONENTS_PIPELINE_SOURCES_SOCKET

#include "src/framework/data/pipeline/iosource.h"
#include "socketconnector.h"

namespace qor{ namespace io{ namespace network{ namespace components{ 

    class qor_pp_module_interface_gcc(QOR_SOCKETCONNECTOR) SocketSource : public pipeline::iosource<SocketConnector>
    {
    
    public:

        qor_pp_module_interface(QOR_SOCKETCONNECTOR) SocketSource();
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual ~SocketSource();

        qor_pp_module_interface(QOR_SOCKETCONNECTOR) task<int32_t> ReadBytesAsync(byte* space, size_t bytesToRead);

    protected:

        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual size_t ReadBytes(byte* data, size_t bytesToRead);
       
    };

}}}}//qor::io::network::components

#endif//QOR_PP_H_COMPONENTS_PIPELINE_SOURCES_SOCKET
