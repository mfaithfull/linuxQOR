// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/domparser.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/qor/flyers/error/error.h"
#include "src/qor/essentials/text/codepage/codepages/utf8.h"

#include "src/components/data/formats/html/model/domparser.h"

namespace qor { namespace data { namespace html {

    std::unique_ptr<Document> DOMParser::parseFromString(const std::u32string& source, const std::u32string& mimeType)
    {
        if(mimeType != U"text/html")
        {
            throw Serious("html DOM: DOMParser::parseFromString only supports text/html, got " + qor::ToUtf8(mimeType));
        }
        return Document::parse(source);
    }

}}} //qor::data::html
