// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/value.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUE
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUE

#include <string>
#include "valuemodel.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/qor/essentials/datastructures/polymorphic.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class Value
    {
    public:

        Value(){ }
        virtual ~Value() = default;

        polymorphic<ValueModel>& GetValue()
        {
            return m_valueModel;
        }

        void SetValue(const polymorphic<ValueModel>& value)
        {
            m_valueModel = value;
        }

        ValueType GetType() { return m_valueModel->GetType(); };

        //Resolved tag, empty = no tag (D8)
        const std::string& GetTag() const { return m_tag; }
        void SetTag(const std::string& tag) { m_tag = tag; }

        //Anchor name carried by the node, empty = unanchored
        const std::string& GetAnchor() const { return m_anchor; }
        void SetAnchor(const std::string& anchor) { m_anchor = anchor; }

    private:

        polymorphic<ValueModel> m_valueModel;
        std::string m_tag;
        std::string m_anchor;
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUE