// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexheaders.md

#include "src/configuration/configuration.h"
#include "obexheaders.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    namespace obexheader
    {
        ObExHeader::Encoding GetEncoding(unsigned char hi)
        {
            switch(hi >> 6)
            {
            case 0: return ObExHeader::Encoding::Text;
            case 1: return ObExHeader::Encoding::Bytes;
            case 2: return ObExHeader::Encoding::OneByte;
            default: return ObExHeader::Encoding::FourByte;
            }
        }

        //Decode null-terminated UTF-16BE text. Basic-plane code units map
        //directly to wchar_t on both platforms; a null unit ends the string.
        static std::wstring DecodeText(const byte* data, size_t length)
        {
            std::wstring text;
            for(size_t i = 0; i + 1 < length; i += 2)
            {
                unsigned short unit = static_cast<unsigned short>(
                    (static_cast<unsigned short>(data[i]) << 8) | data[i + 1]);
                if(unit == 0)
                {
                    break;
                }
                text.push_back(static_cast<wchar_t>(unit));
            }
            return text;
        }

        //Encode text as UTF-16BE followed by a null terminator unit.
        static void EncodeText(std::vector<byte>& out, const std::wstring& text)
        {
            for(wchar_t ch : text)
            {
                unsigned short unit = static_cast<unsigned short>(ch);
                out.push_back(static_cast<byte>((unit >> 8) & 0xFF));
                out.push_back(static_cast<byte>(unit & 0xFF));
            }
            out.push_back(0x00);
            out.push_back(0x00);
        }

        size_t ParseHeader(const byte* data, size_t available, std::vector<ObExHeader>& headers)
        {
            if(available < 1)
            {
                return 0;
            }
            unsigned char hi = data[0];
            ObExHeader::Encoding encoding = GetEncoding(hi);

            if(encoding == ObExHeader::Encoding::OneByte)
            {
                if(available < 2)
                {
                    return 0;
                }
                ObExHeader header;
                header.hi = hi;
                header.encoding = encoding;
                header.number = data[1];
                headers.push_back(header);
                return 2;
            }
            if(encoding == ObExHeader::Encoding::FourByte)
            {
                if(available < 5)
                {
                    return 0;
                }
                ObExHeader header;
                header.hi = hi;
                header.encoding = encoding;
                header.number = (static_cast<unsigned long>(data[1]) << 24) |
                                (static_cast<unsigned long>(data[2]) << 16) |
                                (static_cast<unsigned long>(data[3]) << 8) |
                                 static_cast<unsigned long>(data[4]);
                headers.push_back(header);
                return 5;
            }

            //Text and Bytes carry a 2-byte length prefix that includes the
            //3 bytes of HI plus length.
            if(available < 3)
            {
                return 0;
            }
            size_t length = (static_cast<size_t>(data[1]) << 8) | data[2];
            if(length < 3 || length > available)
            {
                return static_cast<size_t>(-1);
            }
            ObExHeader header;
            header.hi = hi;
            header.encoding = encoding;
            if(encoding == ObExHeader::Encoding::Text)
            {
                header.text = DecodeText(data + 3, length - 3);
            }
            else
            {
                header.bytes.assign(data + 3, data + length);
            }
            headers.push_back(header);
            return length;
        }

        void AppendHeader(std::vector<byte>& out, const ObExHeader& header)
        {
            switch(header.encoding)
            {
            case ObExHeader::Encoding::OneByte:
                out.push_back(header.hi);
                out.push_back(static_cast<byte>(header.number & 0xFF));
                break;
            case ObExHeader::Encoding::FourByte:
                out.push_back(header.hi);
                out.push_back(static_cast<byte>((header.number >> 24) & 0xFF));
                out.push_back(static_cast<byte>((header.number >> 16) & 0xFF));
                out.push_back(static_cast<byte>((header.number >> 8) & 0xFF));
                out.push_back(static_cast<byte>(header.number & 0xFF));
                break;
            case ObExHeader::Encoding::Text:
            {
                std::vector<byte> payload;
                EncodeText(payload, header.text);
                size_t length = 3 + payload.size();
                out.push_back(header.hi);
                out.push_back(static_cast<byte>((length >> 8) & 0xFF));
                out.push_back(static_cast<byte>(length & 0xFF));
                out.insert(out.end(), payload.begin(), payload.end());
                break;
            }
            case ObExHeader::Encoding::Bytes:
            {
                size_t length = 3 + header.bytes.size();
                out.push_back(header.hi);
                out.push_back(static_cast<byte>((length >> 8) & 0xFF));
                out.push_back(static_cast<byte>(length & 0xFF));
                out.insert(out.end(), header.bytes.begin(), header.bytes.end());
                break;
            }
            }
        }

        const ObExHeader* FindHeader(const std::vector<ObExHeader>& headers, unsigned char hi)
        {
            for(const auto& header : headers)
            {
                if(header.hi == hi)
                {
                    return &header;
                }
            }
            return nullptr;
        }
    }

}}}}//qor::components::protocols::obex