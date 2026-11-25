// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/_true.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_TRUE
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_TRUE

#include "valuemodel.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class _True : public ValueModel
    {
    public:

        _True(){};
        virtual ~_True() = default;

        virtual ValueType GetType() const override
        {
            return ValueType::_true;
        }

        virtual bool Equals(const ValueModel& other) const override
        {
            return SameTypeAndStyle(other);
        }
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_TRUE