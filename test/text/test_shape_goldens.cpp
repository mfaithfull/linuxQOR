// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Drift suite: drives the ported qor_textshaping module through the exported
// ShapeContext interface over every corpus case and compares the glyph output
// against the committed goldens (test/data/goldens). A mismatch means the port
// has drifted from the reference and must be fixed, not re-baselined.

#include "src/configuration/configuration.h"

#include <string>
#include <vector>
#include <fstream>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_context.h"
#include "src/qor/essentials/text/shaping/interface/shape_glyphs.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textshaping;

namespace {

    std::string ReadFileBytes(const std::string &Path)
    {
        std::ifstream In(Path, std::ios::binary);
        if(!In)
        {
            return std::string();
        }
        return std::string(std::istreambuf_iterator<char>(In), std::istreambuf_iterator<char>());
    }

    // Shapes one corpus case through ShapeContext and formats the output exactly
    // as the golden files (run/glyph lines, LF endings). Returns an empty string
    // if the font could not be pushed.
    std::string ShapeCase(const std::string &FontPath, const std::string &Text)
    {
        ShapeContext Context(0, 0);

        uint32_t Handle = Context.PushFontFromFile(FontPath.c_str(), 0);
        if(Handle == 0)
        {
            return std::string();
        }

        Context.Begin(QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_LANGUAGE_DONT_KNOW);
        Context.Utf8(Text.c_str(), (int)Text.size(), QOR_PP_TS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX);
        Context.End();

        std::string Out;
        TS_run Run;
        int RunIndex = 0;
        while(Context.Run(&Run))
        {
            Out += "run " + std::to_string(RunIndex);
            Out += " script=" + std::to_string((int)Run.Script);
            Out += " direction=" + std::to_string((int)Run.Direction);
            Out += "\n";

            TS_glyph *Glyph = 0;
            while(ShapeGlyphs::GlyphIteratorNext(&Run.Glyphs, &Glyph))
            {
                Out += "  glyph id=" + std::to_string((unsigned)Glyph->Id);
                Out += " codepoint=" + std::to_string((unsigned)Glyph->Codepoint);
                Out += " advance=" + std::to_string((int)Glyph->AdvanceX) + "," + std::to_string((int)Glyph->AdvanceY);
                Out += " offset=" + std::to_string((int)Glyph->OffsetX) + "," + std::to_string((int)Glyph->OffsetY);
                Out += "\n";
            }

            ++RunIndex;
        }

        return Out;
    }

}

qor_pp_test_case(goldenDriftSuiteCoversEveryCorpusCase)
{
    const std::string DataDir = QOR_TEST_SHAPING_DATA_DIR;
    const std::string CorpusPath = DataDir + "/goldens/corpus.tsv";

    std::string Corpus = ReadFileBytes(CorpusPath);
    qor_pp_test_check(!Corpus.empty());

    // Split into lines, strip CRLF, skip blanks and '#' comments.
    std::vector<std::string> Lines;
    {
        size_t Start = 0;
        while(Start <= Corpus.size())
        {
            size_t End = Corpus.find('\n', Start);
            std::string Line = Corpus.substr(Start, (End == std::string::npos) ? std::string::npos : End - Start);
            if(!Line.empty() && Line[Line.size() - 1] == '\r')
            {
                Line.erase(Line.size() - 1);
            }
            if(!Line.empty() && Line[0] != '#')
            {
                Lines.push_back(Line);
            }
            if(End == std::string::npos)
            {
                break;
            }
            Start = End + 1;
        }
    }

    qor_pp_test_check(Lines.size() == 34);

    int CaseIndex = 0;
    std::string FirstMismatch;

    for(const std::string &Line : Lines)
    {
        size_t FirstTab = Line.find('\t');
        size_t SecondTab = (FirstTab == std::string::npos) ? std::string::npos : Line.find('\t', FirstTab + 1);
        if(FirstTab == std::string::npos || SecondTab == std::string::npos)
        {
            qor_pp_test_fail("malformed corpus line " + std::to_string(CaseIndex) + ": " + Line);
            return;
        }

        std::string Stem = Line.substr(0, FirstTab);
        std::string RunKey = Line.substr(FirstTab + 1, SecondTab - FirstTab - 1);
        std::string Text = Line.substr(SecondTab + 1);

        std::string FontPath = DataDir + "/sample-font-" + Stem + ".ttf";
        std::string GoldenPath = DataDir + "/goldens/" + Stem + "__" + RunKey + ".txt";

        std::string Expected = ReadFileBytes(GoldenPath);
        std::string Actual = ShapeCase(FontPath, Text);

        if(Actual != Expected)
        {
            if(FirstMismatch.empty())
            {
                FirstMismatch = "case " + std::to_string(CaseIndex) + " (" + Stem + "/" + RunKey + ") drifted from its golden";
            }
        }

        ++CaseIndex;
    }

    qor_pp_test_check(CaseIndex == 34);
    qor_pp_test_check(FirstMismatch.empty());
    if(!FirstMismatch.empty())
    {
        qor_pp_test_fail(FirstMismatch);
    }
}