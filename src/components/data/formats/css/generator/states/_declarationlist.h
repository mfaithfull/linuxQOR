// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_declarationlist.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_DECLARATIONLIST
#define QOR_PP_H_DATA_CSS_GENERATOR_DECLARATIONLIST

#include <cstddef>
#include <vector>

#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    //declaration-list = declaration (";" declaration)*
    //
    //Writes each declaration through _declaration in model order, separated
    //by "; ". This is the initial state for a serializeDeclarationList run.
    class qor_pp_module_interface(QOR_CSS) _declarationlist final : public qor::components::generator::GeneratorState
    {
    public:

        _declarationlist(qor::components::generator::Generator* generator, const std::vector<qor::data::model::css::Declaration>* declarations);
        virtual ~_declarationlist() noexcept;

    private:

        const std::vector<qor::data::model::css::Declaration>* m_declarations;
        size_t m_count;
        size_t m_index;
        size_t m_phase;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_DECLARATIONLIST
