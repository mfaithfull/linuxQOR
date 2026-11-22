// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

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

        //%YAML directive version stamped by the parser on the document root
        //node only (other nodes carry no version). False when the document
        //had no %YAML directive; the version is whatever was declared (1.x,
        //minor != 2 was accepted with a warning).
        bool HasYamlVersion() const { return m_yamlVersionSeen; }
        size_t GetYamlMajor() const { return m_yamlMajor; }
        size_t GetYamlMinor() const { return m_yamlMinor; }
        void SetYamlVersion(size_t major, size_t minor)
        {
            m_yamlMajor = major;
            m_yamlMinor = minor;
            m_yamlVersionSeen = true;
        }

    private:

        polymorphic<ValueModel> m_valueModel;
        std::string m_tag;
        std::string m_anchor;
        size_t m_yamlMajor{0};
        size_t m_yamlMinor{0};
        bool m_yamlVersionSeen{false};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUE