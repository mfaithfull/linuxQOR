// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/handler/handlerregistry.md

#include "src/configuration/configuration.h"
#include "handlerregistry.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Path/verb registration table

    void HTTPHandlerRegistry::AddHandler(const std::string& path, const std::vector<std::string>& verbs, ref_of<IHTTPHandler>::type handler)
    {
        Registration registration;
        registration.m_mount = path;
        registration.m_verbs = std::set<std::string>(verbs.begin(), verbs.end());
        registration.m_handler = handler;
        m_registrations.push_back(registration);
    }

    void HTTPHandlerRegistry::SetFallbackHandler(ref_of<IHTTPHandler>::type handler)
    {
        m_fallback = handler;
    }

    ref_of<IHTTPHandler>::type HTTPHandlerRegistry::GetFallbackHandler() const
    {
        return m_fallback;
    }

    bool HTTPHandlerRegistry::HasFallbackHandler() const
    {
        return m_fallback.IsNotNull();
    }

    //A mount matches when the path equals it, or begins with it and the join
    //sits on a / boundary: /static matches /static and /static/a but not
    ///staticx. A mount that already ends at a / boundary matches everything
    //below it.
    bool HTTPHandlerRegistry::MountMatches(const std::string& mount, const std::string& path)
    {
        if(path == mount)
        {
            return true;
        }
        if(mount.empty() || path.size() <= mount.size() || path.compare(0, mount.size(), mount) != 0)
        {
            return false;
        }
        return mount.back() == '/' || path[mount.size()] == '/';
    }

    HTTPHandlerRegistry::Match HTTPHandlerRegistry::Lookup(const std::string& path, const std::string& verb, ref_of<IHTTPHandler>::type& handler, std::set<std::string>& verbs) const
    {
        handler = ref_of<IHTTPHandler>::type();
        verbs.clear();

        const Registration* best = nullptr;
        for(const auto& registration : m_registrations)
        {
            if(registration.m_mount == path)
            {
                //Exact match wins outright, whatever else is registered.
                best = &registration;
                break;
            }
            if(MountMatches(registration.m_mount, path)
                && (best == nullptr || registration.m_mount.size() > best->m_mount.size()))
            {
                best = &registration;
            }
        }

        if(best == nullptr)
        {
            return Match::NoMatch;
        }

        if(best->m_verbs.find(verb) != best->m_verbs.end())
        {
            handler = best->m_handler;
            return Match::Handler;
        }

        verbs = best->m_verbs;
        return Match::VerbMiss;
    }

}}}}//qor::components::protocols::http
