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

        virtual ValueType GetType()
        {
            return ValueType::_null;
        }

        ScalarStyle GetStyle() const { return m_style; }
        void SetStyle(ScalarStyle style) { m_style = style; }

    private:

        ScalarStyle m_style{ScalarStyle::plain};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_VALUEMODEL