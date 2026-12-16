// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/unicodeproperty.md

#ifndef QOR_PP_H_TEXT_UNICODE_UNICODEPROPERTY
#define QOR_PP_H_TEXT_UNICODE_UNICODEPROPERTY

namespace qor{ namespace unicode{

    // Unicode property identifiers for the generic IUnicodeFunctions::property
    // query. Hand-written and stable: the generated tables in ucdtables_gen.hh
    // provide one packed accessor per entry and a dispatch keyed on these
    // identifiers. Enumerated properties return a value ordinal (resolve it with
    // property_value_name); binary properties return 0 or 1. Regenerate the
    // tables with tools/ucd-tables/gen_ucd_tables.py when the property set or the
    // UCD version changes; --print-enum re-emits this list.

    enum class unicode_property_t
    {
        BIDI_CLASS,
        BLOCK,
        LINE_BREAK,
        GRAPHENE_CLUSTER_BREAK,
        SENTENCE_BREAK,
        WORD_BREAK,
        HANGUL_SYLLABLE_TYPE,
        JOINING_TYPE,
        JOINING_GROUP,
        INDIC_SYLLABIC_CATEGORY,
        INDIC_POSITIONAL_CATEGORY,
        VERTICAL_ORIENTATION,
        AGE,
        NUMERIC_TYPE,
        INDIC_CONJUNCT_BREAK,
        NFC_QC,
        NFD_QC,
        NFKC_QC,
        NFKD_QC,
        ALPHABETIC,
        ASCII_HEX_DIGIT,
        BIDI_CONTROL,
        CASED,
        CASE_IGNORABLE,
        CHANGES_WHEN_CASEFOLDED,
        CHANGES_WHEN_CASEMAPPED,
        CHANGES_WHEN_LOWERCASED,
        CHANGES_WHEN_NFKC_CASEFOLDED,
        CHANGES_WHEN_TITLECASED,
        CHANGES_WHEN_UPPERCASED,
        DASH,
        DEFAULT_IGNORABLE_CODE_POINT,
        DEPRECATED,
        DIACRITIC,
        EXTENDER,
        FULL_COMPOSITION_EXCLUSION,
        GRAPHEME_BASE,
        GRAPHEME_EXTEND,
        GRAPHEME_LINK,
        HEX_DIGIT,
        HYPHEN,
        IDEOGRAPHIC,
        IDS_BINARY_OPERATOR,
        IDS_TRINARY_OPERATOR,
        IDS_UNARY_OPERATOR,
        ID_COMPAT_MATH_CONTINUE,
        ID_COMPAT_MATH_START,
        ID_CONTINUE,
        ID_START,
        JOIN_CONTROL,
        LOGICAL_ORDER_EXCEPTION,
        LOWERCASE,
        MATH,
        MODIFIER_COMBINING_MARK,
        NONCHARACTER_CODE_POINT,
        OTHER_ALPHABETIC,
        OTHER_DEFAULT_IGNORABLE_CODE_POINT,
        OTHER_GRAPHEME_EXTEND,
        OTHER_ID_CONTINUE,
        OTHER_ID_START,
        OTHER_LOWERCASE,
        OTHER_MATH,
        OTHER_UPPERCASE,
        PATTERN_SYNTAX,
        PATTERN_WHITE_SPACE,
        PREPENDED_CONCATENATION_MARK,
        QUOTATION_MARK,
        RADICAL,
        REGIONAL_INDICATOR,
        SENTENCE_TERMINAL,
        SOFT_DOTTED,
        TERMINAL_PUNCTUATION,
        UNIFIED_IDEOGRAPH,
        UPPERCASE,
        VARIATION_SELECTOR,
        WHITE_SPACE,
        XID_CONTINUE,
        XID_START
    };

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_UNICODEPROPERTY