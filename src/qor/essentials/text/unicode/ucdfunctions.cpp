// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/ucdfunctions.md

#include "src/configuration/configuration.h"
#include <algorithm>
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


}}//qor::unicode
