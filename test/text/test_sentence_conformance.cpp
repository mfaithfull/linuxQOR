// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Conformance suite: runs the official SentenceBreakTest.txt (UCD 18.0.0) against the
// qor_textsegment sentence-boundary machine (UAX #29 SB, decision D-4 / A14). Provenance:
// fetched from https://www.unicode.org/Public/18.0.0/ucd/auxiliary/SentenceBreakTest.txt on
// 22 Dec 2026 (SentenceBreakTest-18.0.0.txt). Each test line is a sequence of codepoints
// annotated with ÷ (break) / × (no break) at every junction; the machine must reproduce the
// ÷ positions exactly. Only the ÷/× outcomes are checked — the [rule] annotations in the
// comment are documentation.

#include "src/configuration/configuration.h"

#include <cctype>
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/segment/api.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textsegment;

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

    std::vector<std::string> SplitWhitespace(const std::string &Text)
    {
        std::vector<std::string> Fields;
        size_t Pos = 0;
        while(Pos < Text.size())
        {
            while(Pos < Text.size() && std::isspace(static_cast<unsigned char>(Text[Pos])))
            {
                ++Pos;
            }
            size_t Start = Pos;
            while(Pos < Text.size() && !std::isspace(static_cast<unsigned char>(Text[Pos])))
            {
                ++Pos;
            }
            if(Pos > Start)
            {
                Fields.push_back(Text.substr(Start, Pos - Start));
            }
        }
        return Fields;
    }

    // The oracle marks junctions with U+00F7 (÷, break) and U+00D7 (×, no break), both
    // encoded as two UTF-8 bytes beginning 0xC3. Codepoint tokens are ASCII hex, so the
    // leading 0xC3 byte uniquely identifies a junction token.
    bool IsBreakJunction(const std::string &Token)
    {
        return Token.size() >= 2 && static_cast<unsigned char>(Token[0]) == 0xC3 && static_cast<unsigned char>(Token[1]) == 0xB7;
    }

    bool IsCodepointToken(const std::string &Token)
    {
        return Token.empty() || static_cast<unsigned char>(Token[0]) != 0xC3;
    }

    uint32_t ParseHex(const std::string &Field)
    {
        return static_cast<uint32_t>(std::stoul(Field, nullptr, 16));
    }

    std::string FormatCodePoints(const std::vector<uint32_t> &CodePoints)
    {
        static const char Digits[] = "0123456789ABCDEF";
        std::string out;
        out.reserve(CodePoints.size() * 5);
        for(uint32_t cp : CodePoints)
        {
            out += Digits[(cp >> 12) & 0xF];
            out += Digits[(cp >> 8) & 0xF];
            out += Digits[(cp >> 4) & 0xF];
            out += Digits[cp & 0xF];
            out += ' ';
        }
        return out;
    }

    // Drive the sentence machine over the codepoints (one codepoint per call, increment 1,
    // so positions are codepoint indices) and collect the SENTENCE-flagged break positions.
    // Breaks are drained after every codepoint: TS_break_state::Breaks is a fixed 8-slot
    // buffer, and the grapheme/word/line machines emit one break per codepoint, so leaving
    // them to accumulate would overflow it.
    std::vector<uint32_t> SentenceBreakPositions(const std::vector<uint32_t> &CodePoints)
    {
        TS_break_state State;
        TS_BreakBegin(&State, QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
                      QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION);

        std::vector<uint32_t> Positions;
        TS_break Break;

        auto Drain = [&]()
        {
            while(TS_Break(&State, &Break))
            {
                if(Break.Flags & QOR_PP_TS_BREAK_FLAG_SENTENCE)
                {
                    Positions.push_back(static_cast<uint32_t>(Break.Position));
                }
            }
        };

        for(uint32_t cp : CodePoints)
        {
            TS_BreakAddCodepoint(&State, static_cast<int>(cp), 1, 0);
            Drain();
        }
        TS_BreakEnd(&State);
        Drain();

        std::sort(Positions.begin(), Positions.end());
        return Positions;
    }

}

