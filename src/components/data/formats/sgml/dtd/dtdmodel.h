// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/dtd/dtdmodel.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_DTDMODEL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_DTDMODEL

#include "src/configuration/configuration.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/entities/entitymodel.h"

namespace qor { namespace data { namespace sgml {

    enum class Occurrence
    {
        None, Opt, Rep, Plus
    };

    enum class Connector
    {
        Seq, And, Or
    };

    struct ModelNode
    {
        enum class Kind
        {
            Pcdata, Element, Group, DataTag
        };

        Kind Kind{ Kind::Pcdata };
        std::u32string Name;
        Connector Conn{ Connector::Seq };
        std::vector<ModelNode> Children;
        Occurrence Occ{ Occurrence::None };
        std::vector<std::u32string> Templates;
        std::u32string Padding;
    };

    struct NameGroup
    {
        Connector Conn{ Connector::Or };
        std::vector<std::u32string> Names;
    };

    struct ElementDecl
    {
        enum class DeclContent
        {
            Model, CData, RcData, Empty
        };

        std::u32string Gi;
        bool IsNameGroup{ false };
        NameGroup Group;
        bool IsRanked{ false };
        std::u32string RankStem;
        std::int32_t Rank{ 0 };
        bool HasOmit{ false };
        bool StartOmissible{ false };
        bool EndOmissible{ false };
        DeclContent Content{ DeclContent::Model };
        bool Any{ false };
        ModelNode Model;
        bool HasExclusions{ false };
        NameGroup Exclusions;
        bool HasInclusions{ false };
        NameGroup Inclusions;
    };

    enum class DeclValueType
    {
        CData, Entity, Id, Idref, Idrefs, Name, Names, Nmtoken, Nmtokens,
        Number, Numbers, Nutoken, Nutokens, Notation, NameTokenGroup
    };

    enum class AttrDefault
    {
        Implied, Required, Fixed, Current, Conref, Value
    };

    struct AttributeDecl
    {
        std::u32string Name;
        DeclValueType Type{ DeclValueType::CData };
        NameGroup Notations;
        NameGroup Tokens;
        AttrDefault Default{ AttrDefault::Implied };
        std::u32string FixedValue;
    };

    struct NotationDecl
    {
        std::u32string Name;
        ExternalIdentifier External;
    };

    struct DoctypeDecl
    {
        std::u32string Name;
        ExternalIdentifier External;
    };

    struct Dtd
    {
        DoctypeDecl DocType;
        std::vector<ElementDecl> Elements;
        std::map<std::u32string, std::vector<AttributeDecl>> Attributes;
        std::map<std::u32string, NotationDecl> Notations;
        GeneralEntityTable Entities;
        ParameterEntityTable ParameterEntities;
        ShortrefMapSet ShortrefMaps;
        UseMapTable UseMaps;

        const ElementDecl* FindElement(const std::u32string& gi) const
        {
            for(const ElementDecl& decl : Elements)
            {
                if(decl.Gi == gi) return &decl;
            }
            return nullptr;
        }

        const std::vector<AttributeDecl>* FindAttributes(const std::u32string& gi) const
        {
            const auto it = Attributes.find(gi);
            return it == Attributes.end() ? nullptr : &it->second;
        }

        const NotationDecl* FindNotation(const std::u32string& name) const
        {
            const auto it = Notations.find(name);
            return it == Notations.end() ? nullptr : &it->second;
        }
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_DTDMODEL
