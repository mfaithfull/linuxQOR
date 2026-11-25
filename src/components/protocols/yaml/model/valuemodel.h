// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/valuemodel.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUEMODEL
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUEMODEL

namespace qor { namespace protocols { namespace model { namespace yaml {

    //value = scalar / sequence / mapping
    enum class ValueType
    {
        _null,
        _true,
        _false,
        number,
        string,
        sequence,
        mapping
    };

    //Scalar presentation style, recorded for generator fidelity: how the
    //scalar was written in the source so a round-trip can re-emit it the
    //same way. Collections inherit the member but never set it (plain).
    enum class ScalarStyle
    {
        plain,
        single,
        double_,
        literal,
        folded
    };

    class ValueModel
    {
    public:

        virtual ~ValueModel() = default;

        virtual ValueType GetType() const
        {
            return ValueType::_null;
        }

        ScalarStyle GetStyle() const { return m_style; }
        void SetStyle(ScalarStyle style) { m_style = style; }

        //Structural equality of the payload. The base owns no payload to
        //compare, so it is never equal: every concrete model overrides this
        //and starts from SameTypeAndStyle before comparing its own members.
        virtual bool Equals(const ValueModel& /*other*/) const
        {
            return false;
        }

        //G7 tolerance: plain/single/double_ are interchangeable when the
        //payload and resolved type match, because the generator's
        //plain-safety fallback may change the quoted form. literal/folded
        //are compared strictly: the generator reproduces them exactly.
        static bool StyleEquivalent(ScalarStyle left, ScalarStyle right)
        {
            if(left == right)
            {
                return true;
            }
            return IsPlainOrQuoted(left) && IsPlainOrQuoted(right);
        }

        //Shared prefix for the Equals overrides: same resolved type and
        //style under the G7 tolerance.
        bool SameTypeAndStyle(const ValueModel& other) const
        {
            return GetType() == other.GetType() && StyleEquivalent(GetStyle(), other.GetStyle());
        }

    private:

        static bool IsPlainOrQuoted(ScalarStyle style)
        {
            return style == ScalarStyle::plain || style == ScalarStyle::single || style == ScalarStyle::double_;
        }

        ScalarStyle m_style{ScalarStyle::plain};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUEMODEL