// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/map_pair_frame_base.md

#include "src/configuration/configuration.h"

#include "map_pair_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

void MapPairFrameBase::StartPair(YamlEnv& e, model::yaml::Mapping& map, bool explicitKey)
{
    m_pair = new_ref<model::yaml::Pair>();
    m_pair->m_explicitKey = explicitKey;
    map.AddPair(m_pair);
}

}}} //qor::protocols::yaml
