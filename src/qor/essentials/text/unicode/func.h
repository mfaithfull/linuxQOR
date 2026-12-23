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
    enum class case_fold_mode_t
    {
        SIMPLE,
        FULL,
        TURKIC_SIMPLE,
        TURKIC_FULL
    };

    // Normalization form selecting the target normal form (UTS #10).
    enum class normalization_form_t
    {
        NFC,
        NFD,
        NFKC,
        NFKD
    };

    // One candidate full-case mapping from a SpecialCasing.txt row.
    struct special_casing_mapping_t
    {
        case_direction_t direction;
        std::span<const codepoint_t> mapped;
        std::span<const std::string_view> conditions;
    };

    // A shaping environment in which a standardised variation's appearance differs.
    enum class shaping_environment_t
    {
        ISOLATE,
        INITIAL,
        MEDIAL,
        FINAL
    };

    // One standardised variation sequence (StandardizedVariants.txt).
    struct standardized_variant_t
    {
        std::string_view description;
        std::span<const shaping_environment_t> environments;
    };

    // One collation element from the DUCET (allkeys.txt): the primary,
    // secondary and tertiary weights of a single collation element.
    struct collation_weight_t
    {
        uint16_t primary;
        uint16_t secondary;
        uint16_t tertiary;
    };

    // East_Asian_Width property value (UAX #11), the six UCD codes the
    // EAST_ASIAN_WIDTH property returns. Ordinals match the generated ucd_ea
    // table: 0=A (Ambiguous), 1=F (Fullwidth), 2=H (Halfwidth), 3=N (Neutral),
    // 4=Na (Narrow), 5=W (Wide); unlisted codepoints default to N.
    enum class east_asian_width_t
    {
        AMBIGUOUS = 0,
        FULLWIDTH = 1,
        HALFWIDTH = 2,
        NEUTRAL   = 3,
        NARROW    = 4,
        WIDE      = 5
    };

    class IUnicodeFunctions
    {
    public:
        virtual ~IUnicodeFunctions() = default;
        virtual combining_class_t combining_class(codepoint_t _unicode) = 0;
        virtual unsigned int eastasian_width(codepoint_t _unicode) = 0;
        virtual general_category_t general_category(codepoint_t _unicode) = 0;
        virtual codepoint_t mirroring(codepoint_t _unicode) = 0;
        virtual enum script script(codepoint_t _unicode) = 0;
        virtual bool compose(codepoint_t a, codepoint_t b, codepoint_t* ab) = 0;
        virtual bool decompose(codepoint_t ab, codepoint_t* a, codepoint_t* b) = 0;
        virtual unsigned int decompose_compatibility(codepoint_t u, codepoint_t* decomposed) = 0;
        // Normalize a codepoint to the given form: writes the normalized
        // sequence into out and returns its length.
        virtual unsigned int normalize(codepoint_t _unicode, normalization_form_t form, codepoint_t* out) = 0;
        // Generic property query. Enumerated properties return a value ordinal
        // (resolve with property_value_name); binary properties return 0 or 1.
        virtual uint32_t property(codepoint_t _unicode, unicode_property_t prop) = 0;
        // Resolve an enumerated property ordinal to its UCD value name. Binary
        // properties and out-of-range ordinals return nullptr.
        virtual const char* property_value_name(unicode_property_t prop, uint32_t value) = 0;
        // Scripts a codepoint is commonly used in; a single-script codepoint
        // yields its single Script value. The span views static table data.
        virtual std::span<const enum script> script_extensions(codepoint_t _unicode) = 0;
        // Numeric_Value (UnicodeData.txt field 8) as an exact rational;
        // std::nullopt when the codepoint has none.
        virtual std::optional<numeric_value_t> numeric_value(codepoint_t _unicode) = 0;
        // Decimal digit value (0-9) for Nd codepoints; std::nullopt for
        // non-digits (Nl, No, letters, out-of-range).
        virtual std::optional<uint8_t> digit_value(codepoint_t _unicode) = 0;
        // NFKC case fold (NFKC_CF): writes the folded sequence into out and
        // returns its length; identity when no fold is recorded.
        virtual unsigned int nfkc_case_fold(codepoint_t _unicode, codepoint_t* out) = 0;
        // NFKC simple case folding (NFKC_SCF); same contract as nfkc_case_fold.
        virtual unsigned int nfkc_simple_case_fold(codepoint_t _unicode, codepoint_t* out) = 0;
        // Simple case mapping (UnicodeData.txt fields 12-14); a code point with
        // no mapping in the given direction maps to itself.
        virtual codepoint_t simple_case(codepoint_t _unicode, case_direction_t direction) = 0;
        // Default case fold (CaseFolding.txt) in the given mode: writes the
        // folded sequence into out and returns its length.
        virtual unsigned int case_fold(codepoint_t _unicode, case_fold_mode_t mode, codepoint_t* out) = 0;
        // SpecialCasing.txt candidates for u: one per direction, each carrying
        // the row's condition tags; empty span when u is absent.
        virtual std::span<const special_casing_mapping_t> special_casing(codepoint_t _unicode) = 0;
        // The standardised variation sequence for the base + selector pair, if
        // listed; std::nullopt otherwise.
        virtual std::optional<standardized_variant_t> standardized_variant(codepoint_t _base, codepoint_t _selector) = 0;
    };

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_FUNCS