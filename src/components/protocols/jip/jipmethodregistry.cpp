// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipmethodregistry.md

#include "src/configuration/configuration.h"
#include "jipmethodregistry.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    //Method-name registration table

    void JipMethodRegistry::AddMethod(const std::string& name, ref_of<IJipHandler>::type handler)
    {
        m_handlers[name] = handler;
    }

    ref_of<IJipHandler>::type JipMethodRegistry::Lookup(const std::string& name) const
    {
        auto found = m_handlers.find(name);
        if(found != m_handlers.end())
        {
            return found->second;
        }
        return ref_of<IJipHandler>::type();
    }

}}}}//qor::components::protocols::jip
