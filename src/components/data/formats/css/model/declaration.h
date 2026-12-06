// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/declaration.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_DECLARATION
#define QOR_PP_H_DATA_CSS_MODEL_DECLARATION

#include <string>
#include <utility>

namespace qor { namespace data{ namespace model{ namespace css {

    //declaration = property name + value + important flag
    class Declaration
    {
    public:

        Declaration() = default;

        Declaration(std::u32string name, std::u32string value, bool important, std::u32string comment = std::u32string())
            : m_name(std::move(name)), m_value(std::move(value)), m_important(important), m_comment(std::move(comment))
        {
        }

        bool operator==(const Declaration&) const = default;

        std::u32string m_name;
        std::u32string m_value;
        bool m_important = false;
        std::u32string m_comment;
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_DECLARATION
