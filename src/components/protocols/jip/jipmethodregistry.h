// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipmethodregistry.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_METHODREGISTRY
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_METHODREGISTRY

#include <map>
#include <string>

#include "src/configuration/configuration.h"
#include "src/qor/memory/reference/reference.h"
#include "jiphandler.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    //Method-name registration table owned by JipProtocol and shared with each
    //per-connection JipServiceFilter. Registration completes before the first
    //accept, so the table is read-only on the hot path and needs no locking.
    //Unlike HTTP there is no fallback handler: a miss is always -32601.

    class qor_pp_module_interface(QOR_JIP) JipMethodRegistry
    {
    public:

        void AddMethod(const std::string& name, ref_of<IJipHandler>::type handler);
        ref_of<IJipHandler>::type Lookup(const std::string& name) const;

    private:

        std::map<std::string, ref_of<IJipHandler>::type> m_handlers;
    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_METHODREGISTRY
