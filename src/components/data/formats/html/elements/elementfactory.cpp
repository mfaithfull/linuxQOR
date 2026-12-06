// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/elementfactory.md

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <unordered_map>

#include "src/components/data/formats/html/elements/anchor.h"
#include "src/components/data/formats/html/elements/controls.h"
#include "src/components/data/formats/html/elements/embeds.h"
#include "src/components/data/formats/html/elements/elementfactory.h"
#include "src/components/data/formats/html/elements/form.h"
#include "src/components/data/formats/html/elements/head.h"
#include "src/components/data/formats/html/elements/htmlelement.h"
#include "src/components/data/formats/html/elements/img.h"
#include "src/components/data/formats/html/elements/inline.h"
#include "src/components/data/formats/html/elements/input.h"
#include "src/components/data/formats/html/elements/lists.h"
#include "src/components/data/formats/html/elements/mediaElements.h"
#include "src/components/data/formats/html/elements/option.h"
#include "src/components/data/formats/html/elements/script.h"
#include "src/components/data/formats/html/elements/select.h"
#include "src/components/data/formats/html/elements/structural.h"
#include "src/components/data/formats/html/elements/table.h"
#include "src/components/data/formats/html/elements/tableParts.h"
#include "src/components/data/formats/html/elements/textarea.h"
#include "src/components/data/formats/html/model/ascii.h"

namespace qor { namespace data { namespace html {

    namespace {

        std::string lowerAsciiGi(const std::u32string& gi)
        {
            std::string result;
            result.reserve(gi.size());
            for(char32_t c : gi)
            {
                c = detail::asciiLower(c);
                result.push_back(c <= static_cast<char32_t>(127) ? static_cast<char>(c) : '?');
            }
            return result;
        }

    } //anonymous

    template<typename T>
    std::unique_ptr<Element> ElementFactory::makeWrapper(
        Document* owner,
        const std::shared_ptr<sgml::Element>& element,
        Node* parent)
    {
        return std::unique_ptr<Element>(new T(owner, element, parent));
    }

