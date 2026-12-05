// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/ranges/selection.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_RANGES_SELECTION
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_RANGES_SELECTION

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class Range;

    class qor_pp_module_interface(QOR_HTML) Selection
    {
    public:
        Selection();

        std::size_t rangeCount() const;
        Range* getRangeAt(std::size_t index) const;
        void addRange(Range* range);
        void removeRange(Range* range);
        void removeAllRanges();

        bool isCollapsed() const;
        std::u32string toString() const;

        Node* anchorNode() const;
        std::size_t anchorOffset() const;
        Node* focusNode() const;
        std::size_t focusOffset() const;

    private:
        Range* d_range;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_RANGES_SELECTION
