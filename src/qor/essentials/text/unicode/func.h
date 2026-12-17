// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/func.md

#ifndef QOR_PP_H_TEXT_UNICODE_FUNCS
#define QOR_PP_H_TEXT_UNICODE_FUNCS

#include <span>
#include <string_view>
#include <cstdint>
#include <optional>
#include "codepoint.h"
#include "generalcategory.h"
#include "combiningclass.h"
#include "scripts.h"
#include "unicodeproperty.h"

namespace qor{ namespace unicode{

    struct numeric_value_t
    {
        int64_t numerator;
        int64_t denominator;   // always > 0; value = numerator / denominator; reduced by gcd
    };

    // Direction of a simple case mapping (UnicodeData.txt fields 12-14).
    enum class case_direction_t
    {
        UPPER,
        LOWER,
        TITLE
    };

    // Case-folding mode selecting which CaseFolding.txt statuses apply.
    // SIMPLE folds with the common + simple mappings; FULL with the common +
    // full mappings (strings may grow); the TURKIC variants additionally apply
    // the Turkic replacement for uppercase I and dotted I (tr/az locales).
    enum class case_fold_mode_t
    {
        SIMPLE,
        FULL,
        TURKIC_SIMPLE,
        TURKIC_FULL
    };

    // One candidate full-case mapping from a SpecialCasing.txt row: the mapped
    // code-point sequence for one direction, with the row's condition tags. An
    // empty mapped sequence means the code point is removed in that direction;
    // empty conditions means the mapping is unconditional. Conditions are BCP 47
    // language tags (e.g. "tr", "az", "lt") and casing contexts (e.g.
    // "Final_Sigma", "After_I", "More_Above", "After_Soft_Dotted",
    // "Not_Before_Dot"), spelled as in the UCD file; case distinctions in the
    // condition list are not significant.
    struct special_casing_mapping_t
    {
        case_direction_t direction;
        std::span<const codepoint_t> mapped;
        std::span<const std::string_view> conditions;
    };

    // A shaping environment in which a standardised variation sequence's
    // appearance differs (StandardizedVariants.txt field 2: the isolate,
    // initial, medial and final positions of a word).
    enum class shaping_environment_t
    {
        ISOLATE,
        INITIAL,
        MEDIAL,
        FINAL
    };

    // One standardised variation sequence (StandardizedVariants.txt): the
    // appearance description of the base + variation-selector sequence, and
    // the shaping environments in which that appearance differs. An empty
    // environments span means the file records no environment restriction.
    struct standardized_variant_t
    {
        std::string_view description;
        std::span<const shaping_environment_t> environments;
    };

    class IUnicodeFunctions
    {
    public:
        virtual combining_class_t combining_class(codepoint_t _unicode) = 0;
        virtual unsigned int eastasian_width(codepoint_t _unicode) = 0;
        virtual general_category_t general_category(codepoint_t _unicode) = 0;
        virtual codepoint_t mirroring(codepoint_t _unicode) = 0;
        virtual enum script script(codepoint_t _unicode) = 0;
        virtual bool compose(codepoint_t a, codepoint_t b, codepoint_t* ab) = 0;
        virtual bool decompose(codepoint_t ab, codepoint_t* a, codepoint_t* b) = 0;
        virtual unsigned int decompose_compatibility(codepoint_t u, codepoint_t* decomposed) = 0;
        // Generic property query. Enumerated properties return a value ordinal
        // (resolve with property_value_name); binary properties return 0 or 1.
        virtual uint32_t property(codepoint_t _unicode, unicode_property_t prop) = 0;
        // Resolve an enumerated property ordinal to its UCD value name. Binary
        // properties and out-of-range ordinals return nullptr.
        virtual const char* property_value_name(unicode_property_t prop, uint32_t value) = 0;
        // Script_Extensions: the set of scripts a codepoint is commonly used in.
        // A codepoint absent from ScriptExtensions.txt is single-script, so the
        // span holds its single Script value. The span views static table data
        // and never owns it.
        virtual std::span<const enum script> script_extensions(codepoint_t _unicode) = 0;
        // Numeric_Value (UnicodeData.txt field 8) as an exact rational. std::optional
        // cannot live in the C function-pointer table, so this is C++-only and
        // unicode_funcs_t deliberately has no entry for it (as with script_extensions).
        virtual std::optional<numeric_value_t> numeric_value(codepoint_t _unicode) = 0;
        // NFKC case folding (NFKC_CF, DerivedNormalizationProps.txt). Writes the
        // folded code-point sequence for u into out and returns its length. A code
        // point with no recorded folding folds to itself (out[0] = u, length 1); a
        // code point the UCD maps to the empty string (default-ignorables such as
        // U+00AD, UAX #44 section 4.2.11) yields length 0. The caller's buffer must
        // hold the longest fold sequence — the generator reports the maximum (18 code
        // points in UCD 18.0). The signature is plain C, so unicode_funcs_t carries
        // an entry for it.
        virtual unsigned int nfkc_case_fold(codepoint_t _unicode, codepoint_t* out) = 0;
        // NFKC simple case folding (NFKC_SCF); same contract as nfkc_case_fold.
        virtual unsigned int nfkc_simple_case_fold(codepoint_t _unicode, codepoint_t* out) = 0;
        // Simple case mapping (UnicodeData.txt fields 12-14): the simple
        // uppercase/lowercase/titlecase mapping for u in the given direction. A
        // code point with no mapping in that direction maps to itself.
        // Single-codepoint in/out, so unicode_funcs_t carries an entry for it.
        virtual codepoint_t simple_case(codepoint_t _unicode, case_direction_t direction) = 0;
        // Default case folding (CaseFolding.txt) in the given mode. Writes the
        // folded code-point sequence for u into out and returns its length. A
        // code point with no recorded folding folds to itself (out[0] = u,
        // length 1). The caller's buffer must hold the longest fold sequence
        // (the generator reports the maximum; 3 code points in UCD 18.0). The
        // signature is plain C, so unicode_funcs_t carries an entry for it.
        virtual unsigned int case_fold(codepoint_t _unicode, case_fold_mode_t mode, codepoint_t* out) = 0;
        // SpecialCasing.txt candidates for u: every full-case mapping row that
        // lists u, one candidate per direction (LOWER/TITLE/UPPER), each
        // carrying the row's condition tags (BCP 47 locale tags and casing
        // contexts) so the string-level full-case code can select by locale
        // and apply the final-sigma / After_I / More_Above / After_Soft_Dotted
        // scans. A code point absent from SpecialCasing.txt has no candidates
        // (its full case is its simple mapping or identity). The span views
        // static table data and never owns it. std::span / std::string_view
        // cannot live in the C function-pointer table, so this is C++-only and
        // unicode_funcs_t deliberately has no entry for it (as with
        // script_extensions and numeric_value).
        virtual std::span<const special_casing_mapping_t> special_casing(codepoint_t _unicode) = 0;
        // StandardizedVariants.txt: the standardised variation sequence for
        // the base + variation-selector pair, if the pair is listed in the
        // file; std::nullopt otherwise (the selector does not select a
        // standardised appearance for the base). Ideographic (UTS #37) and
        // emoji (UTS #51) variation sequences are not in
        // StandardizedVariants.txt. std::string_view / std::span cannot live
        // in the C function-pointer table, so this is C++-only and
        // unicode_funcs_t deliberately has no entry for it (as with
        // script_extensions, numeric_value and special_casing).
        virtual std::optional<standardized_variant_t> standardized_variant(codepoint_t _base, codepoint_t _selector) = 0;
    };

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_FUNCS