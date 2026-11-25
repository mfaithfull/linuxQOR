// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/container.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_CONTAINER
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_CONTAINER

#include "value.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    //Common base for every node that holds completed children: Sequence,
    //Mapping and the document-level Document. The parser keeps an open
    //container stack of ref_of<Container>; when a child node completes it is
    //appended through the top of that stack, so the model tree is the single
    //encoding of the open path (no parallel slot stack). Each concrete
    //container decides where an appended child lands.
    class Container : public ValueModel
    {
    public:

        virtual ~Container() = default;

        virtual void Append(const ref_of<Value>::type& child) = 0;
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_CONTAINER
