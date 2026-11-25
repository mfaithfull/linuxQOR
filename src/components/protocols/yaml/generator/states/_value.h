// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_value.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_VALUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_VALUE

#include <cstddef>
#include <unordered_set>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/value.h"
#include "src/components/protocols/yaml/model/sequence.h"
#include "src/components/protocols/yaml/model/mapping.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //The anchored nodes already written in the current document: an alias
    //resolves to the same model node object, so ref identity in this set says
    //the node has been emitted and can be re-emitted as an alias. The document
    //state owns one and threads it down the collection states.
    using EmittedNodes = std::unordered_set<qor::protocols::model::yaml::Value*>;

    //True when the node is a sequence or mapping recorded in block form: such
    //a child opens its own line, so the separator before it is the line break
    //it emits itself rather than a space.
    inline bool IsBlockCollectionNode(qor::protocols::model::yaml::Value* value)
    {
        if(value == nullptr)
        {
            return false;
        }
        switch(value->GetType())
        {
            case model::yaml::ValueType::sequence:
            {
                auto sequence = dynamic_cast<model::yaml::Sequence*>(value->GetValue().operator->());
                return (sequence != nullptr) && !sequence->m_flow;
            }
            case model::yaml::ValueType::mapping:
            {
                auto mapping = dynamic_cast<model::yaml::Mapping*>(value->GetValue().operator->());
                return (mapping != nullptr) && !mapping->m_flow;
            }
            default:
            {
                return false;
            }
        }
    }

    //True when a block collection child carries properties or is re-emitted as
    //an alias: the prologue lands on the indicator's line, so the indicator
    //needs its separation space even though the collection itself opens a line.
    inline bool NeedsIndicatorSpace(qor::protocols::model::yaml::Value* value, EmittedNodes* emitted)
    {
        if(!IsBlockCollectionNode(value))
        {
            return false;
        }
        if(!value->GetAnchor().empty() || !value->GetTag().empty())
        {
            return true;
        }
        return emitted != nullptr && emitted->find(value) != emitted->end();
    }

    //node ::= [ properties ] scalar / sequence / mapping
    //
    //Routes a model value to the state that writes it, choosing the scalar
    //state from the value type and the recorded scalar style. A node already
    //in the emitted set is re-emitted as an alias instead of being written
    //again, and a node with anchor or tag properties gets the property
    //prologue first.
    class qor_pp_module_interface(QOR_YAML) _value final : public qor::components::generator::GeneratorState
    {
    public:

        //indent is the column at which this value's content is written; it is
        //carried down the state stack so nested block collections line up.
        //emitted is the per-document set of anchored nodes already written,
        //null when alias detection is not in play.
        _value(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Value* value, size_t indent = 0, EmittedNodes* emitted = nullptr);
        virtual ~_value() noexcept;

    private:

        qor::protocols::model::yaml::Value* m_value;
        EmittedNodes* m_emitted;
        size_t m_indent;
        bool m_isAlias;
        bool m_hasProperties;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_VALUE
