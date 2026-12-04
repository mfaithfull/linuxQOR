// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/mediaElements.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_MEDIAELEMENTS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_MEDIAELEMENTS

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/components/data/formats/html/elements/htmlelement.h"
#include "src/components/data/formats/html/elements/media.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLAudioElement : public HTMLMediaElement
    {
    public:
        HTMLAudioElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLMediaElement(owner, std::move(element), parent) { }
    };

    class qor_pp_module_interface(QOR_HTML) HTMLVideoElement : public HTMLMediaElement
    {
    public:
        HTMLVideoElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLMediaElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_INT(width, "width", 0)
        QOR_HTML_REFLECT_INT(height, "height", 0)
        QOR_HTML_REFLECT_STRING(poster, "poster")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLSourceElement : public HTMLElement
    {
    public:
        HTMLSourceElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_STRING(type, "type")
        QOR_HTML_REFLECT_STRING(media, "media")
        QOR_HTML_REFLECT_STRING(sizes, "sizes")
        QOR_HTML_REFLECT_STRING(srcset, "srcset")
    };

    class qor_pp_module_interface(QOR_HTML) HTMLTrackElement : public HTMLElement
    {
    public:
        HTMLTrackElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent)
            : HTMLElement(owner, std::move(element), parent) { }
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_ENUM(kind, "kind", "subtitles", "subtitles", "captions", "descriptions", "chapters", "metadata")
        QOR_HTML_REFLECT_STRING(srclang, "srclang")
        QOR_HTML_REFLECT_STRING(label, "label")
        QOR_HTML_REFLECT_BOOL(default_, "default")
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_MEDIAELEMENTS
