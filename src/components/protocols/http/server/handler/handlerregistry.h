// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/handler/handlerregistry.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_HANDLERREGISTRY
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_HANDLERREGISTRY

#include <set>
#include <string>
#include <vector>

#include "src/configuration/configuration.h"
#include "src/qor/memory/reference/reference.h"
#include "handler.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Path/verb registration table owned by HTTPProtocol and shared with each
    //per-connection HTTPFilter. Registration completes before the first
    //accept, so the table is read-only on the hot path and needs no locking.

    class qor_pp_module_interface(QOR_HTTP) HTTPHandlerRegistry
    {
    public:

        enum class Match
        {
            NoMatch,
            Handler,
            VerbMiss
        };

        void AddHandler(const std::string& path, const std::vector<std::string>& verbs, ref_of<IHTTPHandler>::type handler);
        void SetFallbackHandler(ref_of<IHTTPHandler>::type handler);
        ref_of<IHTTPHandler>::type GetFallbackHandler() const;
        bool HasFallbackHandler() const;

        //Exact path match wins, else the longest registered prefix mount wins.
        //A mount matches when the path equals it or begins with it at a /
        //boundary. On VerbMiss the matched mount's verbs seed the Allow header.
        Match Lookup(const std::string& path, const std::string& verb, ref_of<IHTTPHandler>::type& handler, std::set<std::string>& verbs) const;

    private:

        struct Registration
        {
            std::string m_mount;
            std::set<std::string> m_verbs;
            ref_of<IHTTPHandler>::type m_handler;
        };

        static bool MountMatches(const std::string& mount, const std::string& path);

        std::vector<Registration> m_registrations;
        ref_of<IHTTPHandler>::type m_fallback;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_HANDLERREGISTRY
