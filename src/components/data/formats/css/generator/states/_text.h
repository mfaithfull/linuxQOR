// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_text.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_TEXT
#define QOR_PP_H_DATA_CSS_GENERATOR_TEXT

#include <cstddef>
#include <string>
#include <vector>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    enum class TextMode
    {
        ident,
        run,
        value,
        comment
    };

    //text = context-aware escaped ASCII form of decoded model text
    //
    //Pre-builds the escaped ASCII buffer in the constructor, then writes one
    //ASCIIChar per position. The mode selects the minimum escaping that lets the
    //tokenizer re-concatenate the same model text (D127).
    class qor_pp_module_interface(QOR_CSS) _text final : public qor::components::generator::GeneratorState
    {
    public:

        _text(qor::components::generator::Generator* generator, const std::u32string& text, TextMode mode);
        virtual ~_text() noexcept;

    private:

        std::vector<byte> m_text;
        size_t m_length;
        size_t m_position;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_TEXT
