// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/json/model/value.md

#ifndef QOR_PP_H_DATA_JSON_MODEL_VALUE
#define QOR_PP_H_DATA_JSON_MODEL_VALUE

#include "valuemodel.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/qor/essentials/datastructures/polymorphic.h"

namespace qor {

    class Property;

}//qor

namespace qor { namespace data{ namespace model{ namespace json {

    class Value
    {
    public:        

        Value(){ }
        virtual ~Value() = default;

        //Builds a new JSON model Value from a qor::Property tree. The
        //conversion lives in qor_jsondata (conversion.cpp) so the dependency
        //order stays qor_property -> qor_jsondata. Raises a continuable issue
        //when the property has no JSON counterpart at all, and a warning for
        //each part that can only be converted partially.
        static qor_pp_module_interface(QOR_JSON) ref_of<Value>::type FromProperty(const qor::Property& property);

        //Builds a new qor::Property from this JSON model Value, the reverse of
        //FromProperty. The conversion lives in qor_jsondata (conversion.cpp)
        //so the dependency order stays qor_property -> qor_jsondata. The root
        //Property and any JSON array elements are unnamed because a JSON Value
        //carries no name of its own; object members name their Properties.
        //Raises a continuable issue when the Value has no Property counterpart
        //at all, and a warning for each part that can only be converted
        //partially.
        qor_pp_module_interface(QOR_JSON) ref_of<qor::Property>::type ToProperty();

        polymorphic<ValueModel>& GetValue()
        {
            return m_valueModel;
        }

        void SetValue(const polymorphic<ValueModel>& value)
        {
            m_valueModel = value;
        }
        
        ValueType GetType() { return m_valueModel->GetType(); };
        
    private:

        //ref_of<ValueModel>::type m_value;
        polymorphic<ValueModel> m_valueModel;
    };

}}}}//qor::data::model::json

#endif//QOR_PP_H_DATA_JSON_MODEL_VALUE