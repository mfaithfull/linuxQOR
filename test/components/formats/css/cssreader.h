// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/components/formats/css/cssreader.md

#ifndef QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSREADER
#define QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSREADER

#include <string>

#include "src/qor/memory/reference/reference.h"
#include "src/qor/memory/reference/newref.h"
#include "src/components/data/formats/css/cssparse.h"

namespace
{
    //D145: the whole-stylesheet pipeline wiring lives in the library entry;
    //the helper keeps the ref-of-Stylesheet shape the fixtures use.
    class CSSReader
    {
    public:

        qor::ref_of<qor::data::model::css::Stylesheet>::type operator()(const std::u32string& css)
        {
            qor::ref_of<qor::data::model::css::Stylesheet>::type ref = qor::new_ref<qor::data::model::css::Stylesheet>();
            *ref = qor::data::css::parseStylesheet(css);
            return ref;
        }
    };
}

#endif//QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSREADER
