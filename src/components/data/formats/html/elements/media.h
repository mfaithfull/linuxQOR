// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/media.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_MEDIA
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_MEDIA

#include "src/configuration/configuration.h"

#include <memory>
#include <string>

#include "src/components/data/formats/html/elements/htmlelement.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) HTMLMediaElement : public HTMLElement
    {
    public:
        QOR_HTML_REFLECT_STRING(src, "src")
        QOR_HTML_REFLECT_ENUM(preload, "preload", "metadata", "none", "metadata", "auto")
        QOR_HTML_REFLECT_DOUBLE(currentTime, "currentTime", 0.0)
        QOR_HTML_REFLECT_DOUBLE(volume, "volume", 1.0)
        QOR_HTML_REFLECT_BOOL(muted, "muted")

        bool paused() const;
        void play();
        void pause();
        qor_pp_signal_func load();

    protected:
        HTMLMediaElement(Document* owner, std::shared_ptr<sgml::Element> element, Node* parent);
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_MEDIA
