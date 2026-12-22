// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Conformance suite: runs the official NormalizationTest.txt (UCD 18.0.0)
// against AbstractString::Normalize for all four forms, checking the
// conformance invariants stated in the file header. Provenance: fetched from
// https://www.unicode.org/Public/UCD/latest/ucd/NormalizationTest.txt on
// 22 Dec 2026 (NormalizationTest-18.0.0.txt). The suite contains no surrogate
// codepoints, so the UTF-32 codec round-trips every input unchanged.

#include "src/configuration/configuration.h"
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/strings/strings.h"
#include "src/qor/essentials/text/unicode/func.h"

using namespace qor;
using namespace qor::test;
using namespace qor::unicode;

namespace {

    std::string ReadFileText(const std::string &Path)
    {
        std::ifstream In(Path, std::ios::binary);
        if(!In)
        {
            return std::string();
        }
        return std::string(std::istreambuf_iterator<char>(In), std::istreambuf_iterator<char>());
    }

    std::vector<std::string> SplitLines(const std::string &Content)
    {
        std::vector<std::string> Lines;
        size_t Start = 0;
        while(Start <= Content.size())
        {
            size_t End = Content.find('\n', Start);
            std::string Line = Content.substr(Start, (End == std::string::npos) ? std::string::npos : End - Start);
            if(!Line.empty() && Line[Line.size() - 1] == '\r')
            {
                Line.erase(Line.size() - 1);
            }
            Lines.push_back(Line);
            if(End == std::string::npos)
            {
                break;
            }
            Start = End + 1;
        }
        return Lines;
    }

    std::vector<std::string> Split(const std::string &Text, char Delimiter)
    {
        std::vector<std::string> Fields;
        size_t Start = 0;
        while(true)
        {
            size_t End = Text.find(Delimiter, Start);
            if(End == std::string::npos)
            {
                Fields.push_back(Text.substr(Start));
                break;
            }
            Fields.push_back(Text.substr(Start, End - Start));
            Start = End + 1;
        }
        return Fields;
    }

    std::vector<char32_t> ParseCodePoints(const std::string &Field)
    {
        std::vector<char32_t> out;
        size_t Pos = 0;
        while(Pos < Field.size())
        {
            while(Pos < Field.size() && std::isspace(static_cast<unsigned char>(Field[Pos])))
            {
                ++Pos;
            }
            size_t Start = Pos;
            while(Pos < Field.size() && !std::isspace(static_cast<unsigned char>(Field[Pos])))
            {
                ++Pos;
            }
            if(Pos > Start)
            {
                out.push_back(static_cast<char32_t>(std::stoul(Field.substr(Start, Pos - Start), nullptr, 16)));
            }
        }
        return out;
    }

    std::string FormatCodePoints(const std::vector<char32_t> &CodePoints)
    {
        static const char Digits[] = "0123456789ABCDEF";
        std::string out;
        out.reserve(CodePoints.size() * 5);
        for(char32_t cp : CodePoints)
        {
            uint32_t value = static_cast<uint32_t>(cp);
            out += Digits[(value >> 12) & 0xF];
            out += Digits[(value >> 8) & 0xF];
            out += Digits[(value >> 4) & 0xF];
            out += Digits[value & 0xF];
            out += ' ';
        }
        return out;
    }

    bool NormalizeMatches(const UCS4String &Input, normalization_form_t Form, const std::vector<char32_t> &Expected)
    {
        UCS4String Result = Input.Normalize(Form);
        if(Result.Length() != Expected.size())
        {
            return false;
        }
        for(size_t i = 0; i < Expected.size(); ++i)
        {
            if(Result.At(i) != Expected[i])
            {
                return false;
            }
        }
        return true;
    }

}

