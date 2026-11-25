// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/_null.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_NULL
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_NULL

#include "valuemodel.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class _Null : public ValueModel
    {
    public:

        _Null(){}
        virtual ~_Null() = default;

        virtual ValueType GetType() const override
        {
            return ValueType::_null;
        }

        virtual bool Equals(const ValueModel& other) const override
        {
            return SameTypeAndStyle(other);
        }

    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_NULL