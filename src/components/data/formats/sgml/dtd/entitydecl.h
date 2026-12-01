// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/dtd/entitydecl.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ENTITYDECL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ENTITYDECL

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/scanner/tokens.h"

namespace qor { namespace data { namespace sgml {

    class EntityDeclParser
    {
    public:
        EntityDeclParser(const ConcreteSyntax& config, bool xmlSubset, Dtd& dtd)
        : d_config(config), d_xmlSubset(xmlSubset), d_dtd(dtd)
        {
        }

        bool Parse(const std::vector<Token>& body, std::string& error)
        {
            std::size_t pos = 0;
            SkipIgnorable(body, pos);
            if(!AcceptKeyword(body, pos, U"ENTITY", error)) return false;
            SkipIgnorable(body, pos);

            EntityRecord record;
            if(!ParseEntityName(body, pos, record, error)) return false;
            SkipIgnorable(body, pos);
            if(!ParseEntityText(body, pos, record, error)) return false;
            SkipIgnorable(body, pos);
            if(!AtEnd(body, pos))
            {
                error = "unexpected token after entity text";
                return false;
            }

            if(record.Kind == EntityKind::Parameter)
            {
                if(d_dtd.ParameterEntities.Count() >= static_cast<std::size_t>(d_config.Capacities.Get(Capacity::ENTCAP)))
                {
                    error = "entity count exceeds ENTCAP";
                    return false;
                }
                d_dtd.ParameterEntities.Add(record);
            }
            else
            {
                if(d_dtd.Entities.Count() >= static_cast<std::size_t>(d_config.Capacities.Get(Capacity::ENTCAP)))
                {
                    error = "entity count exceeds ENTCAP";
                    return false;
                }
                d_dtd.Entities.Add(record);
            }
            return true;
        }

    private:
        static void SkipIgnorable(const std::vector<Token>& body, std::size_t& pos)
        {
            while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
        }

        static bool AtEnd(const std::vector<Token>& body, std::size_t pos)
        {
            return pos >= body.size() || body[pos].Kind == TokenKind::DeclClose;
        }

        static bool AcceptKeyword(const std::vector<Token>& body, std::size_t& pos, const char32_t* word, std::string& error)
        {
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text || body[pos].Text != word)
            {
                error = "expected entity declaration keyword";
                return false;
            }
            ++pos;
            return true;
        }

        std::u32string NormalizeEntityName(const std::u32string& name) const
        {
            if(!d_config.Naming.NameCaseEntity) return name;
            std::u32string out = name;
            for(char32_t& ch : out)
            {
                if(ch >= U'A' && ch <= U'Z') ch += 32;
            }
            return out;
        }

        bool ParseEntityName(const std::vector<Token>& body, std::size_t& pos, EntityRecord& record, std::string& error)
        {
            if(pos < body.size() && body[pos].Kind == TokenKind::Ref && body[pos].Role == DelimiterRole::PERO)
            {
                record.Kind = EntityKind::Parameter;
                record.Name = body[pos].Text;
                ++pos;
                return true;
            }
            if(pos < body.size() && body[pos].Kind == TokenKind::Grp && body[pos].Role == DelimiterRole::RNI)
            {
                ++pos;
                if(pos >= body.size() || body[pos].Kind != TokenKind::Text || body[pos].Text != U"DEFAULT")
                {
                    error = "expected DEFAULT entity name";
                    return false;
                }
                record.Kind = EntityKind::General;
                record.Name = U"#DEFAULT";
                ++pos;
                return true;
            }
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text)
            {
                error = "expected entity name";
                return false;
            }
            record.Kind = EntityKind::General;
            record.Name = NormalizeEntityName(body[pos].Text);
            ++pos;
            return true;
        }

