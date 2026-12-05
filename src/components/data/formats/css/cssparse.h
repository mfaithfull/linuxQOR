// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/cssparse.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_CSS_CSSPARSE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_CSS_CSSPARSE

#include <string>
#include <vector>

#include "src/configuration/configuration.h"

#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/data/formats/css/model/selector.h"

namespace qor { namespace data { namespace css {

    //D137 exported declaration-list entries. parseDeclarationList runs a bare
    //declaration list ("color: red; margin: 0") through the tokenizer chain
    //and the _2/declarationlist grammar; malformed declarations drop per the
    //D125 recovery and empty input yields an empty vector.
    qor_pp_module_interface(QOR_CSS) std::vector<model::css::Declaration> parseDeclarationList(const std::u32string& css);

    //serializeDeclarationList writes the vector through the _declaration
    //generator state with "; " separators.
    qor_pp_module_interface(QOR_CSS) std::u32string serializeDeclarationList(const std::vector<model::css::Declaration>& declarations);

    //D136 exported selector entry: tokenizes through the same D128 chain and
    //runs the hand-written SelectorParser over the token vector. Syntax
    //errors throw qor::Serious (caller error, not D125 recovery).
    qor_pp_module_interface(QOR_CSS) model::css::SelectorList parseSelector(const std::u32string& selector);

}}}

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_CSS_CSSPARSE
