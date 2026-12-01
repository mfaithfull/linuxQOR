// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/scanner/delimitertrie.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_DELIMITERTRIE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_DELIMITERTRIE

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/delimiters.h"

namespace qor { namespace data { namespace sgml {

    struct ConstraintHook
    {
        virtual ~ConstraintHook() = default;
        virtual bool Accept(DelimiterRole role, ContextConstraint constraint) const
        {
            static_cast<void>(role);
            return constraint != ContextConstraint::ELEM;
        }
        virtual bool CanBeEmpty(const std::u32string& gi) const
        {
            static_cast<void>(gi);
            return true;
        }
    };

    constexpr std::uint32_t ModeBit(RecognitionMode mode)
    {
        return 1u << static_cast<std::uint32_t>(mode);
    }

    class DelimiterTrie
    {
    public:
        DelimiterTrie() = default;

        explicit DelimiterTrie(const GeneralDelimiterSet& set)
        {
            d_nodes.emplace_back();
            for(std::size_t i = 0; i < set.Count; ++i)
            {
                Insert(set.Entries[i]);
            }
        }

        const Delimiter* LongestMatch(const std::u32string& text, std::size_t pos,
            std::uint32_t activeModes, const ConstraintHook& hook) const
        {
            const Delimiter* best = nullptr;
            std::size_t node = 0;
            std::size_t i = pos;
            while(i < text.size())
            {
                const std::size_t next = ChildOf(node, static_cast<std::uint32_t>(text[i]));
                if(next == 0) break;
                node = next;
                ++i;
                for(std::size_t entry : d_nodes[node].Entries)
                {
                    const Delimiter& candidate = d_entries[entry];
                    if((activeModes & ModeBit(candidate.Mode)) == 0) continue;
                    if(candidate.String.empty()) continue;
                    if(!hook.Accept(candidate.Role, candidate.Constraint)) continue;
                    best = &d_entries[entry];
                    break;
                }
            }
            return best;
        }

    private:
        struct Node
        {
            std::vector<std::pair<std::uint32_t, std::size_t>> Children;
            std::vector<std::size_t> Entries;
        };

        std::size_t ChildOf(std::size_t node, std::uint32_t code) const
        {
            for(const auto& child : d_nodes[node].Children)
            {
                if(child.first == code) return child.second;
            }
            return 0;
        }

        void Insert(const Delimiter& entry)
        {
            std::size_t node = 0;
            for(char32_t ch : entry.String)
            {
                const std::uint32_t code = static_cast<std::uint32_t>(ch);
                std::size_t next = ChildOf(node, code);
                if(next == 0)
                {
                    next = d_nodes.size();
                    d_nodes.emplace_back();
                    d_nodes[node].Children.emplace_back(code, next);
                }
                node = next;
            }
            d_entries.push_back(entry);
            d_nodes[node].Entries.push_back(d_entries.size() - 1);
        }

        std::vector<Node> d_nodes;
        std::vector<Delimiter> d_entries;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_DELIMITERTRIE
