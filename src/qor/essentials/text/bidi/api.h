// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/bidi/api.md

#ifndef QOR_PP_H_TEXT_BIDI_API
#define QOR_PP_H_TEXT_BIDI_API

#include "src/configuration/configuration.h"

#include <vector>

namespace qor{ namespace bidi{

    // qor_bidi's single exported seam (qor_text_plan_4 §4.6): UAX #9 (tr9-52)
    // bidirectional resolution over raw Utf32 codepoint buffers. Stateless; the
    // engine is per-paragraph. Links qor_unicode only.
    class qor_pp_module_interface(QOR_BIDI) BidiResolver
    {
    public:

        BidiResolver();

        BidiResolver(const BidiResolver & src) = delete;
        BidiResolver & operator =(const BidiResolver & src) = delete;

        BidiResolver(BidiResolver && src) noexcept;
        BidiResolver & operator =(BidiResolver && src) noexcept;

        ~BidiResolver();

        // P2/P3 auto-detection, or an explicit paragraph level (HL1-style) when
        // ExplicitLevel >= 0.
        static int ParagraphLevel(const int* Utf32, int Count, int ExplicitLevel);

        // Full resolution of one paragraph: per-codepoint embedding levels
        // (X/W/N/I), and optionally the display order (L1-L4 + mirroring).
        // Out-params resized to Count. ExplicitLevel >= 0 overrides P2/P3
        // (HL1-style); -1 auto-detects. VisualOrder == nullptr requests levels
        // only. The input is treated as a single paragraph; callers split on
        // separator (B) characters themselves.
        static void Resolve(const int* Utf32, int Count, std::vector<uint8_t>& Levels,
                            std::vector<int>* VisualOrder, int ExplicitLevel);
    };

}}//qor::bidi

#endif//QOR_PP_H_TEXT_BIDI_API