// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Conformance suite: runs the official CollationTest NON_IGNORABLE suite
// (UCA 18.0.0) against AbstractString::CollationCompare. The SHORT flavour is
// used - it carries the same 212036 sequences as the full file with the
// informational comments omitted (UTS #10 12.2). Provenance: extracted from
// https://www.unicode.org/Public/UCA/latest/CollationTest.zip on 22 Dec 2026.
//
// The suite is ordered so each line sorts greater-than-or-equal to its
// predecessor at the identical level. This implementation compares at
// Tertiary only (no semi-stability), so keys differing below tertiary compare
// equal; the recorded caveat in collation.md applies. Lines carrying surrogate
// codepoints are filtered: the UTF-32 codec substitutes them, and the suite
// permits filtering for implementations that do not weight surrogates as
// reserved codepoints (UTS #10 12.2).

#include "src/configuration/configuration.h"
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/strings/strings.h"

using namespace qor;
using namespace qor::test;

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

    std::vector<char32_t> ParseCodePoints(const std::string &Line)
    {
        std::vector<char32_t> out;
        size_t Pos = 0;
        while(Pos < Line.size())
        {
            while(Pos < Line.size() && std::isspace(static_cast<unsigned char>(Line[Pos])))
            {
                ++Pos;
            }
            size_t Start = Pos;
            while(Pos < Line.size() && !std::isspace(static_cast<unsigned char>(Line[Pos])))
            {
                ++Pos;
            }
            if(Pos > Start)
            {
                out.push_back(static_cast<char32_t>(std::stoul(Line.substr(Start, Pos - Start), nullptr, 16)));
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

    bool HasSurrogate(const std::vector<char32_t> &CodePoints)
    {
        for(char32_t cp : CodePoints)
        {
            if(cp >= 0xD800 && cp <= 0xDFFF)
            {
                return true;
            }
        }
        return false;
    }

}

qor_pp_test_case(collationConformanceSuitePasses)
{
    const std::string DataDir = QOR_TEST_SHAPING_DATA_DIR;
    const std::string Path = DataDir + "/CollationTest_NON_IGNORABLE_SHORT.txt";

    std::string Content = ReadFileText(Path);
    qor_pp_test_check(!Content.empty());

    std::vector<std::string> Lines = SplitLines(Content);

    size_t LineCount = 0;
    size_t SkipCount = 0;
    std::string FirstViolation;
    bool HavePrevious = false;
    std::vector<char32_t> PreviousCodePoints;

    for(const std::string &RawLine : Lines)
    {
        std::string Line = RawLine;
        while(!Line.empty() && std::isspace(static_cast<unsigned char>(Line.back())))
        {
            Line.pop_back();
        }
        if(Line.empty() || Line[0] == '#')
        {
            continue;
        }

        std::vector<char32_t> CodePoints = ParseCodePoints(Line);
        if(HasSurrogate(CodePoints))
        {
            ++SkipCount;
            continue;
        }

        if(HavePrevious && FirstViolation.empty())
        {
            //Built via std::basic_string (buffer Write) so lines whose first
            //codepoint is NUL survive; the (pointer,size) buffer constructor
            //refuses sources beginning with a null and would empty them.
            UCS4String Previous(std::basic_string<char32_t>(PreviousCodePoints.data(), PreviousCodePoints.size()));
            UCS4String Current(std::basic_string<char32_t>(CodePoints.data(), CodePoints.size()));
            int Comparison = Previous.CollationCompare(Current);
            if(Comparison > 0)
            {
                FirstViolation = "line " + std::to_string(LineCount) + " sorts before its predecessor: prev=" + FormatCodePoints(PreviousCodePoints) + " cur=" + FormatCodePoints(CodePoints);
            }
        }
        PreviousCodePoints = CodePoints;
        HavePrevious = true;
        ++LineCount;
    }

    qor_pp_test_check(LineCount > 200000);
    qor_pp_test_check(SkipCount == 30);
    if(!FirstViolation.empty())
    {
        qor_pp_test_fail("collation conformance: " + FirstViolation);
        return;
    }
}