// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexservicefilter.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXSERVICEFILTER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXSERVICEFILTER

#include <string>
#include <vector>

#include "src/configuration/configuration.h"
#include "src/framework/data/pipeline/inlinefilter.h"
#include "obexhandler.h"
#include "obexrequest.h"
#include "obexresponse.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //Server side OBEX filter. Owns packet framing (length prefixed packets),
    //the connection and operation state machine, PUT body reassembly, handler
    //dispatch and response generation including streaming a large GET body
    //across pumps. Transport agnostic: it is driven by the pipeline source and
    //sink buffers and never touches sockets.

    class qor_pp_module_interface_gcc(QOR_OBEX) ObExServiceFilter : public qor::pipeline::InlineFilter<qor::byte>
    {
    public:

        //A null handler is defaulted to the interface instance so dispatch is
        //uniform and unimplemented operations answer the interface defaults.
        qor_pp_module_interface(QOR_OBEX) ObExServiceFilter(size_t itemCount = 16384, qor::ref_of<IOBexHandler>::type handler = qor::ref_of<IOBexHandler>::type());
        qor_pp_module_interface(QOR_OBEX) virtual ~ObExServiceFilter();
        qor_pp_module_interface(QOR_OBEX) virtual size_t WriteAcknowledge(size_t& itemCount) override;

        //Connection policy: true while the session is live, false once a
        //DISCONNECT, ABORT or fatal framing error has been answered.
        qor_pp_module_interface(QOR_OBEX) virtual bool KeepAlive() const override
        {
            return m_keepAlive;
        }

        //Streaming: a GET body larger than the sink buffer streams across pumps.
        qor_pp_module_interface(QOR_OBEX) virtual bool HasPendingOutput() const override
        {
            return m_pendingOffset < m_pendingBody.size();
        }
        qor_pp_module_interface(QOR_OBEX) virtual size_t ProducePendingOutput() override;

    private:

        void FeedCarry();
        void ProcessPackets();
        void ProcessPacket(const byte* packet, size_t length);
        bool ParsePayload(const byte* payload, size_t length, ObExRequest& request, bool& endOfBody);
        void HandleConnect(const ObExRequest& request, unsigned char version, unsigned char flags, unsigned long maxPacketLength);
        void HandlePut(const ObExRequest& request, bool endOfBody);
        void HandleGet(const ObExRequest& request);
        void HandleSetPath(const ObExRequest& request, unsigned char flags);
        void HandleDisconnect(const ObExRequest& request);
        void HandleAbort();
        void ResetOperation();
        void RespondError(unsigned char code);
        void EmitResponse(unsigned char code, const std::vector<ObExHeader>& headers);
        size_t EmitPacket(unsigned char opcodeOrCode, const byte* payload, size_t payloadLength);
        void EmitGetChunk();

        std::vector<byte> m_carry;
        std::vector<byte> m_pendingBody;
        size_t m_pendingOffset{0};
        std::vector<ObExHeader> m_pendingHeaders;
        bool m_pendingHeadersEmitted{false};
        bool m_keepAlive{true};
        //The session's current folder for folder browsing, relative to the
        //handler root; an empty string is the root. SETPATH moves it.
        std::string m_currentFolder;
        qor::ref_of<IOBexHandler>::type m_handler;
        bool m_putActive{false};
        std::vector<ObExHeader> m_putHeaders;
        std::vector<byte> m_putBody;
    };

}}}}//qor::components::protocols::obex

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXSERVICEFILTER