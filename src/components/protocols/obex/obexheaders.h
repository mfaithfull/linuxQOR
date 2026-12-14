// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexheaders.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXHEADERS
#define QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXHEADERS

#include <vector>
#include <string>

#include "src/configuration/configuration.h"
#include "src/platform/compiler/compiler.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //A parsed OBEX header. The high 2 bits of the HI byte select the value
    //encoding and the low 6 bits are the header identifier, so an unknown
    //header still knows its own size and can be skipped or re-emitted.

    struct ObExHeader
    {
        enum class Encoding { Text, Bytes, OneByte, FourByte };

        unsigned char hi{};
        Encoding encoding{Encoding::Text};
        std::wstring text;
        std::vector<byte> bytes;
        unsigned long number{0};
    };

    namespace obexheader
    {
        //Full HI bytes (encoding bits | identifier) for the well-known headers.
        constexpr unsigned char Count = 0xC0;
        constexpr unsigned char Name = 0x01;
        constexpr unsigned char Type = 0x42;
        constexpr unsigned char Length = 0xC3;
        constexpr unsigned char TimeText = 0x44;
        constexpr unsigned char TimeFour = 0xC4;
        constexpr unsigned char Description = 0x05;
        constexpr unsigned char Target = 0x46;
        constexpr unsigned char Body = 0x48;
        constexpr unsigned char EndOfBody = 0x49;
        constexpr unsigned char Who = 0x4A;
        constexpr unsigned char ConnectionId = 0xCB;

        //Encoding selected by the high 2 bits of HI.
        qor_pp_module_interface(QOR_OBEX) ObExHeader::Encoding GetEncoding(unsigned char hi);

        //Consume one header from data. Returns the bytes consumed, 0 when more
        //bytes are needed, or (size_t)-1 when the declared length is malformed.
        //Well-formed headers, known or unknown, are appended to headers.
        qor_pp_module_interface(QOR_OBEX) size_t ParseHeader(const byte* data, size_t available, std::vector<ObExHeader>& headers);

        //Append the encoded form of header to out, honouring the rule that the
        //2-byte length prefix of the text and byte-sequence encodings includes
        //the 3 bytes of HI plus length.
        qor_pp_module_interface(QOR_OBEX) void AppendHeader(std::vector<byte>& out, const ObExHeader& header);

        //Find the first header with the given full HI byte, or null.
        qor_pp_module_interface(QOR_OBEX) const ObExHeader* FindHeader(const std::vector<ObExHeader>& headers, unsigned char hi);
    }

}}}}//qor::components::protocols::obex

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXHEADERS