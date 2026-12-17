// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/ucdfunctions.md

#include "src/configuration/configuration.h"
#include <algorithm>
#include <vector>
#include "ucdfunctions.h"
#include "ucdtables_gen.hh"

namespace qor{ namespace unicode {

    static int _cmp_pair (const void *_key, const void *_item)
    {
        uint64_t& a = * (uint64_t*) _key;
        uint64_t b = (* (uint64_t*) _item) & encode3(0x1FFFFFu, 0x1FFFFFu, 0);

        return a < b ? -1 : a > b ? +1 : 0;
    }

    static int _cmp_pair_11_7_14 (const void *_key, const void *_item)
    {
        uint32_t& a = * (uint32_t*) _key;
        uint32_t b = (* (uint32_t*) _item) & encode3_11_7_14(0x1FFFFFu, 0x1FFFFFu, 0);

        return a < b ? -1 : a > b ? +1 : 0;
    }

    template <typename Type, unsigned int n>
    static inline unsigned int ARRAY_LENGTH (const Type (&)[n]) { return n; }

    template <typename V, typename K, typename ...Ts>
    static inline bool hb_bsearch_impl (unsigned *pos, /* Out */ const K& key, V* base, size_t nmemb, size_t stride, int (*compar)(const void *_key, const void *_item, Ts... _ds), Ts... ds)
    {
        int min = 0, max = (int) nmemb - 1;
        while (min <= max)
        {
            int mid = ((unsigned int) min + (unsigned int) max) / 2;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-align"
            V* p = (V*) (((const char *) base) + (mid * stride));
#pragma GCC diagnostic pop
            int c = compar ((const void *) std::addressof (key), (const void *) p, ds...);
            if (c < 0)
                max = mid - 1;
            else if (c > 0)
                min = mid + 1;
            else
            {
                *pos = mid;
                return true;
            }
        }
        *pos = min;
        return false;
    }

    template <typename V, typename K>
    static inline V* hb_bsearch (const K& key, V* base, size_t nmemb, size_t stride /*= sizeof (V)*/, int (*compar)(const void *_key, const void *_item) /*= _hb_cmp_method<K, V>*/)
    {
        unsigned pos;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-align"
        return hb_bsearch_impl (&pos, key, base, nmemb, stride, compar) ?
            (V*) (((const char *) base) + (pos * stride)) : nullptr;
#pragma GCC diagnostic pop
    }

    template <typename V, typename K, typename ...Ts>
    static inline V* hb_bsearch (const K& key, V* base, size_t nmemb, size_t stride, int (*compar)(const void *_key, const void *_item, Ts... _ds), Ts... ds)
    {
        unsigned pos;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-align"
        return hb_bsearch_impl (&pos, key, base, nmemb, stride, compar, ds...) ?
            (V*) (((const char *) base) + (pos * stride)) : nullptr;
#pragma GCC diagnostic pop
    }

    combining_class_t UCDFunctions::combining_class(codepoint_t cp)
    {
        return (combining_class_t) ucd_ccc(cp);
    }

    unsigned int UCDFunctions::eastasian_width(codepoint_t cp)
    {
        // East_Asian_Width ordinal from the generated table: 0=N 1=Na 2=W 3=F
        // 4=A 5=H. Wide (W) and Fullwidth (F) occupy two terminal cells; every
        // other category occupies one.
        unsigned int eaw = ucd_eaw(cp);
        return (eaw == 2u || eaw == 3u) ? 2u : 1u;
    }

    general_category_t UCDFunctions::general_category(codepoint_t cp)
    {
        return (general_category_t) ucd_gc(cp);
    }

    codepoint_t UCDFunctions::mirroring(codepoint_t cp)
    {
        return cp + ucd_bmg(cp);
    }

    enum script UCDFunctions::script(codepoint_t cp)
    {
        return ucd_sc_map[ucd_sc(cp)];
    }

    bool UCDFunctions::compose(codepoint_t a, codepoint_t b, codepoint_t* ab)
    {
        // Hangul is handled algorithmically.
        if (compose_hangul(a, b, ab)) return true;

        codepoint_t u = 0;

        if ((a & 0xFFFFF800u) == 0x0000u && (b & 0xFFFFFF80) == 0x0300u)
        {
            // If "a" is small enough and "b" is in the U+0300 range, the composition data is encoded in a 32bit array sorted by "a,b" pair.
            uint32_t k = encode3_11_7_14(a, b, 0);
            const uint32_t *v = hb_bsearch (k, ucd_dm2_u32_map, ARRAY_LENGTH(ucd_dm2_u32_map), sizeof (*ucd_dm2_u32_map), _cmp_pair_11_7_14);
            if(!v) return false;
            u = decode3_11_7_14_3(*v);
        }
        else
        {
            // Otherwise it is stored in a 64bit array sorted by "a,b" pair.
            uint64_t k = encode3(a, b, 0);
            const uint64_t *v = hb_bsearch(k, ucd_dm2_u64_map, ARRAY_LENGTH(ucd_dm2_u64_map), sizeof (*ucd_dm2_u64_map), _cmp_pair);
            if(!v) return false;
            u = decode3_3(*v);
        }

        if(!u) return false;
        *ab = u;
        return true;
    }

    bool UCDFunctions::decompose(codepoint_t ab, codepoint_t* a, codepoint_t* b)
    {
        if (decompose_hangul(ab, a, b)) return true;

        unsigned i = ucd_dm(ab);

        // If no data, there's no decomposition.
        if (!i) return false;
        i--;

        //Check if it's a single-character decomposition.
        if( i < ARRAY_LENGTH(ucd_dm1_p0_map) + ARRAY_LENGTH(ucd_dm1_p2_map))
        {
            // Single-character decompositions currently are only in plane 0 or plane 2.
            if (i < ARRAY_LENGTH(ucd_dm1_p0_map))
            {
                // Plane 0
                *a = ucd_dm1_p0_map[i];
            }
            else
            {
                // Plane 2.
                i -= ARRAY_LENGTH(ucd_dm1_p0_map);
                *a = 0x20000 | ucd_dm1_p2_map[i];
            }
            *b = 0;
            return true;
        }

        i -= ARRAY_LENGTH(ucd_dm1_p0_map) + ARRAY_LENGTH(ucd_dm1_p2_map);

        // Otherwise they are encoded either in a 32bit array or a 64bit array.
        if(i < ARRAY_LENGTH(ucd_dm2_u32_map))
        {
            // 32bit array.
            uint32_t v = ucd_dm2_u32_map[i];
            *a = decode3_11_7_14_1(v);
            *b = decode3_11_7_14_2(v);
            return true;
        }

        i -= ARRAY_LENGTH(ucd_dm2_u32_map);

        // 64bit array.
        uint64_t v = ucd_dm2_u64_map[i];
        *a = decode3_1(v);
        *b = decode3_2(v);
        return true;
    }

    unsigned int UCDFunctions::decompose_compatibility(codepoint_t u, codepoint_t* decomposed)
    {
        // Binary search over the sparse sorted compatibility decomposition keys.
        const uint32_t* end = ucd_cd_keys + ARRAY_LENGTH(ucd_cd_keys);
        const uint32_t* it = std::lower_bound(ucd_cd_keys, end, u);
        if (it != end && *it == u)
        {
            size_t i = it - ucd_cd_keys;
            uint32_t start = ucd_cd_start[i];
            uint32_t count = ucd_cd_count[i];
            for (uint32_t j = 0; j < count; ++j)
            {
                decomposed[j] = ucd_cd_flat[start + j];
            }
            return count;
        }
        return 0;
    }

    // Recursively decompose a codepoint into its canonical decomposition
    // sequence (UAX #15 canonical decomposition). Walks decompose() (which
    // handles Hangul algorithmically) until every leaf has no decomposition.
    static void canonical_decompose_recursive(UCDFunctions& funcs, codepoint_t cp, std::vector<codepoint_t>& out)
    {
        codepoint_t a = 0, b = 0;
        if (funcs.decompose(cp, &a, &b))
        {
            canonical_decompose_recursive(funcs, a, out);
            if (b != 0)
            {
                canonical_decompose_recursive(funcs, b, out);
            }
        }
        else
        {
            out.push_back(cp);
        }
    }

    // Canonical ordering per UAX #15 section 6.2: starters (ccc=0) anchor the
    // sequence; non-starters (ccc>0) are inserted after the last starter and
    // sorted by combining class (stable: same ccc retains original order).
    static void canonical_order(std::vector<codepoint_t>& seq)
    {
        if (seq.size() < 2) return;
        std::vector<codepoint_t> result;
        result.reserve(seq.size());
        for (codepoint_t c : seq)
        {
            uint8_t ccc = ucd_ccc(c);
            if (ccc == 0)
            {
                result.push_back(c);
            }
            else
            {
                int last_starter = -1;
                for (int i = (int)result.size() - 1; i >= 0; --i)
                {
                    if (ucd_ccc(result[i]) == 0)
                    {
                        last_starter = i;
                        break;
                    }
                }
                int insert_pos = last_starter + 1;
                while (insert_pos < (int)result.size() && ucd_ccc(result[insert_pos]) <= ccc)
                {
                    ++insert_pos;
                }
                result.insert(result.begin() + insert_pos, c);
            }
        }
        seq.swap(result);
    }

    // Greedy canonical recomposition for NFC: scan left to right, compose
    // adjacent pairs via compose() (which handles Hangul algorithmically),
    // skipping any codepoint in FULL_COMPOSITION_EXCLUSION.
    static void greedy_recompose(UCDFunctions& funcs, std::vector<codepoint_t>& seq)
    {
        if (seq.size() < 2) return;
        std::vector<codepoint_t> result;
        result.reserve(seq.size());
        result.push_back(seq[0]);
        for (size_t i = 1; i < seq.size(); ++i)
        {
            codepoint_t composed = 0;
            if (funcs.compose(result.back(), seq[i], &composed) &&
                ucd_full_composition_exclusion(composed) == 0)
            {
                result.back() = composed;
            }
            else
            {
                result.push_back(seq[i]);
            }
        }
        seq.swap(result);
    }

    // Compatibility + canonical decomposition for NFKD: first decompose
    // compatibility, then recursively canonical-decompose each result, then
    // canonical order. This is the first step of both NFKD and NFKC.
    static void compat_canonical_decompose(UCDFunctions& funcs, codepoint_t cp, std::vector<codepoint_t>& out)
    {
        codepoint_t buf[20] = {0};
        unsigned int n = funcs.decompose_compatibility(cp, buf);
        if (n == 0)
        {
            // No compatibility decomposition: just canonical decomposition.
            canonical_decompose_recursive(funcs, cp, out);
        }
        else
        {
            // Compatibility decomposition: recursively canonical-decompose each result.
            for (unsigned int i = 0; i < n; ++i)
            {
                canonical_decompose_recursive(funcs, buf[i], out);
            }
        }
    }

