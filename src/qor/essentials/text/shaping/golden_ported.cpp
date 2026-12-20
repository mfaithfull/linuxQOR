// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/golden_ported.md

// Drift driver: drives the ported qor_textshaping implementation over input and
// emits the same glyph output as the reference golden tool, so the port is
// checked against the committed goldens at every transformation stage
// (plan D7 / Step D). golden.cpp stays reference-only; this executable is never
// linked into the shipped module. The ported implementation sources are held in
// a CMake variable shared with the qor_textshaping library so the two cannot
// drift apart.

#include "src/configuration/configuration.h"
#include "qor_textshaping.h"

#include <stdio.h>
#include <string.h>
#include <string>
#include <fstream>
#include <iterator>

using namespace qor::textshaping;

// The text run is either given literally or as the path to a UTF-8 file. Script
// runs (Arabic, Indic, ...) do not survive the Windows ANSI argv decoding, so
// the corpus passes them as files; literal mode keeps the ASCII cases working.
// Mirrors golden.cpp so the reference and the ported driver read input identically.
static std::string ReadTextOrLiteral(const char* Arg)
{
    std::ifstream In(Arg, std::ios::binary);
    if (In)
    {
        return std::string(std::istreambuf_iterator<char>(In), std::istreambuf_iterator<char>());
    }
    return Arg;
}

int main(int argc, char** argv)
{
    const char* FontPath = argc > 1 ? argv[1] : "test/data/sample-font-roboto-regular.ttf";
    std::string Text = argc > 2 ? ReadTextOrLiteral(argv[2]) : std::string("Roboto");

    TS_shape_context* Context = TS_CreateShapeContext(0, 0);
    if(Context == 0)
    {
        fprintf(stderr, "failed to create shape context\n");
        return 1;
    }

    if(TS_ShapePushFontFromFile(Context, FontPath, 0) == 0)
    {
        fprintf(stderr, "failed to push font '%s'\n", FontPath);
        TS_DestroyShapeContext(Context);
        return 1;
    }

    TS_ShapeBegin(Context, QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_LANGUAGE_DONT_KNOW);
    TS_ShapeUtf8(Context, Text.c_str(), (int)Text.size(), QOR_PP_TS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX);
    TS_ShapeEnd(Context);

    TS_run Run;
    int RunIndex = 0;
    while(TS_ShapeRun(Context, &Run))
    {
        printf("run %d script=%d direction=%d\n", RunIndex, (int)Run.Script, (int)Run.Direction);
        TS_glyph* Glyph;
        while(TS_GlyphIteratorNext(&Run.Glyphs, &Glyph))
        {
            printf("  glyph id=%u codepoint=%u advance=%d,%d offset=%d,%d\n",
                (unsigned)Glyph->Id, (unsigned)Glyph->Codepoint,
                (int)Glyph->AdvanceX, (int)Glyph->AdvanceY,
                (int)Glyph->OffsetX, (int)Glyph->OffsetY);
        }
        ++RunIndex;
    }

    TS_DestroyShapeContext(Context);
    return 0;
}