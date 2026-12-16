// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/numeric.md

#ifndef QOR_PP_H_TEXT_NUMERIC
#define QOR_PP_H_TEXT_NUMERIC

#include <charconv>
#include <system_error>
#include "src/qor/essentials/text/codepage/codepoint.h"
#include "src/qor/essentials/text/codepage/codepagebase.h"

namespace qor{

    template<typename StringT>
    StringT FormatAscii(const char* first, size_t count)
    {
        constexpr size_t kUnitsPerCodePoint{4};
        typename StringT::BufferT output;
        StringT probe;
        AbstractCharacterCodec< typename StringT::CharT >* codec = probe.GetCodec();
        for(size_t i = 0; i < count; ++i)
        {
            typename StringT::BufferT::iterator::value_type space[kUnitsPerCodePoint]{0};
            typename StringT::BufferT::iterator::value_type* cursor = space;
            size_t available = kUnitsPerCodePoint;
            codec->Encode(CodePoint(static_cast<uint32_t>(first[i])), cursor, available);
            output.Write(space, static_cast<size_t>(cursor - &space[0]));
        }
        return StringT(output);
    }

    template<typename StringT>
    StringT FormatInteger(long long value)
    {
        char buffer[32];
        auto result = std::to_chars(buffer, buffer + sizeof(buffer), value);
        if(result.ec != std::errc())
        {
            throw std::logic_error("FormatInteger: could not format the value");
        }
        return FormatAscii<StringT>(buffer, static_cast<size_t>(result.ptr - buffer));
    }

    template<typename StringT>
    StringT FormatDouble(double value)
    {
        char buffer[64];
        auto result = std::to_chars(buffer, buffer + sizeof(buffer), value);
        if(result.ec != std::errc())
        {
            throw std::logic_error("FormatDouble: could not format the value");
        }
        return FormatAscii<StringT>(buffer, static_cast<size_t>(result.ptr - buffer));
    }

}//qor

#endif//QOR_PP_H_TEXT_NUMERIC