qor_pp_test_case(normalizationConformanceSuitePasses)
{
    const std::string DataDir = QOR_TEST_SHAPING_DATA_DIR;
    const std::string Path = DataDir + "/NormalizationTest.txt";

    std::string Content = ReadFileText(Path);
    qor_pp_test_check(!Content.empty());

    std::vector<std::string> Lines = SplitLines(Content);

    size_t CaseIndex = 0;
    size_t CheckCount = 0;
    std::string FirstMismatch;

    for(const std::string &RawLine : Lines)
    {
        if(RawLine.empty() || RawLine[0] == '#' || RawLine[0] == '@')
        {
            continue;
        }

        size_t Hash = RawLine.find('#');
        std::string Data = (Hash == std::string::npos) ? RawLine : RawLine.substr(0, Hash);

        std::vector<std::string> Fields = Split(Data, ';');
        if(Fields.size() < 5)
        {
            qor_pp_test_fail("malformed normalization line " + std::to_string(CaseIndex) + ": " + RawLine);
            return;
        }

        std::vector<std::vector<char32_t>> Columns(5);
        for(size_t i = 0; i < 5; ++i)
        {
            Columns[i] = ParseCodePoints(Fields[i]);
        }

        std::vector<UCS4String> Inputs;
        Inputs.reserve(5);
        for(size_t i = 0; i < 5; ++i)
        {
            Inputs.push_back(UCS4String(Columns[i].data(), Columns[i].size()));
        }

        auto Check = [&](size_t InputIndex, normalization_form_t Form, size_t ExpectedIndex, const char* Label)
        {
            ++CheckCount;
            if(FirstMismatch.empty() && !NormalizeMatches(Inputs[InputIndex], Form, Columns[ExpectedIndex]))
            {
                FirstMismatch = "case " + std::to_string(CaseIndex) + ": " + Label + " input=" + FormatCodePoints(Columns[InputIndex]) + " expected=" + FormatCodePoints(Columns[ExpectedIndex]);
            }
        };

        // NFC invariants: c1, c2, c3 -> c2 ; c4, c5 -> c4.
        Check(0, normalization_form_t::NFC, 1, "NFC(c1) != c2");
        Check(1, normalization_form_t::NFC, 1, "NFC(c2) != c2");
        Check(2, normalization_form_t::NFC, 1, "NFC(c3) != c2");
        Check(3, normalization_form_t::NFC, 3, "NFC(c4) != c4");
        Check(4, normalization_form_t::NFC, 3, "NFC(c5) != c4");

        // NFD invariants: c1, c2, c3 -> c3 ; c4, c5 -> c5.
        Check(0, normalization_form_t::NFD, 2, "NFD(c1) != c3");
        Check(1, normalization_form_t::NFD, 2, "NFD(c2) != c3");
        Check(2, normalization_form_t::NFD, 2, "NFD(c3) != c3");
        Check(3, normalization_form_t::NFD, 4, "NFD(c4) != c5");
        Check(4, normalization_form_t::NFD, 4, "NFD(c5) != c5");

        // NFKC invariants: every column -> c4.
        Check(0, normalization_form_t::NFKC, 3, "NFKC(c1) != c4");
        Check(1, normalization_form_t::NFKC, 3, "NFKC(c2) != c4");
        Check(2, normalization_form_t::NFKC, 3, "NFKC(c3) != c4");
        Check(3, normalization_form_t::NFKC, 3, "NFKC(c4) != c4");
        Check(4, normalization_form_t::NFKC, 3, "NFKC(c5) != c4");

        // NFKD invariants: every column -> c5.
        Check(0, normalization_form_t::NFKD, 4, "NFKD(c1) != c5");
        Check(1, normalization_form_t::NFKD, 4, "NFKD(c2) != c5");
        Check(2, normalization_form_t::NFKD, 4, "NFKD(c3) != c5");
        Check(3, normalization_form_t::NFKD, 4, "NFKD(c4) != c5");
        Check(4, normalization_form_t::NFKD, 4, "NFKD(c5) != c5");

        ++CaseIndex;
    }

    qor_pp_test_check(CaseIndex > 20000);
    qor_pp_test_check(CheckCount == CaseIndex * 20);
    if(!FirstMismatch.empty())
    {
        qor_pp_test_fail("normalization conformance: " + FirstMismatch);
        return;
    }
}