    unsigned int UCDFunctions::normalize(codepoint_t cp, normalization_form_t form, codepoint_t* out)
    {
        switch (form)
        {
        case normalization_form_t::NFD:
        {
            std::vector<codepoint_t> seq;
            canonical_decompose_recursive(*this, cp, seq);
            canonical_order(seq);
            for (size_t i = 0; i < seq.size(); ++i)
            {
                out[i] = seq[i];
            }
            return (unsigned int)seq.size();
        }
        case normalization_form_t::NFC:
        {
            std::vector<codepoint_t> seq;
            canonical_decompose_recursive(*this, cp, seq);
            canonical_order(seq);
            greedy_recompose(*this, seq);
            canonical_order(seq);
            for (size_t i = 0; i < seq.size(); ++i)
            {
                out[i] = seq[i];
            }
            return (unsigned int)seq.size();
        }
        case normalization_form_t::NFKD:
        {
            std::vector<codepoint_t> seq;
            compat_canonical_decompose(*this, cp, seq);
            canonical_order(seq);
            for (size_t i = 0; i < seq.size(); ++i)
            {
                out[i] = seq[i];
            }
            return (unsigned int)seq.size();
        }
        case normalization_form_t::NFKC:
        {
            std::vector<codepoint_t> seq;
            compat_canonical_decompose(*this, cp, seq);
            canonical_order(seq);
            greedy_recompose(*this, seq);
            canonical_order(seq);
            for (size_t i = 0; i < seq.size(); ++i)
            {
                out[i] = seq[i];
            }
            return (unsigned int)seq.size();
        }
        }
        return 0;
    }

    uint32_t UCDFunctions::property(codepoint_t cp, unicode_property_t prop)
    {
        return ucd_property(cp, prop);
    }

    const char* UCDFunctions::property_value_name(unicode_property_t prop, uint32_t value)
    {
        return ucd_property_value_name(prop, value);
    }

    std::span<const enum script> UCDFunctions::script_extensions(codepoint_t cp)
    {
        uint32_t set = ucd_scx(cp);
        if (set == ucd_scx_unlisted)
        {
            // Single-script codepoint: its Script_Extensions value is its Script.
            return std::span<const enum script>(&ucd_sc_map[ucd_sc(cp)], 1);
        }
        return std::span<const enum script>(&ucd_scx_flat[ucd_scx_start[set]], ucd_scx_count[set]);
    }

    std::optional<numeric_value_t> UCDFunctions::numeric_value(codepoint_t cp)
    {
        const uint32_t* end = ucd_nv_keys + ARRAY_LENGTH(ucd_nv_keys);
        const uint32_t* it = std::lower_bound(ucd_nv_keys, end, cp);
        if (it != end && *it == cp)
        {
            size_t i = it - ucd_nv_keys;
            return numeric_value_t{ ucd_nv_num[i], ucd_nv_den[i] };
        }
        return std::nullopt;
    }

    std::optional<uint8_t> UCDFunctions::digit_value(codepoint_t cp)
    {
        // A codepoint's decimal digit value is defined exactly when its
        // General_Category is Nd (DECIMAL_NUMBER), and equals its Numeric_Value
        // numerator (an integer 0-9). Roman numerals (Nl), vulgar fractions (No)
        // and other numerics carry a Numeric_Value but are NOT decimal digits.
        if (general_category(cp) != general_category_t::DECIMAL_NUMBER)
        {
            return std::nullopt;
        }
        auto nv = numeric_value(cp);
        if (!nv || nv->denominator != 1)
        {
            return std::nullopt;
        }
        if (nv->numerator < 0 || nv->numerator > 9)
        {
            return std::nullopt;
        }
        return static_cast<uint8_t>(nv->numerator);
    }

    static unsigned int copy_case_fold(uint32_t seq, uint16_t unlisted, const uint16_t* starts, const uint16_t* counts, const uint32_t* flat, codepoint_t cp, codepoint_t* out)
    {
        if (seq == unlisted)
        {
            out[0] = cp;
            return 1;
        }
        uint32_t start = starts[seq];
        uint32_t count = counts[seq];
        for (uint32_t i = 0; i < count; i++)
        {
            out[i] = flat[start + i];
        }
        return count;
    }

    unsigned int UCDFunctions::nfkc_case_fold(codepoint_t cp, codepoint_t* out)
    {
        return copy_case_fold(ucd_nfkc_cf(cp), ucd_nfkc_cf_unlisted, ucd_nfkc_cf_start, ucd_nfkc_cf_count, ucd_nfkc_cf_flat, cp, out);
    }

    unsigned int UCDFunctions::nfkc_simple_case_fold(codepoint_t cp, codepoint_t* out)
    {
        return copy_case_fold(ucd_nfkc_scf(cp), ucd_nfkc_scf_unlisted, ucd_nfkc_scf_start, ucd_nfkc_scf_count, ucd_nfkc_scf_flat, cp, out);
    }

    codepoint_t UCDFunctions::simple_case(codepoint_t cp, case_direction_t direction)
    {
        uint32_t mapped;
        switch (direction)
        {
        case case_direction_t::UPPER: mapped = ucd_simple_upper(cp); break;
        case case_direction_t::LOWER: mapped = ucd_simple_lower(cp); break;
        case case_direction_t::TITLE: mapped = ucd_simple_title(cp); break;
        default: return cp;
        }
        // 0x110000 is the generator's CASE_UNMAPPED sentinel (Unicode repertoire
        // size, MAX_CP + 1): no simple case mapping in this direction, so the
        // code point maps to itself.
        return mapped == 0x110000u ? cp : mapped;
    }

    unsigned int UCDFunctions::case_fold(codepoint_t cp, case_fold_mode_t mode, codepoint_t* out)
    {
        const bool turkic = (mode == case_fold_mode_t::TURKIC_SIMPLE) || (mode == case_fold_mode_t::TURKIC_FULL);
        const bool full = (mode == case_fold_mode_t::FULL) || (mode == case_fold_mode_t::TURKIC_FULL);

        // Turkic mappings (T) replace the normal mapping for uppercase I and
        // dotted I (tr/az); they are consulted first so they win over C/F/S.
        if (turkic)
        {
            uint32_t seq = ucd_cf_turkic(cp);
            if (seq != ucd_cf_unlisted)
            {
                return copy_case_fold(seq, ucd_cf_unlisted, ucd_cf_turkic_start, ucd_cf_turkic_count, ucd_cf_turkic_flat, cp, out);
            }
        }

        // Common mappings (C) apply in both simple and full folding.
        uint32_t seq = ucd_cf_common(cp);
        if (seq != ucd_cf_unlisted)
        {
            return copy_case_fold(seq, ucd_cf_unlisted, ucd_cf_common_start, ucd_cf_common_count, ucd_cf_common_flat, cp, out);
        }

        // Otherwise the simple (S) or full (F) specific mapping.
        if (full)
        {
            seq = ucd_cf_full(cp);
            if (seq != ucd_cf_unlisted)
            {
                return copy_case_fold(seq, ucd_cf_unlisted, ucd_cf_full_start, ucd_cf_full_count, ucd_cf_full_flat, cp, out);
            }
        }
        else
        {
            seq = ucd_cf_simple(cp);
            if (seq != ucd_cf_unlisted)
            {
                return copy_case_fold(seq, ucd_cf_unlisted, ucd_cf_simple_start, ucd_cf_simple_count, ucd_cf_simple_flat, cp, out);
            }
        }

        // No recorded folding: the code point folds to itself.
        out[0] = cp;
        return 1;
    }

    std::span<const special_casing_mapping_t> UCDFunctions::special_casing(codepoint_t cp)
    {
        uint32_t block = ucd_special_casing(cp);
        if (block == ucd_special_casing_unlisted)
        {
            // No SpecialCasing row for this code point: its full case is its
            // simple mapping or identity.
            return std::span<const special_casing_mapping_t>();
        }
        return std::span<const special_casing_mapping_t>(
            &ucd_spcl_cand[ucd_spcl_block_start[block]],
            ucd_spcl_block_count[block]);
    }

    std::optional<standardized_variant_t> UCDFunctions::standardized_variant(codepoint_t base, codepoint_t selector)
    {
        // StandardizedVariants.txt keys are (base << 32) | selector, sorted
        // ascending; a miss means the sequence is not a standardised
        // variation sequence.
        const uint64_t key = ((uint64_t) base << 32) | selector;
        const uint64_t* end = ucd_sv_keys + ARRAY_LENGTH(ucd_sv_keys);
        const uint64_t* it = std::lower_bound(ucd_sv_keys, end, key);
        if (it != end && *it == key)
        {
            return ucd_sv_rows[it - ucd_sv_keys];
        }
        return std::nullopt;
    }

    std::span<const collation_weight_t> UCDFunctions::collation_elements(codepoint_t cp) const
    {
        // Sparse sorted DUCET keys; a miss means the code point is not in the
        // DUCET, so the caller derives its weights (UTS #10 10.1.3).
        const uint32_t* end = ucd_coll_keys + ARRAY_LENGTH(ucd_coll_keys);
        const uint32_t* it = std::lower_bound(ucd_coll_keys, end, cp);
        if (it != end && *it == cp)
        {
            uint32_t ord = ucd_coll_ce_ord[it - ucd_coll_keys];
            return std::span<const collation_weight_t>(
                &ucd_coll_ce_flat[ucd_coll_ce_start[ord]], ucd_coll_ce_count[ord]);
        }
        return std::span<const collation_weight_t>();
    }

    // Compare a stored contraction sequence against a query prefix; entries are
    // sorted by sequence, so a prefix sorts before its extension (UTS #10 6.1).
    static int compare_contraction(const uint32_t* flat, unsigned int start, unsigned int len, const codepoint_t* seq, unsigned int seq_len)
    {
        unsigned int common = (len < seq_len) ? len : seq_len;
        for (unsigned int j = 0; j < common; ++j)
        {
            if (flat[start + j] != seq[j])
            {
                return flat[start + j] < seq[j] ? -1 : +1;
            }
        }
        if (len < seq_len) return -1;
        if (len > seq_len) return +1;
        return 0;
    }

    unsigned int UCDFunctions::collation_contraction(const codepoint_t* seq, unsigned int count, std::span<const collation_weight_t>* elements) const
    {
        // Longest contiguous match first; the root DUCET's contractions are
        // contiguous literal entries, so no discontiguous extension is needed.
        if (count < 2)
        {
            return 0;
        }
        unsigned int top = (count < ucd_ctt_max_len) ? count : ucd_ctt_max_len;
        for (unsigned int len = top; len >= 2; --len)
        {
            unsigned int min = 0, max = ARRAY_LENGTH(ucd_ctt_start);
            while (min < max)
            {
                unsigned int mid = min + (max - min) / 2;
                int c = compare_contraction(ucd_ctt_keys_flat, ucd_ctt_start[mid], ucd_ctt_len[mid], seq, len);
                if (c < 0)
                {
                    min = mid + 1;
                }
                else if (c > 0)
                {
                    max = mid;
                }
                else
                {
                    uint32_t ord = ucd_ctt_ord[mid];
                    *elements = std::span<const collation_weight_t>(
                        &ucd_coll_ce_flat[ucd_coll_ce_start[ord]], ucd_coll_ce_count[ord]);
                    return len;
                }
            }
        }
        return 0;
    }

    void UCDFunctions::implicit_weight(codepoint_t cp, uint16_t* lead, uint16_t* base) const
    {
        *lead = 0;
        *base = 0;
        for (unsigned int i = 0; i < ARRAY_LENGTH(ucd_iw_start); ++i)
        {
            if (cp < ucd_iw_start[i] || cp > ucd_iw_end[i])
            {
                continue;
            }
            // Two @implicitweights lines can share a lead unit; the base is the
            // smallest range start carrying that lead (UTS #10 10.1.3).
            uint32_t smallest = ucd_iw_start[i];
            for (unsigned int j = 0; j < ARRAY_LENGTH(ucd_iw_start); ++j)
            {
                if (ucd_iw_lead[j] == ucd_iw_lead[i] && ucd_iw_start[j] < smallest)
                {
                    smallest = ucd_iw_start[j];
                }
            }
            *lead = ucd_iw_lead[i];
            *base = (uint16_t) smallest;
            return;
        }
    }

    std::string_view UcdVersion()
    {
        return ucd_version;
    }


}}//qor::unicode