        bool ParseParameterLiteral(const std::vector<Token>& body, std::size_t& pos, std::u32string& text, std::string& error)
        {
            if(pos >= body.size() || body[pos].Kind != TokenKind::LitOpen)
            {
                error = "expected parameter literal";
                return false;
            }
            const DelimiterRole role = body[pos].Role;
            ++pos;
            if(pos >= body.size() || body[pos].Kind != TokenKind::LitClose || body[pos].Role != role)
            {
                error = "unterminated parameter literal";
                return false;
            }
            text = body[pos].Text;
            ++pos;
            if(static_cast<std::int32_t>(text.size()) > d_config.Capacities.Get(Capacity::ENTCHCAP))
            {
                error = "entity text exceeds ENTCHCAP";
                return false;
            }
            return true;
        }

        bool ParseExternalIdentifier(const std::vector<Token>& body, std::size_t& pos, ExternalIdentifier& external, std::string& error)
        {
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text)
            {
                error = "expected SYSTEM or PUBLIC";
                return false;
            }
            const std::u32string keyword = body[pos].Text;
            if(keyword == U"SYSTEM")
            {
                ++pos;
            }
            else if(keyword == U"PUBLIC")
            {
                ++pos;
                SkipIgnorable(body, pos);
                if(!ParseParameterLiteral(body, pos, external.PublicId, error)) return false;
            }
            else
            {
                error = "expected SYSTEM or PUBLIC";
                return false;
            }
            SkipIgnorable(body, pos);
            if(pos < body.size() && body[pos].Kind == TokenKind::LitOpen)
            {
                if(!ParseParameterLiteral(body, pos, external.SystemId, error)) return false;
            }
            return true;
        }

        bool ParseEntityType(const std::vector<Token>& body, std::size_t& pos, EntityRecord& record, std::string& error)
        {
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text)
            {
                error = "expected entity type";
                return false;
            }
            const std::u32string keyword = body[pos].Text;
            if(keyword == U"SUBDOC")
            {
                record.Type = EntityType::Subdoc;
                ++pos;
                return true;
            }
            if(keyword == U"NDATA")
            {
                ++pos;
                SkipIgnorable(body, pos);
                if(pos >= body.size() || body[pos].Kind != TokenKind::Text)
                {
                    error = "expected notation name";
                    return false;
                }
                record.Type = EntityType::NData;
                record.Notation = body[pos].Text;
                ++pos;
                if(d_dtd.FindNotation(record.Notation) == nullptr)
                {
                    error = "undeclared NOTATION in entity declaration";
                    return false;
                }
                return true;
            }
            error = "unknown entity type";
            return false;
        }

        bool ParseEntityText(const std::vector<Token>& body, std::size_t& pos, EntityRecord& record, std::string& error)
        {
            if(pos < body.size() && body[pos].Kind == TokenKind::LitOpen)
            {
                record.Form = EntityForm::LiteralText;
                return ParseParameterLiteral(body, pos, record.Text, error);
            }
            if(pos < body.size() && body[pos].Kind == TokenKind::Text)
            {
                const std::u32string keyword = body[pos].Text;
                if(keyword == U"CDATA" || keyword == U"SDATA" || keyword == U"PI")
                {
                    ++pos;
                    SkipIgnorable(body, pos);
                    record.Form = keyword == U"CDATA" ? EntityForm::CData : (keyword == U"SDATA" ? EntityForm::SData : EntityForm::Pi);
                    return ParseParameterLiteral(body, pos, record.Text, error);
                }
                if(keyword == U"STARTTAG" || keyword == U"ENDTAG" || keyword == U"MS" || keyword == U"MD")
                {
                    if(d_xmlSubset)
                    {
                        error = "bracketed text entity form not allowed in XML subset";
                        return false;
                    }
                    ++pos;
                    SkipIgnorable(body, pos);
                    record.Form = EntityForm::LiteralText;
                    return ParseParameterLiteral(body, pos, record.Text, error);
                }
                if(keyword == U"SYSTEM" || keyword == U"PUBLIC")
                {
                    record.Form = EntityForm::External;
                    if(!ParseExternalIdentifier(body, pos, record.External, error)) return false;
                    SkipIgnorable(body, pos);
                    if(!AtEnd(body, pos)) return ParseEntityType(body, pos, record, error);
                    return true;
                }
            }
            error = "expected entity text";
            return false;
        }

        const ConcreteSyntax& d_config;
        bool d_xmlSubset;
        Dtd& d_dtd;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ENTITYDECL
