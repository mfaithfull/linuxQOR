// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/document.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_DOCUMENT
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_DOCUMENT

#include <cstddef>
#include "container.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    //One document in a stream: its root node plus the document-level
    //metadata that used to sit on the root Value. The %YAML version, the
    //presence of the '---' start marker and the '...' end marker are
    //properties of the document, not of its root node, so a document whose
    //root is an alias or scalar still carries them. Document is a Container
    //so the parser's open-container stack can hold it: the completed root
    //node is appended through Append and lands in m_root.
    class Document : public Container
    {
    public:

        Document() = default;
        virtual ~Document() = default;

        virtual void Append(const ref_of<Value>::type& child) override
        {
            m_root = child;
        }

        ref_of<Value>::type GetRoot() const { return m_root; }
        void SetRoot(const ref_of<Value>::type& root) { m_root = root; }

        //%YAML directive version declared for this document (empty when the
        //document had no %YAML directive; the version is whatever was
        //declared, a tolerated 1.x minor accepted with a warning).
        bool HasYamlVersion() const { return m_versionSeen; }
        size_t GetYamlMajor() const { return m_yamlMajor; }
        size_t GetYamlMinor() const { return m_yamlMinor; }
        void SetYamlVersion(size_t major, size_t minor)
        {
            m_yamlMajor = major;
            m_yamlMinor = minor;
            m_versionSeen = true;
        }

        //'---' start marker present / '...' end marker present.
        bool m_explicitStart{false};
        bool m_explicitEnd{false};

        //Structural equality of two documents: the recorded %YAML version
        //(presence and value), the explicit start/end markers, and the root
        //node (a null root is equal only to a null root).
        bool Equals(const Document& other) const
        {
            if(m_explicitStart != other.m_explicitStart || m_explicitEnd != other.m_explicitEnd)
            {
                return false;
            }
            if(HasYamlVersion() != other.HasYamlVersion())
            {
                return false;
            }
            if(HasYamlVersion() && (GetYamlMajor() != other.GetYamlMajor() || GetYamlMinor() != other.GetYamlMinor()))
            {
                return false;
            }
            return ValuesEqual(m_root, other.m_root);
        }

    private:

        ref_of<Value>::type m_root;
        size_t m_yamlMajor{0};
        size_t m_yamlMinor{0};
        bool m_versionSeen{false};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_DOCUMENT
