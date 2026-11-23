// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "map_pair_frame_base.h"
#include "../../../model/string.h"
#include "../../../model/number.h"

namespace qor { namespace protocols { namespace yaml {

std::string MapPairFrameBase::PairKeyText(model::yaml::Value& slot)
{
    model::yaml::ValueModel& model = *slot.GetValue();
    switch(model.GetType())
    {
    case model::yaml::ValueType::string:
        if(model::yaml::String* s = dynamic_cast<model::yaml::String*>(&model))
        {
            return s->GetValue();
        }
        break;
    case model::yaml::ValueType::number:
        if(model::yaml::Number* n = dynamic_cast<model::yaml::Number*>(&model))
        {
            const double d = n->GetValue();
            if(d == static_cast<double>(static_cast<long long>(d)))
            {
                return std::to_string(static_cast<long long>(d));
            }
        }
        break;
    case model::yaml::ValueType::_true:
        return "true";
    case model::yaml::ValueType::_false:
        return "false";
    default:
        break;
    }
    return std::string();
}

void MapPairFrameBase::StartPair(YamlEnv& e, model::yaml::Mapping& map)
{
    m_pair = new_ref<model::yaml::Pair>();
    map.m_pairs.push_back(m_pair);
    m_capture = new_ref<model::yaml::Pair>();
    YamlEnv::Pending slot;
    slot.m_kind = YamlEnv::Pending::MapPair;
    slot.m_pair = m_capture;
    e.PushSlot(slot);
}

void MapPairFrameBase::SetPairKeyFromCapture(YamlEnv& e)
{
    e.PopSlot();
    m_pair->SetKey(PairKeyText(m_capture->GetValue()));
}

void MapPairFrameBase::PushPairSlot(YamlEnv& e)
{
    YamlEnv::Pending slot;
    slot.m_kind = YamlEnv::Pending::MapPair;
    slot.m_pair = m_pair;
    e.PushSlot(slot);
}

}}} //qor::protocols::yaml
