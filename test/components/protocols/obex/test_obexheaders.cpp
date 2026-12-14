// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"

#include <string>
#include <vector>

#include "src/components/protocols/obex/obexheaders.h"

using namespace qor;
using namespace qor::components::protocols::obex;

struct ObExHeadersSuite{};

static std::vector<byte> Encode(const ObExHeader& header)
{
    std::vector<byte> out;
    obexheader::AppendHeader(out, header);
    return out;
}

qor_pp_test_suite_case(ObExHeadersSuite, oneByteHeaderRoundTrips)
{
    //No well-known header uses the one-byte quantity encoding, so the case
    //uses a synthetic identifier whose high bits select it.
    const unsigned char oneByteHi = 0x81;

    ObExHeader header;
    header.hi = oneByteHi;
    header.encoding = ObExHeader::Encoding::OneByte;
    header.number = 5;

    std::vector<byte> encoded = Encode(header);
    qor_pp_assert_that(encoded.size() == 2).isTrue();
    if(encoded.size() != 2) return;
    qor_pp_assert_that(encoded[0] == oneByteHi).isTrue();
    qor_pp_assert_that(encoded[1] == 5).isTrue();

    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(encoded.data(), encoded.size(), parsed);
    qor_pp_assert_that(consumed == encoded.size()).isTrue();
    qor_pp_assert_that(parsed.size() == 1).isTrue();
    if(parsed.size() != 1) return;
    qor_pp_assert_that(parsed[0].encoding == ObExHeader::Encoding::OneByte).isTrue();
    qor_pp_assert_that(parsed[0].number == 5).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, fourByteHeaderRoundTrips)
{
    ObExHeader header;
    header.hi = obexheader::Length;
    header.encoding = ObExHeader::Encoding::FourByte;
    header.number = 1000;

    std::vector<byte> encoded = Encode(header);
    qor_pp_assert_that(encoded.size() == 5).isTrue();
    if(encoded.size() != 5) return;
    //Quantity encodings are big-endian and carry no length prefix.
    qor_pp_assert_that(encoded[1] == 0).isTrue();
    qor_pp_assert_that(encoded[2] == 0).isTrue();
    qor_pp_assert_that(encoded[3] == 3).isTrue();
    qor_pp_assert_that(encoded[4] == 0xE8).isTrue();

    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(encoded.data(), encoded.size(), parsed);
    qor_pp_assert_that(consumed == encoded.size()).isTrue();
    qor_pp_assert_that(parsed.size() == 1).isTrue();
    if(parsed.size() != 1) return;
    qor_pp_assert_that(parsed[0].encoding == ObExHeader::Encoding::FourByte).isTrue();
    qor_pp_assert_that(parsed[0].number == 1000).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, textHeaderRoundTrips)
{
    ObExHeader header;
    header.hi = obexheader::Name;
    header.encoding = ObExHeader::Encoding::Text;
    header.text = std::wstring(L"obex");

    std::vector<byte> encoded = Encode(header);

    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(encoded.data(), encoded.size(), parsed);
    qor_pp_assert_that(consumed == encoded.size()).isTrue();
    qor_pp_assert_that(parsed.size() == 1).isTrue();
    if(parsed.size() != 1) return;
    qor_pp_assert_that(parsed[0].encoding == ObExHeader::Encoding::Text).isTrue();
    qor_pp_assert_that(parsed[0].text == std::wstring(L"obex")).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, textLengthPrefixIncludesHeaderAndLengthBytes)
{
    ObExHeader header;
    header.hi = obexheader::Name;
    header.encoding = ObExHeader::Encoding::Text;
    header.text = std::wstring(L"obex");

    std::vector<byte> encoded = Encode(header);

    //Four UTF-16BE code units plus a null terminator unit is 10 bytes of
    //payload, so the declared length is 3 plus 10.
    qor_pp_assert_that(encoded.size() == 13).isTrue();
    if(encoded.size() != 13) return;
    qor_pp_assert_that(encoded[1] == 0).isTrue();
    qor_pp_assert_that(encoded[2] == 13).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, bytesHeaderRoundTrips)
{
    ObExHeader header;
    header.hi = obexheader::Type;
    header.encoding = ObExHeader::Encoding::Bytes;
    header.bytes.assign({0x61, 0x70, 0x70});

    std::vector<byte> encoded = Encode(header);
    qor_pp_assert_that(encoded.size() == 6).isTrue();
    if(encoded.size() != 6) return;

    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(encoded.data(), encoded.size(), parsed);
    qor_pp_assert_that(consumed == encoded.size()).isTrue();
    qor_pp_assert_that(parsed.size() == 1).isTrue();
    if(parsed.size() != 1) return;
    qor_pp_assert_that(parsed[0].encoding == ObExHeader::Encoding::Bytes).isTrue();
    qor_pp_assert_that(parsed[0].bytes.size() == 3).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, parseHeaderReportsMoreBytesNeeded)
{
    //Fewer bytes than the header's own HI plus length prefix.
    std::vector<byte> partial = {obexheader::Name, 0x00};
    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(partial.data(), partial.size(), parsed);
    qor_pp_assert_that(consumed == 0).isTrue();
    qor_pp_assert_that(parsed.empty()).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, parseHeaderRejectsLengthBelowMinimum)
{
    //A text header whose declared length is shorter than HI plus length.
    std::vector<byte> malformed = {obexheader::Name, 0x00, 0x02};
    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(malformed.data(), malformed.size(), parsed);
    qor_pp_assert_that(consumed == static_cast<size_t>(-1)).isTrue();
    qor_pp_assert_that(parsed.empty()).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, parseHeaderRejectsLengthBeyondBuffer)
{
    std::vector<byte> truncated = {obexheader::Name, 0x00, 0x20, 0x00, 0x41};
    std::vector<ObExHeader> parsed;
    size_t consumed = obexheader::ParseHeader(truncated.data(), truncated.size(), parsed);
    qor_pp_assert_that(consumed == static_cast<size_t>(-1)).isTrue();
    qor_pp_assert_that(parsed.empty()).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, findHeaderLocatesKnownAndUnknownIdentifiers)
{
    ObExHeader name;
    name.hi = obexheader::Name;
    name.encoding = ObExHeader::Encoding::Text;
    name.text = std::wstring(L"obex");

    ObExHeader unknown;
    unknown.hi = 0x7E;
    unknown.encoding = ObExHeader::Encoding::OneByte;
    unknown.number = 1;

    std::vector<ObExHeader> headers = {name, unknown};

    const ObExHeader* found = obexheader::FindHeader(headers, obexheader::Name);
    qor_pp_assert_that(found != nullptr).isTrue();
    if(found != nullptr)
    {
        qor_pp_assert_that(found->text == std::wstring(L"obex")).isTrue();
    }

    const ObExHeader* alsoFound = obexheader::FindHeader(headers, 0x7E);
    qor_pp_assert_that(alsoFound != nullptr).isTrue();

    const ObExHeader* missing = obexheader::FindHeader(headers, obexheader::Length);
    qor_pp_assert_that(missing == nullptr).isTrue();
}

qor_pp_test_suite_case(ObExHeadersSuite, sameIdentifierUnderDifferentEncodingIsADifferentHeader)
{
    ObExHeader oneByte;
    oneByte.hi = 0xC0;
    oneByte.encoding = ObExHeader::Encoding::OneByte;
    oneByte.number = 1;

    ObExHeader fourByte;
    fourByte.hi = 0xC3;
    fourByte.encoding = ObExHeader::Encoding::FourByte;
    fourByte.number = 1;

    std::vector<ObExHeader> headers = {oneByte, fourByte};

    qor_pp_assert_that(obexheader::FindHeader(headers, 0xC0) != nullptr).isTrue();
    qor_pp_assert_that(obexheader::FindHeader(headers, 0xC3) != nullptr).isTrue();
    qor_pp_assert_that(obexheader::FindHeader(headers, 0xC1) == nullptr).isTrue();
}