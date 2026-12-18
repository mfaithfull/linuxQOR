// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/golden.md

// Golden tooling: drives the unmodified reference shaper over input and emits the
// baseline glyph output the ported copy is checked against (plan D7 / Step G).

#include "src/configuration/configuration.h"
#include "kb_text_shape.h"

#include <stdio.h>
#include <string.h>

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