    const std::unordered_map<std::string, ElementFactory::Creator>& ElementFactory::table()
    {
        static const std::unordered_map<std::string, Creator> entries = {
            {"a", &ElementFactory::makeWrapper<HTMLAnchorElement>},
            {"abbr", &ElementFactory::makeWrapper<HTMLElement>},
            {"address", &ElementFactory::makeWrapper<HTMLElement>},
            {"area", &ElementFactory::makeWrapper<HTMLAreaElement>},
            {"article", &ElementFactory::makeWrapper<HTMLElement>},
            {"aside", &ElementFactory::makeWrapper<HTMLElement>},
            {"audio", &ElementFactory::makeWrapper<HTMLAudioElement>},
            {"b", &ElementFactory::makeWrapper<HTMLElement>},
            {"base", &ElementFactory::makeWrapper<HTMLBaseElement>},
            {"bdi", &ElementFactory::makeWrapper<HTMLElement>},
            {"bdo", &ElementFactory::makeWrapper<HTMLElement>},
            {"blockquote", &ElementFactory::makeWrapper<HTMLQuoteElement>},
            {"body", &ElementFactory::makeWrapper<HTMLBodyElement>},
            {"br", &ElementFactory::makeWrapper<HTMLBRElement>},
            {"button", &ElementFactory::makeWrapper<HTMLButtonElement>},
            {"caption", &ElementFactory::makeWrapper<HTMLTableCaptionElement>},
            {"cite", &ElementFactory::makeWrapper<HTMLElement>},
            {"code", &ElementFactory::makeWrapper<HTMLElement>},
            {"col", &ElementFactory::makeWrapper<HTMLTableColElement>},
            {"colgroup", &ElementFactory::makeWrapper<HTMLTableColElement>},
            {"data", &ElementFactory::makeWrapper<HTMLDataElement>},
            {"datalist", &ElementFactory::makeWrapper<HTMLDataListElement>},
            {"dd", &ElementFactory::makeWrapper<HTMLElement>},
            {"del", &ElementFactory::makeWrapper<HTMLModElement>},
            {"details", &ElementFactory::makeWrapper<HTMLDetailsElement>},
            {"dfn", &ElementFactory::makeWrapper<HTMLElement>},
            {"dialog", &ElementFactory::makeWrapper<HTMLDialogElement>},
            {"dir", &ElementFactory::makeWrapper<HTMLDirectoryElement>},
            {"div", &ElementFactory::makeWrapper<HTMLDivElement>},
            {"dl", &ElementFactory::makeWrapper<HTMLDListElement>},
            {"dt", &ElementFactory::makeWrapper<HTMLElement>},
            {"em", &ElementFactory::makeWrapper<HTMLElement>},
            {"embed", &ElementFactory::makeWrapper<HTMLEmbedElement>},
            {"fieldset", &ElementFactory::makeWrapper<HTMLFieldSetElement>},
            {"figcaption", &ElementFactory::makeWrapper<HTMLElement>},
            {"figure", &ElementFactory::makeWrapper<HTMLElement>},
            {"footer", &ElementFactory::makeWrapper<HTMLElement>},
            {"form", &ElementFactory::makeWrapper<HTMLFormElement>},
            {"h1", &ElementFactory::makeWrapper<HTMLHeadingElement>},
            {"h2", &ElementFactory::makeWrapper<HTMLHeadingElement>},
            {"h3", &ElementFactory::makeWrapper<HTMLHeadingElement>},
            {"h4", &ElementFactory::makeWrapper<HTMLHeadingElement>},
            {"h5", &ElementFactory::makeWrapper<HTMLHeadingElement>},
            {"h6", &ElementFactory::makeWrapper<HTMLHeadingElement>},
            {"head", &ElementFactory::makeWrapper<HTMLHeadElement>},
            {"header", &ElementFactory::makeWrapper<HTMLElement>},
            {"hgroup", &ElementFactory::makeWrapper<HTMLElement>},
            {"hr", &ElementFactory::makeWrapper<HTMLHRElement>},
            {"html", &ElementFactory::makeWrapper<HTMLHtmlElement>},
            {"i", &ElementFactory::makeWrapper<HTMLElement>},
            {"iframe", &ElementFactory::makeWrapper<HTMLIFrameElement>},
            {"img", &ElementFactory::makeWrapper<HTMLImageElement>},
            {"input", &ElementFactory::makeWrapper<HTMLInputElement>},
            {"ins", &ElementFactory::makeWrapper<HTMLModElement>},
            {"kbd", &ElementFactory::makeWrapper<HTMLElement>},
            {"label", &ElementFactory::makeWrapper<HTMLLabelElement>},
            {"legend", &ElementFactory::makeWrapper<HTMLLegendElement>},
            {"li", &ElementFactory::makeWrapper<HTMLLIElement>},
            {"link", &ElementFactory::makeWrapper<HTMLLinkElement>},
            {"main", &ElementFactory::makeWrapper<HTMLElement>},
            {"map", &ElementFactory::makeWrapper<HTMLMapElement>},
            {"mark", &ElementFactory::makeWrapper<HTMLElement>},
            {"marquee", &ElementFactory::makeWrapper<HTMLMarqueeElement>},
            {"menu", &ElementFactory::makeWrapper<HTMLMenuElement>},
            {"meta", &ElementFactory::makeWrapper<HTMLMetaElement>},
            {"meter", &ElementFactory::makeWrapper<HTMLMeterElement>},
            {"nav", &ElementFactory::makeWrapper<HTMLElement>},
            {"noscript", &ElementFactory::makeWrapper<HTMLElement>},
            {"object", &ElementFactory::makeWrapper<HTMLObjectElement>},
            {"ol", &ElementFactory::makeWrapper<HTMLOListElement>},
            {"optgroup", &ElementFactory::makeWrapper<HTMLOptGroupElement>},
            {"option", &ElementFactory::makeWrapper<HTMLOptionElement>},
            {"output", &ElementFactory::makeWrapper<HTMLOutputElement>},
            {"p", &ElementFactory::makeWrapper<HTMLParagraphElement>},
            {"picture", &ElementFactory::makeWrapper<HTMLElement>},
            {"pre", &ElementFactory::makeWrapper<HTMLPreElement>},
            {"progress", &ElementFactory::makeWrapper<HTMLProgressElement>},
            {"q", &ElementFactory::makeWrapper<HTMLQuoteElement>},
            {"rb", &ElementFactory::makeWrapper<HTMLElement>},
            {"rp", &ElementFactory::makeWrapper<HTMLElement>},
            {"rt", &ElementFactory::makeWrapper<HTMLElement>},
            {"rtc", &ElementFactory::makeWrapper<HTMLElement>},
            {"ruby", &ElementFactory::makeWrapper<HTMLElement>},
            {"s", &ElementFactory::makeWrapper<HTMLElement>},
            {"samp", &ElementFactory::makeWrapper<HTMLElement>},
            {"script", &ElementFactory::makeWrapper<HTMLScriptElement>},
            {"section", &ElementFactory::makeWrapper<HTMLElement>},
            {"select", &ElementFactory::makeWrapper<HTMLSelectElement>},
            {"slot", &ElementFactory::makeWrapper<HTMLSlotElement>},
            {"small", &ElementFactory::makeWrapper<HTMLElement>},
            {"source", &ElementFactory::makeWrapper<HTMLSourceElement>},
            {"span", &ElementFactory::makeWrapper<HTMLSpanElement>},
            {"strong", &ElementFactory::makeWrapper<HTMLElement>},
            {"style", &ElementFactory::makeWrapper<HTMLStyleElement>},
            {"sub", &ElementFactory::makeWrapper<HTMLElement>},
            {"summary", &ElementFactory::makeWrapper<HTMLElement>},
            {"sup", &ElementFactory::makeWrapper<HTMLElement>},
            {"table", &ElementFactory::makeWrapper<HTMLTableElement>},
            {"tbody", &ElementFactory::makeWrapper<HTMLTableSectionElement>},
            {"td", &ElementFactory::makeWrapper<HTMLTableCellElement>},
            {"template", &ElementFactory::makeWrapper<HTMLTemplateElement>},
            {"textarea", &ElementFactory::makeWrapper<HTMLTextAreaElement>},
            {"tfoot", &ElementFactory::makeWrapper<HTMLTableSectionElement>},
            {"th", &ElementFactory::makeWrapper<HTMLTableCellElement>},
            {"thead", &ElementFactory::makeWrapper<HTMLTableSectionElement>},
            {"time", &ElementFactory::makeWrapper<HTMLTimeElement>},
            {"title", &ElementFactory::makeWrapper<HTMLTitleElement>},
            {"tr", &ElementFactory::makeWrapper<HTMLTableRowElement>},
            {"track", &ElementFactory::makeWrapper<HTMLTrackElement>},
            {"u", &ElementFactory::makeWrapper<HTMLElement>},
            {"ul", &ElementFactory::makeWrapper<HTMLUListElement>},
            {"var", &ElementFactory::makeWrapper<HTMLElement>},
            {"video", &ElementFactory::makeWrapper<HTMLVideoElement>},
            {"wbr", &ElementFactory::makeWrapper<HTMLElement>}
        };
        return entries;
    }

    std::unique_ptr<Element> ElementFactory::create(
        const std::shared_ptr<sgml::Element>& element,
        Document* owner,
        Node* parent)
    {
        const std::string gi = lowerAsciiGi(element->GI);
        const auto& entries = table();
        auto it = entries.find(gi);
        if(it != entries.end()) return it->second(owner, element, parent);
        return makeWrapper<HTMLUnknownElement>(owner, element, parent);
    }

}}} //qor::data::html