qor_pp_test_case(sentenceBreakConformanceSuitePasses)
{
    const std::string DataDir = QOR_TEST_SHAPING_DATA_DIR;
    const std::string Path = DataDir + "/SentenceBreakTest-18.0.0.txt";

    std::string Content = ReadFileText(Path);
    qor_pp_test_check(!Content.empty());

    // Strip a UTF-8 BOM if present.
    if(Content.size() >= 3 && static_cast<unsigned char>(Content[0]) == 0xEF &&
       static_cast<unsigned char>(Content[1]) == 0xBB && static_cast<unsigned char>(Content[2]) == 0xBF)
    {
        Content.erase(0, 3);
    }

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

        std::vector<std::string> Tokens = SplitWhitespace(Data);
        // Format: <junction> <cp> <junction> <cp> ... <junction>. Tokens at even indices are
        // junctions (junction j = token[2j], the break before codepoint j); odd indices are
        // codepoints. The token count must therefore be odd (2n+1 for n codepoints).
        if(Tokens.size() < 3 || (Tokens.size() % 2) != 1)
        {
            qor_pp_test_fail("malformed sentence-break line " + std::to_string(CaseIndex) + ": " + RawLine);
            return;
        }

        std::vector<uint32_t> CodePoints;
        std::vector<uint32_t> ExpectedBreaks;

        size_t JunctionCount = (Tokens.size() + 1) / 2;
        for(size_t J = 0; J < JunctionCount; ++J)
        {
            const std::string &Token = Tokens[2 * J];
            // Even-index tokens must be junctions (÷/×); a codepoint-shaped token here is malformed.
            if(IsCodepointToken(Token))
            {
                qor_pp_test_fail("malformed junction token on line " + std::to_string(CaseIndex) + ": " + RawLine);
                return;
            }
            if(IsBreakJunction(Token))
            {
                ExpectedBreaks.push_back(static_cast<uint32_t>(J));
            }
        }
        for(size_t I = 1; I < Tokens.size(); I += 2)
        {
            CodePoints.push_back(ParseHex(Tokens[I]));
        }

        qor_pp_test_check(!CodePoints.empty());

        std::vector<uint32_t> Actual = SentenceBreakPositions(CodePoints);
        ++CheckCount;

        if(FirstMismatch.empty() && Actual != ExpectedBreaks)
        {
            std::string ActualStr;
            for(uint32_t P : Actual) { ActualStr += std::to_string(P) + " "; }
            std::string ExpectedStr;
            for(uint32_t P : ExpectedBreaks) { ExpectedStr += std::to_string(P) + " "; }
            FirstMismatch = "case " + std::to_string(CaseIndex) + ": codepoints=" + FormatCodePoints(CodePoints) +
                            " expected-breaks=[" + ExpectedStr + "] actual-breaks=[" + ActualStr + "]";
        }

        ++CaseIndex;
    }

    qor_pp_test_check(CaseIndex > 300);
    qor_pp_test_check(CheckCount == CaseIndex);
    if(!FirstMismatch.empty())
    {
        qor_pp_test_fail("sentence-break conformance: " + FirstMismatch);
        return;
    }
}

qor_pp_test_case(sentenceBreakEmptyTextProducesNoBreaks)
{
    std::vector<uint32_t> Positions = SentenceBreakPositions({});
    qor_pp_test_check(Positions.empty());
}

qor_pp_test_case(sentenceBreakSingleCodepointBreaksAtStartAndEnd)
{
    // sot ÷ a ÷ eot: SB1 at 0, SB2 at 1.
    std::vector<uint32_t> Positions = SentenceBreakPositions({0x61});
    qor_pp_test_check(Positions.size() == 2);
    if(Positions.size() == 2)
    {
        qor_pp_test_check(Positions[0] == 0);
        qor_pp_test_check(Positions[1] == 1);
    }
}

qor_pp_test_case(sentenceBreakCarriageReturnLineFeedDoesNotBreakBetween)
{
    // SB3: CR × LF. Breaks at sot÷CR (0) and LF÷eot (2), none between.
    std::vector<uint32_t> Positions = SentenceBreakPositions({0x000D, 0x000A});
    qor_pp_test_check(Positions.size() == 2);
    if(Positions.size() == 2)
    {
        qor_pp_test_check(Positions[0] == 0);
        qor_pp_test_check(Positions[1] == 2);
    }
}

qor_pp_test_case(sentenceBreakAbbreviationFollowedByLowercaseIsOneSentence)
{
    // "U.S.A. is": the ATerm chain before a lowercase letter is one sentence (SB8).
    // Breaks only at sot (0) and eot.
    const uint32_t USAsIs[] = {0x0055, 0x002E, 0x0053, 0x002E, 0x0041, 0x002E, 0x0020, 0x0069, 0x0073};
    std::vector<uint32_t> Positions = SentenceBreakPositions(std::vector<uint32_t>(USAsIs, USAsIs + 9));
    std::string Actual;
    for(uint32_t P : Positions) { Actual += std::to_string(P) + " "; }
    if(Positions.size() != 2 || Positions[0] != 0 || Positions[1] != 9)
    {
        qor_pp_test_fail("U.S.A. is expected breaks [0 9 ] but got [" + Actual + "]");
        return;
    }
}

qor_pp_test_case(sentenceBreakATermBeforeLowerDoesNotBreakButSTermDoes)
{
    // ATerm × Lower → no break (SB8); STerm × Lower → break (SB11). The ATerm/STerm asymmetry.
    std::vector<uint32_t> AtermPositions = SentenceBreakPositions({0x002E, 0x0061});
    qor_pp_test_check(AtermPositions.size() == 2);
    if(AtermPositions.size() == 2)
    {
        qor_pp_test_check(AtermPositions[0] == 0);
        qor_pp_test_check(AtermPositions[1] == 2);
    }

    std::vector<uint32_t> StermPositions = SentenceBreakPositions({0x0021, 0x0061});
    qor_pp_test_check(StermPositions.size() == 3);
    if(StermPositions.size() == 3)
    {
        qor_pp_test_check(StermPositions[0] == 0);
        qor_pp_test_check(StermPositions[1] == 1);
        qor_pp_test_check(StermPositions[2] == 2);
    }
}