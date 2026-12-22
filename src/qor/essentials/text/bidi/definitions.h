// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/bidi/definitions.md

#ifndef QOR_PP_H_TEXT_BIDI_DEFINITIONS
#define QOR_PP_H_TEXT_BIDI_DEFINITIONS

#include <stdint.h>

namespace qor{ namespace bidi{

    // The bidirectional classes the resolver distinguishes (tr9-52 Table 4),
    // mapped from the UCD BIDI_CLASS ordinals (ucd_bc_names ordering). The
    // formatting characters are carried so the X-pass can tell them apart.
    enum class bidi_class_t : uint8_t
    {
        L,
        R,
        AL,
        EN,
        ES,
        ET,
        AN,
        CS,
        NSM,
        BN,
        B,
        S,
        WS,
        ON,
        LRE,
        LRO,
        RLE,
        RLO,
        PDF,
        LRI,
        RLI,
        FSI,
        PDI,
    };

    // Maximum explicit embedding depth (BD2). Constant since UBA 6.3.0; I1/I2
    // can reach max_depth+1 during implicit resolution.
    constexpr int MAX_DEPTH = 125;

    // Bracket stack size for BD16 pairing (exactly 63 elements). Independent of
    // the break engine's 64-slot TS_bracket stack.
    constexpr int BRACKET_STACK_SIZE = 63;

    // Embedding level. uint8_t suffices: max_depth is 125 (BD2), and I1/I2 can
    // reach max_depth+1 = 126.
    typedef uint8_t bidi_level_t;

    // Directional override status (BD6, Table 2).
    enum class bidi_override_status_t : uint8_t
    {
        NEUTRAL,
        LEFT_TO_RIGHT,
        RIGHT_TO_LEFT,
    };

    // Text ordering type (tr9-52 Table 3): L or R. Even embedding levels are L,
    // odd are R (BD3); sos/eos at isolating-run-sequence boundaries use the same
    // values.
    enum class bidi_order_t : uint8_t
    {
        L,
        R,
    };

}}//qor::bidi

#endif//QOR_PP_H_TEXT_BIDI_DEFINITIONS