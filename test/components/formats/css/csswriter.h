// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/components/formats/css/csswriter.md

#ifndef QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSWRITER
#define QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSWRITER

#include <string>

#include "src/configuration/configuration.h"

#include "src/components/data/formats/css/cssparse.h"
#include "src/components/data/formats/css/model/stylesheet.h"

namespace
{
    //D145: the D129 generator drive lives in the library entry.
    class CSSWriter
    {
    public:

        std::u32string operator()(qor::data::model::css::Stylesheet* model)
        {
            return qor::data::css::serializeStylesheet(*model);
        }
    };
}

#endif//QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSWRITER
