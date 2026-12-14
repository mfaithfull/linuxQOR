// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexrequest.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXREQUEST
#define QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXREQUEST

#include <vector>
#include <string>

#include "src/configuration/configuration.h"
#include "obexheaders.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //A parsed OBEX request. opcode holds the low 6 bits (the operation),
    //final is the Final bit, headers are the packet's non-body headers, and
    //bodyChunk is this packet's Body / End-of-Body payload. Plain value type;
    //no dependency on the JSON model.

    struct ObExRequest
    {
        unsigned char opcode{};
        bool final{false};
        std::vector<ObExHeader> headers;
        std::vector<byte> bodyChunk;

        std::wstring GetName() const
        {
            const ObExHeader* header = obexheader::FindHeader(headers, obexheader::Name);
            return header != nullptr ? header->text : std::wstring();
        }

        std::string GetType() const
        {
            const ObExHeader* header = obexheader::FindHeader(headers, obexheader::Type);
            if(header == nullptr)
            {
                return std::string();
            }
            std::string type;
            for(byte b : header->bytes)
            {
                type.push_back(static_cast<char>(b));
            }
            return type;
        }

        unsigned long GetLength() const
        {
            const ObExHeader* header = obexheader::FindHeader(headers, obexheader::Length);
            return header != nullptr ? header->number : 0;
        }

        unsigned long GetConnectionId() const
        {
            const ObExHeader* header = obexheader::FindHeader(headers, obexheader::ConnectionId);
            return header != nullptr ? header->number : 0;
        }
    };

}}}}//qor::components::protocols::obex

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXREQUEST