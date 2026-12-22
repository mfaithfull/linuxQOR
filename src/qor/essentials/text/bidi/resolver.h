// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/bidi/resolver.md

#ifndef QOR_PP_H_TEXT_BIDI_RESOLVER
#define QOR_PP_H_TEXT_BIDI_RESOLVER

#include <vector>

#include "definitions.h"

namespace qor{ namespace bidi{

    // Map a UCD BIDI_CLASS ordinal (ucd_bc_names ordering, UCD 18.0.0) to a
    // bidi_class_t. The ordinal pin test guards the ordering.
    bidi_class_t BidiClassFromUcdOrdinal(uint32_t Ordinal);

    // Read the Bidi_Class of a codepoint through qor_unicode.
    bidi_class_t BidiClass(int Codepoint);

    // P2/P3 over [Start, End): first strong type (L, AL, R), skipping isolate
    // content; AL/R -> 1, L or none -> 0.
    int AutoParagraphLevel(const int* Utf32, int Start, int End);

    // Explicit paragraph level (HL1-style) when ExplicitLevel >= 0, else P2/P3.
    int EffectiveParagraphLevel(const int* Utf32, int Count, int ExplicitLevel);

    // X1-X8 explicit-level pass: per-codepoint embedding levels and the
    // resolved bidi types (after the X5a/X5b/X6/X6a override resets). B takes
    // the paragraph level and terminates all scopes. Formatting characters are
    // retained in Levels per tr9-52 §5.2 (RLE/LRE/RLO/LRO take the enclosing
    // level, PDF the post-termination level, BN the top level).
    void ResolveExplicitLevels(const int* Utf32, int Count, int ParagraphLevel,
                               std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types);

    // X10 + W1-W7 + N0-N2 + I1-I2 implicit resolution, in place on Types and
    // Levels. Operates on the whole paragraph as a single isolating run sequence
    // (Resolve treats input as one paragraph); sos/eos derive from the boundary
    // levels against the paragraph level. Mutates Types (weak/neutral resolution)
    // and Levels (implicit levels).
    void ResolveImplicit(const int* Utf32, int Count, int ParagraphLevel,
                         std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types);

    // L1-L4 display ordering. L1 resets separator/trailing-whitespace levels to
    // the paragraph level (original types); L2 reverses level runs to produce the
    // visual order; L4 mirrors codepoints whose resolved level is odd. L3 is
    // skipped (a rendering-engine concern). X9-removed characters are excluded
    // from the display order. Levels is a working copy (the caller's output
    // Levels stays pre-L1).
    void ResolveVisualOrder(const int* Utf32, int Count, int ParagraphLevel,
                            std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types,
                            std::vector<int>& VisualOrder);

}}//qor::bidi

#endif//QOR_PP_H_TEXT_BIDI_RESOLVER