// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/ranges/selection.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/model/text.h"
#include "src/components/data/formats/html/ranges/range.h"
#include "src/components/data/formats/html/ranges/selection.h"

namespace qor { namespace data { namespace html {

    namespace {

        void collectRangeText(Node* node, const Range& range, std::u32string& out)
        {
            for(Node* child : node->childNodesSnapshot())
            {
                if(child->nodeType() == NodeType::Text)
                {
                    if(range.intersectsNode(child))
                    {
                        const std::u32string data = static_cast<Text*>(child)->data();
                        if(child == range.startContainer())
                        {
                            if(child == range.endContainer())
                            {
                                out += data.substr(range.startOffset(), range.endOffset() - range.startOffset());
                            }
                            else
                            {
                                out += data.substr(range.startOffset());
                            }
                        }
                        else if(child == range.endContainer())
                        {
                            out += data.substr(0, range.endOffset());
                        }
                        else
                        {
                            out += data;
                        }
                    }
                }
                else
                {
                    collectRangeText(child, range, out);
                }
            }
        }

    }

    Selection::Selection()
        : d_range(nullptr)
    {
    }

    std::size_t Selection::rangeCount() const
    {
        return d_range == nullptr ? 0 : 1;
    }

    Range* Selection::getRangeAt(std::size_t index) const
    {
        if(d_range == nullptr || index != 0) throw Serious("html DOM: Selection::getRangeAt index is out of range");
        return d_range;
    }

    void Selection::addRange(Range* range)
    {
        if(range == nullptr) throw Serious("html DOM: Selection::addRange requires a range");
        d_range = range;
    }

    void Selection::removeRange(Range* range)
    {
        if(d_range != nullptr && d_range == range) d_range = nullptr;
    }

    void Selection::removeAllRanges()
    {
        d_range = nullptr;
    }

    bool Selection::isCollapsed() const
    {
        return d_range == nullptr || d_range->collapsed();
    }

    std::u32string Selection::toString() const
    {
        if(d_range == nullptr || d_range->collapsed()) return std::u32string{};
        Node* start = d_range->startContainer();
        Document* doc = start->ownerDocument();
        if(doc == nullptr) return std::u32string{};
        std::u32string result;
        collectRangeText(doc, *d_range, result);
        return result;
    }

    Node* Selection::anchorNode() const
    {
        return d_range == nullptr ? nullptr : d_range->startContainer();
    }

    std::size_t Selection::anchorOffset() const
    {
        return d_range == nullptr ? 0 : d_range->startOffset();
    }

    Node* Selection::focusNode() const
    {
        return d_range == nullptr ? nullptr : d_range->endContainer();
    }

    std::size_t Selection::focusOffset() const
    {
        return d_range == nullptr ? 0 : d_range->endOffset();
    }

}}} //qor::data::html
