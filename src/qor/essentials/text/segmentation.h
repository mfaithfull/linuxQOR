// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/segmentation.md

#ifndef QOR_PP_H_TEXT_SEGMENTATION
#define QOR_PP_H_TEXT_SEGMENTATION

#include "src/configuration/configuration.h"
#include <vector>

namespace qor{

    //UAX #29 word-boundary positions over a whole codepoint sequence. Position p is
    //the junction before codepoint p; p = N is end-of-text. The bounds tile [0, N).
    //Contract: segmentation.md.
    qor_pp_module_interface(QOR_TEXT) void WordBreakPositions(
        std::vector<int>& out,
        const std::vector<uint32_t>& in);

    //UAX #14 line-break positions (soft + hard) over a whole codepoint sequence,
    //same position convention; the bounds tile [0, N). The engine emits no sot at
    //position 0 for lines, so 0 is prepended here; the leading segment survives.
    //Kinsoku style defaults to NORMAL. Contract: segmentation.md.
    qor_pp_module_interface(QOR_TEXT) void LineBreakPositions(
        std::vector<int>& out,
        const std::vector<uint32_t>& in);

    //UAX #29 grapheme-boundary positions over a whole codepoint sequence. Position
    //p is the junction before codepoint p; p = N is end-of-text. The engine emits
    //sot at 0 and eot at N, so the bounds tile [0, N) exactly (probe-confirmed,
    //qor_text_plan_8b). A grapheme is a visual unit and may span several codepoints
    //(combining marks, ZWJ sequences, RI pairs, Hangul Jamo, skin-tone modifiers).
    //Contract: segmentation.md.
    qor_pp_module_interface(QOR_TEXT) void GraphemeBreakPositions(
        std::vector<int>& out,
        const std::vector<uint32_t>& in);

    //True when the codepoint range [start, end) contains at least one letter or
    //digit - a "word" token in the ordinary sense. Drops space-, punctuation-
    //and symbol-only runs so Words() yields words, not UAX #29's raw segments.
    //Letters are the Alphabetic property (range-based, complete for the CJK and
    //Hangul blocks the trimmed UnicodeData.txt leaves gc-blind); digits are Nd.
    //Contract: segmentation.md.
    qor_pp_module_interface(QOR_TEXT) bool IsWordToken(
        const std::vector<uint32_t>& in,
        int start,
        int end);

}//qor

#endif//QOR_PP_H_TEXT_SEGMENTATION