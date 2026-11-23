// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "property_stash_base.h"

namespace qor { namespace protocols { namespace yaml {

void PropertyStashBase::StashProps(YamlEnv& e)
{
    m_pendingTag = e.m_props.m_tag;
    m_pendingAnchor = e.m_props.m_anchor;
    e.m_props.m_tag.clear();
    e.m_props.m_anchor.clear();
}

void PropertyStashBase::RestoreProps(YamlEnv& e)
{
    e.m_props.m_tag = m_pendingTag;
    e.m_props.m_anchor = m_pendingAnchor;
}

}}} //qor::protocols::yaml
