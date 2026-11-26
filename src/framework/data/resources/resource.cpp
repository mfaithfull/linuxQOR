// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/resources/resource.md

#include "src/configuration/configuration.h"

#include "resource.h"
#include "manager.h"

namespace qor{ namespace framework{

    const char* Resource::s_baseResourceType = "Base resource type";

    Resource::Resource(ResourceManager* manager, Resource* batchKey) : m_batchKey(batchKey), m_manager(manager), m_status(Unknown)
    {
        qor::connect(*this, &Resource::StatusEvent, *m_manager, &ResourceManager::ReceiveResourceUpdate, qor::ConnectionKind::QueuedConnection);
    }

    Resource::Resource(const Resource& src)
    {
        m_batchKey = src.m_batchKey;
        m_manager = src.m_manager;
        m_status = src.m_status;
        m_URIBuilder = src.m_URIBuilder;

        qor::connect(*this, &Resource::StatusEvent, *m_manager, &ResourceManager::ReceiveResourceUpdate, qor::ConnectionKind::QueuedConnection);
    }

    Resource::~Resource()
    {
        qor::disconnect(*this, &Resource::StatusEvent, *m_manager, &ResourceManager::ReceiveResourceUpdate);
    }

    ResourceManager* Resource::Manager()
    {
        return m_manager;
    }

    const char* Resource::Type()
    {
        return s_baseResourceType;
    }

    std::string Resource::URI()
    {
        return m_URIBuilder.Build().ToString();
    }

    void Resource::Name()
    {
        //override to set the URI for the resource
        //Always call this base implementation at the end of the overriden implementation
        m_status = Named;
        StatusEvent(this, m_status);
    }

    void Resource::Locate()
    {
        //Override to verify the presence of the resource
        //Always call this base implementation at the end of the overrriden implementation
        m_status = Located;
        StatusEvent(this, m_status);
    }

    void Resource::Claim()
    {
        //Override to grab the resource, and discover any sub resources
        //Always call this base implementation at the end of the overriden implementation
        m_status = Claimed;
        StatusEvent(this, m_status);
    }

    void Resource::Load()
    {
        //Override to load the resource into memory, parse it, and make it available for use
        //Always call this base implementation at the end of the overriden implementation
        m_status = Available;
        StatusEvent(this, m_status);
    }

    void Resource::Remove()
    {
        //Override to remove the resource from memory, and clean up any sub resources
        //Always call this base implementation at the end of the overriden implementation
        m_status = Removed;
        StatusEvent(this, m_status);
    }

    qor_pp_signal_func Resource::StatusEvent(Resource* res, ResourceStatus status)
    {
        qor_pp_signal(StatusEvent, res, status);
    }

}}//qor::framework