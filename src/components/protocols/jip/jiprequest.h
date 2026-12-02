// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jiprequest.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_REQUEST
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_REQUEST

#include "src/components/data/formats/json/model/value.h"

namespace qor { namespace components { namespace protocols { namespace jip {
    
    //Server side request object
    class JipRequest
    {
    public:

        JipRequest() = default;
        virtual ~JipRequest() = default;

        void SetValue(ref_of<qor::data::model::json::Value>::type value)
        {
            m_request = value;
        }

        ref_of<qor::data::model::json::Value>::type GetValue() const
        {
            return m_request;
        }
        
    private:

        ref_of<qor::data::model::json::Value>::type m_request;
    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_REQUEST
