// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/stream.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_STREAM
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_STREAM

#include <vector>
#include "document.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    //The whole input: the ordered documents of a stream. This is the top of
    //the model::yaml AST that previously had no representation (multi-doc
    //data lived only as separate DocumentNode payloads). The parser appends
    //each completed Document here as it emits the matching node.
    class Stream
    {
    public:

        Stream() = default;

        void AddDocument(const ref_of<Document>::type& document)
        {
            m_documents.push_back(document);
        }

        bool IsEmpty() const { return m_documents.empty(); }
        size_t Count() const { return m_documents.size(); }
        void Clear() { m_documents.clear(); }

        //Structural equality of two streams: the same documents in the same
        //stream order.
        bool Equals(const Stream& other) const
        {
            if(m_documents.size() != other.m_documents.size())
            {
                return false;
            }
            for(size_t index = 0; index < m_documents.size(); ++index)
            {
                if(!m_documents[index]->Equals(*other.m_documents[index]))
                {
                    return false;
                }
            }
            return true;
        }

        std::vector<ref_of<Document>::type> m_documents;
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_STREAM
