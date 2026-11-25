// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/_false.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_FALSE
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_FALSE

#include "valuemodel.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class _False : public ValueModel
    {
    public:

        _False(){};
        virtual ~_False() = default;

        bool GetValue() const { return false; }

        virtual ValueType GetType() const override
        {
            return ValueType::_false;
        }

        virtual bool Equals(const ValueModel& other) const override
        {
            return SameTypeAndStyle(other);
        }
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_FALSE