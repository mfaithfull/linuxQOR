// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipresponse.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_RESPONSE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_RESPONSE

#include "src/components/data/formats/json/model/value.h"

namespace qor { namespace components { namespace protocols { namespace jip {
    
    //Response parsed from data returned to client
    class JipResponse
    {
    public:

        JipResponse() = default;
        virtual ~JipResponse() = default;

        void SetValue(ref_of<qor::data::model::json::Value>::type value)
        {
            m_response = value;
        }

        ref_of<qor::data::model::json::Value>::type GetValue() const
        {
            return m_response;
        }
        
    private:

        ref_of<qor::data::model::json::Value>::type m_response;
    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_RESPONSE
