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

using namespace qor::textshaping;

int main(int argc, char** argv)
{
    const char* FontPath = argc > 1 ? argv[1] : "test/data/sample-font-roboto-regular.ttf";
    const char* Text = argc > 2 ? argv[2] : "Roboto";

    kbts_shape_context* Context = kbts_CreateShapeContext(0, 0);
    if(Context == 0)
    {
        fprintf(stderr, "failed to create shape context\n");
        return 1;
    }

    if(kbts_ShapePushFontFromFile(Context, FontPath, 0) == 0)
    {
        fprintf(stderr, "failed to push font '%s'\n", FontPath);
        kbts_DestroyShapeContext(Context);
        return 1;
    }

    kbts_ShapeBegin(Context, KBTS_DIRECTION_DONT_KNOW, KBTS_LANGUAGE_DONT_KNOW);
    kbts_ShapeUtf8(Context, Text, (int)strlen(Text), KBTS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX);
    kbts_ShapeEnd(Context);

    kbts_run Run;
    int RunIndex = 0;
    while(kbts_ShapeRun(Context, &Run))
    {
        printf("run %d script=%d direction=%d\n", RunIndex, (int)Run.Script, (int)Run.Direction);
        kbts_glyph* Glyph;
        while(kbts_GlyphIteratorNext(&Run.Glyphs, &Glyph))
        {
            printf("  glyph id=%u codepoint=%u advance=%d,%d offset=%d,%d\n",
                (unsigned)Glyph->Id, (unsigned)Glyph->Codepoint,
                (int)Glyph->AdvanceX, (int)Glyph->AdvanceY,
                (int)Glyph->OffsetX, (int)Glyph->OffsetY);
        }
        ++RunIndex;
    }

    kbts_DestroyShapeContext(Context);
    return 0;
}