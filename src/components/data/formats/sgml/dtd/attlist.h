// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/dtd/attlist.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ATTLIST
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ATTLIST

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/dtd/decltokens.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"

namespace qor { namespace data { namespace sgml {

    struct AttlistDecl
    {
        bool IsNameGroup{ false };
        NameGroup Group;
        std::u32string Gi;
        std::vector<AttributeDecl> Attributes;
    };

    class AttlistParser
    {
    public:
        AttlistParser(const ConcreteSyntax& config, bool xmlSubset, const Dtd& dtd)
        : d_config(config), d_xmlSubset(xmlSubset), d_dtd(dtd)
        {
        }

        bool Parse(DeclCursor& cursor, AttlistDecl& out, std::string& error)
        {
            if(!ParseAssociatedElementType(cursor, out, error)) return false;
            for(;;)
            {
                AttributeDecl attr;
                if(!ParseAttributeDefinition(cursor, attr, error)) return false;
                out.Attributes.push_back(std::move(attr));
                if(static_cast<std::int32_t>(out.Attributes.size()) > d_config.Capacities.Get(Capacity::ATTCAP))
                {
                    error = "attribute list exceeds ATTCAP";
                    return false;
                }
                const DeclParam* next = cursor.Peek();
                if(next == nullptr || next->Kind == DeclParam::Kind::DeclClose) break;
            }
            return true;
        }

    private:
        bool ParseAssociatedElementType(DeclCursor& cursor, AttlistDecl& out, std::string& error)
        {
            if(cursor.IsGroup(DelimiterRole::GRPO))
            {
                if(!ParseNameGroup(cursor, out.Group, error)) return false;
                out.IsNameGroup = true;
                out.Gi = out.Group.Names.empty() ? std::u32string() : out.Group.Names.front();
                return true;
            }
            const DeclParam* name = cursor.AcceptNameToken();
            if(name == nullptr)
            {
                error = "expected associated element type";
                return false;
            }
            out.Gi = name->Text;
            return true;
        }

        bool ParseNameGroup(DeclCursor& cursor, NameGroup& group, std::string& error)
        {
            if(!cursor.AcceptGroup(DelimiterRole::GRPO))
            {
                error = "expected name group";
                return false;
            }
            for(;;)
            {
                const DeclParam* name = cursor.AcceptNameToken();
                if(name == nullptr)
                {
                    error = "expected name in name group";
                    return false;
                }
                group.Names.push_back(name->Text);
                if(cursor.IsGroup(DelimiterRole::GRPC)) break;
                if(cursor.IsGroup(DelimiterRole::SEQ)) group.Conn = Connector::Seq;
                else if(cursor.IsGroup(DelimiterRole::AND)) group.Conn = Connector::And;
                else if(cursor.IsGroup(DelimiterRole::OR)) group.Conn = Connector::Or;
                else
                {
                    error = "expected connector in name group";
                    return false;
                }
                cursor.Next();
            }
            cursor.AcceptGroup(DelimiterRole::GRPC);
            return true;
        }

        bool ParseNameTokenGroup(DeclCursor& cursor, NameGroup& group, std::string& error)
        {
            return ParseNameGroup(cursor, group, error);
        }

        bool ParseDeclaredValue(DeclCursor& cursor, AttributeDecl& attr, std::string& error)
        {
            const DeclParam* param = cursor.Peek();
            if(param == nullptr)
            {
                error = "expected declared value";
                return false;
            }
            if(param->Kind == DeclParam::Kind::Group && param->Role == DelimiterRole::GRPO)
            {
                attr.Type = DeclValueType::NameTokenGroup;
                return ParseNameTokenGroup(cursor, attr.Tokens, error);
            }
            if(param->Kind != DeclParam::Kind::Name)
            {
                error = "expected declared value";
                return false;
            }
            const std::u32string& word = param->Text;
            if(word == U"NOTATION")
            {
                cursor.Next();
                attr.Type = DeclValueType::Notation;
                if(!ParseNameGroup(cursor, attr.Notations, error)) return false;
                for(const std::u32string& notation : attr.Notations.Names)
                {
                    if(d_dtd.FindNotation(notation) == nullptr)
                    {
                        error = "undeclared NOTATION in declared value";
                        return false;
                    }
                }
                return true;
            }
            static const struct
            {
                const char32_t* Word;
                DeclValueType Type;
                bool XmlRejected;
            } table[] = {
                { U"CDATA", DeclValueType::CData, false },
                { U"ENTITY", DeclValueType::Entity, false },
                { U"ID", DeclValueType::Id, false },
                { U"IDREF", DeclValueType::Idref, false },
                { U"IDREFS", DeclValueType::Idrefs, false },
                { U"NAME", DeclValueType::Name, false },
                { U"NAMES", DeclValueType::Names, false },
                { U"NMTOKEN", DeclValueType::Nmtoken, false },
                { U"NMTOKENS", DeclValueType::Nmtokens, false },
                { U"NUMBER", DeclValueType::Number, false },
                { U"NUMBERS", DeclValueType::Numbers, false },
                { U"NUTOKEN", DeclValueType::Nutoken, true },
                { U"NUTOKENS", DeclValueType::Nutokens, true },
            };
            for(const auto& entry : table)
            {
                if(word == entry.Word)
                {
                    if(d_xmlSubset && entry.XmlRejected)
                    {
                        error = "declared value not allowed in XML subset";
                        return false;
                    }
                    cursor.Next();
                    attr.Type = entry.Type;
                    return true;
                }
            }
            error = "unknown declared value type";
            return false;
        }

        bool ParseDefaultValue(DeclCursor& cursor, AttributeDecl& attr, std::string& error)
        {
            if(cursor.IsGroup(DelimiterRole::RNI))
            {
                cursor.Next();
                const DeclParam* param = cursor.AcceptNameToken();
                if(param == nullptr)
                {
                    error = "expected default value keyword";
                    return false;
                }
                const std::u32string& word = param->Text;
                if(word == U"FIXED")
                {
                    const std::u32string* value = cursor.AcceptLiteral();
                    if(value == nullptr)
                    {
                        error = "expected fixed attribute value";
                        return false;
                    }
                    if(static_cast<std::int32_t>(value->size()) > d_config.Capacities.Get(Capacity::ATTCHCAP))
                    {
                        error = "attribute value exceeds ATTCHCAP";
                        return false;
                    }
                    attr.Default = AttrDefault::Fixed;
                    attr.FixedValue = *value;
                    return true;
                }
                if(word == U"REQUIRED")
                {
                    attr.Default = AttrDefault::Required;
                    return true;
                }
                if(word == U"IMPLIED")
                {
                    attr.Default = AttrDefault::Implied;
                    return true;
                }
                if(word == U"CURRENT")
                {
                    if(d_xmlSubset)
                    {
                        error = "CURRENT default not allowed in XML subset";
                        return false;
                    }
                    attr.Default = AttrDefault::Current;
                    return true;
                }
                if(word == U"CONREF")
                {
                    if(d_xmlSubset)
                    {
                        error = "CONREF default not allowed in XML subset";
                        return false;
                    }
                    attr.Default = AttrDefault::Conref;
                    return true;
                }
                error = "unknown default value keyword";
                return false;
            }
            const std::u32string* value = cursor.AcceptLiteral();
            if(value == nullptr)
            {
                error = "expected attribute value specification";
                return false;
            }
            if(static_cast<std::int32_t>(value->size()) > d_config.Capacities.Get(Capacity::ATTCHCAP))
            {
                error = "attribute value exceeds ATTCHCAP";
                return false;
            }
            attr.Default = AttrDefault::Value;
            attr.FixedValue = *value;
            return true;
        }

        bool ParseAttributeDefinition(DeclCursor& cursor, AttributeDecl& attr, std::string& error)
        {
            const DeclParam* name = cursor.AcceptNameToken();
            if(name == nullptr)
            {
                error = "expected attribute name";
                return false;
            }
            attr.Name = name->Text;
            if(!ParseDeclaredValue(cursor, attr, error)) return false;
            if(!ParseDefaultValue(cursor, attr, error)) return false;
            return true;
        }

        const ConcreteSyntax& d_config;
        bool d_xmlSubset;
        const Dtd& d_dtd;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ATTLIST
