// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/number.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_NUMBER
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_NUMBER

#include "valuemodel.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class Number : public ValueModel
    {
    public:

        Number(){ }
        virtual ~Number() = default;
        double GetValue() const {return m_value;}
        void SetValue(const double& value){ m_value = value;}

        virtual ValueType GetType() const override
        {
            return ValueType::number;
        }

        //Exact double compare: safe because the generator writes the value
        //with std::to_chars shortest round-trip, so a written and re-parsed
        //number lands on the same double.
        virtual bool Equals(const ValueModel& other) const override
        {
            if(!SameTypeAndStyle(other))
            {
                return false;
            }
            return m_value == static_cast<const Number&>(other).m_value;
        }

    private:

        double m_value{ 0.0 };
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_NUMBER
