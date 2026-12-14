// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexhandler.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXHANDLER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXHANDLER

#include "src/configuration/configuration.h"
#include "src/qor/memory/reference/reference.h"
#include "src/qor/flyers/error/errorbase.h"
#include "obexrequest.h"
#include "obexresponse.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //Handler seam for the OBEX server. OBEX opcodes are standardised rather
    //than user-defined method names, so a single interface with per-operation
    //methods is used instead of a name-keyed registry. The filter drives the
    //connection and operation state machine and calls the handler; the handler
    //fills the response model and the filter owns framing, validation, dispatch
    //and response generation. Concrete handlers are built with new_ref and held
    //in ref_of<IOBexHandler>.

    class qor_pp_module_interface_gcc(QOR_OBEX) IOBexHandler
    {
    public:

        virtual ~IOBexHandler() = default;

        //An object was received via PUT. The filter has reassembled the full
        //body and the session's current folder, which the object belongs in.
        //Fill the response (code and headers). Default: 0xC5 Method Not
        //Allowed.
        virtual void HandlePut(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response)
        {
            response.responseCode = 0xC5;
        }

        //A client requests an object via GET from the session's current folder.
        //Fill the response body and headers. Default: 0xC4 Not Found.
        virtual void HandleGet(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response)
        {
            response.responseCode = 0xC4;
        }

        //A client requests a folder listing via GET with the Type header set
        //to "x-obex/folder-listing" (OBEX 1.5 9.1). currentFolder is the
        //session's current folder relative to the handler root (empty string
        //means the root). Fill the response body with the folder-listing XML
        //object. Default: 0xC4 Not Found.
        virtual void HandleFolderListing(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response)
        {
            response.responseCode = 0xC4;
        }

        //A SETPATH operation (OBEX 1.5 8.1.1.2) moves the session's current
        //folder. currentFolder is the target the filter resolved relative to
        //the handler root and sanitised to a single safe element; create is
        //false when the client set the Don't-Create flag (bit 1). The handler
        //may create the target on disk when it is missing and create is true,
        //or refuse by throwing ObExError when it is missing and create is
        //false. The filter only moves the session when the handler answers
        //successfully. Default: 0xA0 Success, accepting any target without
        //touching the filesystem.
        virtual void HandleSetPath(const std::string& currentFolder, bool create, ObExResponse& response)
        {
            response.responseCode = 0xA0;
        }

        //Optional lifecycle hooks.
        virtual void OnConnect(const ObExRequest& request, ObExResponse& response) {}
        virtual void OnDisconnect(const ObExRequest& request, ObExResponse& response) {}
    };

    //Handler error signal, mirroring JipRpcError: a handler throws this to
    //answer with a specific OBEX response code. Anything else becomes 0xD1.

    class qor_pp_module_interface_gcc(QOR_OBEX) ObExError : public qor::ErrorBase
    {
    public:

        ObExError(unsigned char responseCode, const char* message)
            : qor::ErrorBase(message, qor::Severity::Continuable_Error),
              m_responseCode(responseCode),
              m_message(message)
        {
        }

        unsigned char GetResponseCode() const { return m_responseCode; }
        const char* GetMessage() const { return m_message; }

    private:

        unsigned char m_responseCode;
        const char* m_message;
    };

}}}}//qor::components::protocols::obex

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXHANDLER