// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/ucdfunctions.md

#ifndef QOR_PP_H_TEXT_UNICODE_UCDFUNCTIONS
#define QOR_PP_H_TEXT_UNICODE_UCDFUNCTIONS

#include "func.h"

namespace qor{ namespace unicode{

    class qor_pp_module_interface(QOR_UNICODE) UCDFunctions : public IUnicodeFunctions
    {
    private:

        static const unsigned int SBASE = 0xAC00u;
        static const unsigned int LBASE = 0x1100u;
        static const unsigned int VBASE = 0x1161u;
        static const unsigned int TBASE = 0x11A7u;
        static const unsigned int SCOUNT = 11172u;
        static const unsigned int LCOUNT = 19u;
        static const unsigned int VCOUNT = 21u;
        static const unsigned int TCOUNT = 28u;
        static const unsigned int NCOUNT = (VCOUNT * TCOUNT);

    public:

        ~UCDFunctions() override = default;
        virtual combining_class_t combining_class(codepoint_t cp) override;
        virtual unsigned int eastasian_width(codepoint_t cp) override;
        virtual general_category_t general_category(codepoint_t cp) override;
        virtual codepoint_t mirroring(codepoint_t cp) override;
        virtual enum script script(codepoint_t cp) override;
        virtual bool compose(codepoint_t a, codepoint_t b, codepoint_t* ab) override;
        virtual bool decompose(codepoint_t ab, codepoint_t* a, codepoint_t* b) override;
        virtual unsigned int decompose_compatibility(codepoint_t u, codepoint_t* decomposed) override;
        virtual unsigned int normalize(codepoint_t cp, normalization_form_t form, codepoint_t* out) override;
        virtual uint32_t property(codepoint_t cp, unicode_property_t prop) override;
        virtual const char* property_value_name(unicode_property_t prop, uint32_t value) override;
        virtual std::span<const enum script> script_extensions(codepoint_t cp) override;
        virtual std::optional<numeric_value_t> numeric_value(codepoint_t cp) override;
        virtual std::optional<uint8_t> digit_value(codepoint_t cp) override;
        virtual unsigned int nfkc_case_fold(codepoint_t cp, codepoint_t* out) override;
        virtual unsigned int nfkc_simple_case_fold(codepoint_t cp, codepoint_t* out) override;
        virtual codepoint_t simple_case(codepoint_t cp, case_direction_t direction) override;
        virtual unsigned int case_fold(codepoint_t cp, case_fold_mode_t mode, codepoint_t* out) override;
        virtual std::span<const special_casing_mapping_t> special_casing(codepoint_t cp) override;
        virtual std::optional<standardized_variant_t> standardized_variant(codepoint_t base, codepoint_t selector) override;

        // Non-virtual table accessors for the collation driver (collation.h):
        // the DUCET collation elements, not part of IUnicodeFunctions.
        std::span<const collation_weight_t> collation_elements(codepoint_t cp) const;
        unsigned int collation_contraction(const codepoint_t* seq, unsigned int count, std::span<const collation_weight_t>* elements) const;
        // The @implicitweights lead unit and its row base for a code point
        // (UTS #10 10.1.3), or 0/0 outside every implicit-weight range.
        void implicit_weight(codepoint_t cp, uint16_t* lead, uint16_t* base) const;

        inline bool compose_hangul(codepoint_t a, codepoint_t b, codepoint_t* ab)
        {
            if (a >= SBASE && a < (SBASE + SCOUNT) && b > TBASE && b < (TBASE + TCOUNT) && !((a - SBASE) % TCOUNT))
            {
                /* LV,T */
                *ab = a + (b - TBASE);
                return true;
            }
            else if (a >= LBASE && a < (LBASE + LCOUNT) && b >= VBASE && b < (VBASE + VCOUNT))
            {
                /* L,V */
                int li = a - LBASE;
                int vi = b - VBASE;
                *ab = SBASE + li * NCOUNT + vi * TCOUNT;
                return true;
            }
            else
            return false;
        }

        inline bool decompose_hangul(codepoint_t ab, codepoint_t* a, codepoint_t* b)
        {
            unsigned si = ab - SBASE;

            if (si >= SCOUNT)
            {
                return false;
            }

            if (si % TCOUNT)
            {
                // LV,T
                *a = SBASE + (si / TCOUNT) * TCOUNT;
                *b = TBASE + (si % TCOUNT);
                return true;
            }
            else
            {
                // L,V
                *a = LBASE + (si / NCOUNT);
                *b = VBASE + (si % NCOUNT) / TCOUNT;
                return true;
            }
        }

    };

    // UCD version the tables were generated from (module-level fact, not
    // per-codepoint). Full contract recorded in ucdfunctions.md.
    qor_pp_module_interface(QOR_UNICODE) std::string_view UcdVersion();

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_UCDFUNCTIONS
