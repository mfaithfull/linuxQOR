// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/entities/entitymodel.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_ENTITYMODEL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_ENTITYMODEL

#include "src/configuration/configuration.h"

#include <map>
#include <string>
#include <vector>

namespace qor { namespace data { namespace sgml {

    enum class EntityKind
    {
        General, Parameter
    };

    enum class EntityForm
    {
        LiteralText, CData, SData, Pi, External, NoExpand
    };

    enum class EntityType
    {
        Sgml, Subdoc, NData
    };

    struct ExternalIdentifier
    {
        bool IsPublic{ false };
        std::u32string PublicId;
        std::u32string SystemId;
    };

    struct EntityRecord
    {
        std::u32string Name;
        EntityKind Kind{ EntityKind::General };
        EntityForm Form{ EntityForm::LiteralText };
        std::u32string Text;
        ExternalIdentifier External;
        EntityType Type{ EntityType::Sgml };
        std::u32string Notation;
        std::u32string SourceSpan;
    };

    class EntityTable
    {
    public:
        explicit EntityTable(EntityKind kind) : d_kind(kind) {}

        EntityKind Kind() const { return d_kind; }

        void Add(const EntityRecord& record)
        {
            d_records.emplace(record.Name, record);
        }

        const EntityRecord* Find(const std::u32string& name) const
        {
            const auto it = d_records.find(name);
            return it == d_records.end() ? nullptr : &it->second;
        }

        const EntityRecord* FindByLiteral(const std::u32string& text) const
        {
            for(const auto& entry : d_records)
            {
                if(entry.second.Text == text) return &entry.second;
            }
            return nullptr;
        }

        bool Contains(const std::u32string& name) const
        {
            return d_records.find(name) != d_records.end();
        }

        std::size_t Count() const { return d_records.size(); }

    private:
        EntityKind d_kind;
        std::map<std::u32string, EntityRecord> d_records;
    };

    class GeneralEntityTable : public EntityTable
    {
    public:
        GeneralEntityTable() : EntityTable(EntityKind::General) {}
    };

    class ParameterEntityTable : public EntityTable
    {
    public:
        ParameterEntityTable() : EntityTable(EntityKind::Parameter) {}
    };

    struct ShortrefMapping
    {
        std::u32string Delimiter;
        std::u32string EntityName;
    };

    struct ShortrefMap
    {
        std::u32string Name;
        std::vector<ShortrefMapping> Mappings;

        const ShortrefMapping* Find(const std::u32string& delimiter) const
        {
            for(const ShortrefMapping& mapping : Mappings)
            {
                if(mapping.Delimiter == delimiter) return &mapping;
            }
            return nullptr;
        }
    };

    class ShortrefMapSet
    {
    public:
        void Add(const ShortrefMap& map) { d_maps.emplace(map.Name, map); }

        const ShortrefMap* Find(const std::u32string& name) const
        {
            const auto it = d_maps.find(name);
            return it == d_maps.end() ? nullptr : &it->second;
        }

        std::size_t Count() const { return d_maps.size(); }

    private:
        std::map<std::u32string, ShortrefMap> d_maps;
    };

    class UseMapTable
    {
    public:
        void Add(const std::u32string& elementName, const std::u32string& mapName)
        {
            d_maps[elementName] = mapName;
        }

        const std::u32string* Find(const std::u32string& elementName) const
        {
            const auto it = d_maps.find(elementName);
            return it == d_maps.end() ? nullptr : &it->second;
        }

    private:
        std::map<std::u32string, std::u32string> d_maps;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_ENTITYMODEL
