// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/domparser.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/model/domparser.h"

namespace qor { namespace data { namespace html {

    std::unique_ptr<Document> DOMParser::parseFromString(const std::u32string& source, const std::u32string& mimeType)
    {
        if(mimeType != U"text/html")
        {
            std::string utf8MimeType(mimeType.begin(), mimeType.end());
            throw Serious("html DOM: DOMParser::parseFromString only supports text/html, got " + utf8MimeType);
        }
        return Document::parse(source);
    }

}}} //qor::data::html
