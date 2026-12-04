// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/domparser.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOMPARSER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOMPARSER

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/model/document.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) DOMParser
    {
    public:
        std::unique_ptr<Document> parseFromString(const std::u32string& source, const std::u32string& mimeType);
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_DOMPARSER
