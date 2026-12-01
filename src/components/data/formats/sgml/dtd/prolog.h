// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/dtd/prolog.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_PROLOG
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_PROLOG

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/dtd/attlist.h"
#include "src/components/data/formats/sgml/dtd/decltokens.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/dtd/elementdecl.h"
#include "src/components/data/formats/sgml/dtd/entitydecl.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"

namespace qor { namespace data { namespace sgml {

    class PrologParser
    {
    public:
        PrologParser(const ConcreteSyntax& config, bool xmlSubset, Dtd& dtd)
        : d_config(config), d_xmlSubset(xmlSubset), d_dtd(dtd)
        {
        }

        bool Parse(Scanner& scanner, std::string& error)
        {
            for(;;)
            {
                const Token token = scanner.Next();
                switch(token.Kind)
                {
                case TokenKind::EndOfInput:
                    error = "missing document type declaration";
                    return false;
                case TokenKind::Comment:
                case TokenKind::PI:
                case TokenKind::ShunnedChar:
                    continue;
                case TokenKind::Text:
                    if(AllSpaces(token.Text)) continue;
                    error = "unexpected text in prolog";
                    return false;
                case TokenKind::MarkedSectionOpen:
                {
                    std::string skipError;
                    if(!SkipMarkedSection(scanner, skipError)) { error = skipError; return false; }
                    continue;
                }
                case TokenKind::DeclOpen:
                {
                    std::vector<Token> body;
                    if(!CollectBody(scanner, body, error)) return false;
                    if(!DispatchTop(body, error)) return false;
                    return true;
                }
                default:
                    error = "unexpected token in prolog";
                    return false;
                }
            }
        }

    private:
        static bool AllSpaces(const std::u32string& text)
        {
            for(char32_t ch : text)
            {
                if(ch != U' ' && ch != U'\t' && ch != U'\n' && ch != U'\r') return false;
            }
            return true;
        }

        static bool SkipMarkedSection(Scanner& scanner, std::string& error)
        {
            std::size_t depth = 1;
            for(;;)
            {
                const Token token = scanner.Next();
                if(token.Kind == TokenKind::EndOfInput)
                {
                    error = "unterminated marked section in prolog";
                    return false;
                }
                if(token.Kind == TokenKind::MarkedSectionOpen) ++depth;
                else if(token.Kind == TokenKind::MarkedSectionClose && --depth == 0) return true;
            }
        }

        static bool CollectBody(Scanner& scanner, std::vector<Token>& body, std::string& error)
        {
            std::size_t depth = 1;
            for(;;)
            {
                const Token token = scanner.Next();
                if(token.Kind == TokenKind::EndOfInput)
                {
                    error = "unterminated declaration";
                    return false;
                }
                if(token.Kind == TokenKind::DeclOpen)
                {
                    ++depth;
                    body.push_back(token);
                    continue;
                }
                if(token.Kind == TokenKind::DeclClose)
                {
                    if(--depth == 0) return true;
                    body.push_back(token);
                    continue;
                }
                body.push_back(token);
            }
        }

        static std::size_t FirstKeywordPos(const std::vector<Token>& body)
        {
            std::size_t pos = 0;
            while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
            return pos;
        }

        static std::u32string KeywordAt(const std::vector<Token>& body, std::size_t pos)
        {
            if(pos < body.size() && body[pos].Kind == TokenKind::Text) return body[pos].Text;
            return std::u32string();
        }

        static bool IsSubsetOpen(const Token& token)
        {
            if(token.Kind == TokenKind::Grp && (token.Role == DelimiterRole::DTGO || token.Role == DelimiterRole::DSO)) return true;
            return token.Kind == TokenKind::Text && token.Text == U"[";
        }

        static bool IsSubsetClose(const Token& token)
        {
            if(token.Kind == TokenKind::Grp && (token.Role == DelimiterRole::DTGC || token.Role == DelimiterRole::DSC)) return true;
            return token.Kind == TokenKind::Text && token.Text == U"]";
        }

        bool DispatchTop(const std::vector<Token>& body, std::string& error)
        {
            const std::size_t pos = FirstKeywordPos(body);
            const std::u32string keyword = KeywordAt(body, pos);
            if(keyword != U"DOCTYPE")
            {
                error = "expected document type declaration";
                return false;
            }
            return ParseDoctype(body, pos + 1, error);
        }

        bool ParseDoctype(const std::vector<Token>& body, std::size_t pos, std::string& error)
        {
            while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text)
            {
                error = "expected document type name";
                return false;
            }
            if(!d_dtd.DocType.Name.empty() && d_dtd.DocType.Name != body[pos].Text)
            {
                error = "duplicate document type declaration";
                return false;
            }
            d_dtd.DocType.Name = body[pos].Text;
            ++pos;
            while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
            if(pos < body.size() && body[pos].Kind == TokenKind::Text &&
                (body[pos].Text == U"SYSTEM" || body[pos].Text == U"PUBLIC"))
            {
                if(!ParseExternalId(body, pos, d_dtd.DocType.External, error)) return false;
            }
            std::size_t subsetStart = pos;
            while(subsetStart < body.size() && !IsSubsetOpen(body[subsetStart])) ++subsetStart;
            if(subsetStart >= body.size()) return true;
            std::size_t depth = 1;
            std::size_t subsetEnd = subsetStart + 1;
            while(subsetEnd < body.size())
            {
                if(IsSubsetOpen(body[subsetEnd])) ++depth;
                else if(IsSubsetClose(body[subsetEnd]) && --depth == 0) break;
                ++subsetEnd;
            }
            if(subsetEnd >= body.size())
            {
                error = "unterminated dtd subset";
                return false;
            }
            return ParseSubset(body, subsetStart + 1, subsetEnd, error);
        }

        bool ParseExternalId(const std::vector<Token>& body, std::size_t& pos, ExternalIdentifier& external, std::string& error)
        {
            if(body[pos].Text == U"PUBLIC")
            {
                external.IsPublic = true;
                ++pos;
                while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
                if(!ParseLiteral(body, pos, external.PublicId, error)) return false;
            }
            else
            {
                ++pos;
            }
            while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
            if(pos < body.size() && body[pos].Kind == TokenKind::LitOpen)
            {
                if(!ParseLiteral(body, pos, external.SystemId, error)) return false;
            }
            return true;
        }

        static bool ParseLiteral(const std::vector<Token>& body, std::size_t& pos, std::u32string& text, std::string& error)
        {
            if(pos >= body.size() || body[pos].Kind != TokenKind::LitOpen)
            {
                error = "expected literal";
                return false;
            }
            const DelimiterRole role = body[pos].Role;
            ++pos;
            if(pos >= body.size() || body[pos].Kind != TokenKind::LitClose || body[pos].Role != role)
            {
                error = "unterminated literal";
                return false;
            }
            text = body[pos].Text;
            ++pos;
            return true;
        }

        bool ParseSubset(const std::vector<Token>& body, std::size_t pos, std::size_t end, std::string& error)
        {
            while(pos < end)
            {
                const Token& token = body[pos];
                if(token.Kind == TokenKind::DeclOpen)
                {
                    std::size_t depth = 1;
                    std::size_t start = pos + 1;
                    std::size_t stop = start;
                    while(stop < end)
                    {
                        if(body[stop].Kind == TokenKind::DeclOpen) ++depth;
                        else if(body[stop].Kind == TokenKind::DeclClose && --depth == 0) break;
                        ++stop;
                    }
                    if(stop >= end)
                    {
                        error = "unterminated declaration in dtd subset";
                        return false;
                    }
                    std::vector<Token> decl(body.begin() + start, body.begin() + stop);
                    if(!Dispatch(decl, error)) return false;
                    pos = stop + 1;
                    continue;
                }
                ++pos;
            }
            return true;
        }

        bool Dispatch(const std::vector<Token>& body, std::string& error)
        {
            const std::size_t pos = FirstKeywordPos(body);
            if(pos < body.size() && body[pos].Kind == TokenKind::Ref && body[pos].Role == DelimiterRole::PERO)
            {
                std::vector<DeclParam> params;
                if(!DeclTokenizer::Build(d_config, d_dtd.ParameterEntities, body, params, error)) return false;
                DeclCursor cursor(params);
                const DeclParam* keyword = cursor.AcceptNameToken();
                if(keyword == nullptr)
                {
                    error = "expected declaration keyword";
                    return false;
                }
                return DispatchKeyword(keyword->Text, cursor, error);
            }
            const std::u32string keyword = KeywordAt(body, pos);
            if(keyword == U"ENTITY")
            {
                EntityDeclParser parser(d_config, d_xmlSubset, d_dtd);
                return parser.Parse(body, error);
            }
            if(keyword == U"ELEMENT" || keyword == U"ATTLIST" || keyword == U"NOTATION" ||
                keyword == U"SHORTREF" || keyword == U"USEMAP")
            {
                std::vector<DeclParam> params;
                if(!DeclTokenizer::Build(d_config, d_dtd.ParameterEntities, body, params, error)) return false;
                DeclCursor cursor(params);
                cursor.Next();
                return DispatchKeyword(keyword, cursor, error);
            }
            error = "unknown declaration in dtd";
            return false;
        }

        bool DispatchKeyword(const std::u32string& keyword, DeclCursor& cursor, std::string& error)
        {
            if(keyword == U"ELEMENT") return ParseElement(cursor, error);
            if(keyword == U"ATTLIST") return ParseAttlist(cursor, error);
            if(keyword == U"NOTATION") return ParseNotation(cursor, error);
            if(keyword == U"SHORTREF") return ParseShortref(cursor, error);
            if(keyword == U"USEMAP") return ParseUsemap(cursor, error);
            error = "unknown declaration in dtd";
            return false;
        }

        bool ParseElement(DeclCursor& cursor, std::string& error)
        {
            ElementDecl decl;
            ElementDeclParser parser(d_config);
            if(!parser.Parse(cursor, decl, error)) return false;
            if(!decl.Gi.empty() && d_dtd.FindElement(decl.Gi) != nullptr)
            {
                error = "duplicate element declaration";
                return false;
            }
            if(d_dtd.Elements.size() >= static_cast<std::size_t>(d_config.Capacities.Get(Capacity::ELEMCAP)))
            {
                error = "element count exceeds ELEMCAP";
                return false;
            }
            d_dtd.Elements.push_back(std::move(decl));
            return true;
        }

        bool ParseAttlist(DeclCursor& cursor, std::string& error)
        {
            AttlistDecl attlist;
            AttlistParser parser(d_config, d_xmlSubset, d_dtd);
            if(!parser.Parse(cursor, attlist, error)) return false;
            std::vector<AttributeDecl>& list = d_dtd.Attributes[attlist.Gi];
            for(const AttributeDecl& attr : attlist.Attributes)
            {
                for(const AttributeDecl& existing : list)
                {
                    if(existing.Name == attr.Name)
                    {
                        error = "duplicate attribute declaration";
                        return false;
                    }
                }
                list.push_back(attr);
            }
            return true;
        }

        bool ParseNotation(DeclCursor& cursor, std::string& error)
        {
            const DeclParam* name = cursor.AcceptNameToken();
            if(name == nullptr)
            {
                error = "expected notation name";
                return false;
            }
            NotationDecl notation;
            notation.Name = name->Text;
            const DeclParam* keyword = cursor.Peek();
            if(keyword == nullptr || keyword->Kind != DeclParam::Kind::Name ||
                (keyword->Text != U"SYSTEM" && keyword->Text != U"PUBLIC"))
            {
                error = "expected SYSTEM or PUBLIC";
                return false;
            }
            if(keyword->Text == U"PUBLIC")
            {
                notation.External.IsPublic = true;
                cursor.Next();
                const std::u32string* publicId = cursor.AcceptLiteral();
                if(publicId == nullptr)
                {
                    error = "expected public identifier";
                    return false;
                }
                notation.External.PublicId = *publicId;
            }
            else
            {
                cursor.Next();
            }
            const std::u32string* systemId = cursor.AcceptLiteral();
            if(systemId != nullptr) notation.External.SystemId = *systemId;
            if(d_dtd.FindNotation(notation.Name) != nullptr)
            {
                error = "duplicate notation declaration";
                return false;
            }
            if(d_dtd.Notations.size() >= static_cast<std::size_t>(d_config.Capacities.Get(Capacity::NOTCAP)))
            {
                error = "notation count exceeds NOTCAP";
                return false;
            }
            d_dtd.Notations.emplace(notation.Name, std::move(notation));
            return true;
        }

        bool ParseShortref(DeclCursor& cursor, std::string& error)
        {
            if(!d_config.Features.ShortTag)
            {
                error = "SHORTREF not allowed";
                return false;
            }
            const DeclParam* mapName = cursor.AcceptNameToken();
            if(mapName == nullptr)
            {
                error = "expected map name";
                return false;
            }
            ShortrefMap map;
            map.Name = mapName->Text;
            for(;;)
            {
                const std::u32string* delimiter = cursor.AcceptLiteral();
                if(delimiter == nullptr) break;
                const DeclParam* entity = cursor.AcceptNameToken();
                if(entity == nullptr)
                {
                    error = "expected entity name in short reference mapping";
                    return false;
                }
                map.Mappings.push_back({ *delimiter, entity->Text });
            }
            if(map.Mappings.empty())
            {
                error = "short reference map has no mappings";
                return false;
            }
            if(d_dtd.ShortrefMaps.Count() >= static_cast<std::size_t>(d_config.Capacities.Get(Capacity::MAPCAP)))
            {
                error = "map count exceeds MAPCAP";
                return false;
            }
            d_dtd.ShortrefMaps.Add(map);
            return true;
        }

        bool ParseUsemap(DeclCursor& cursor, std::string& error)
        {
            if(!d_config.Features.ShortTag)
            {
                error = "USEMAP not allowed";
                return false;
            }
            std::u32string mapName;
            if(cursor.IsGroup(DelimiterRole::RNI))
            {
                cursor.Next();
                if(!cursor.AcceptName(U"EMPTY"))
                {
                    error = "expected EMPTY map specification";
                    return false;
                }
            }
            else
            {
                const DeclParam* name = cursor.AcceptNameToken();
                if(name == nullptr)
                {
                    error = "expected map name";
                    return false;
                }
                mapName = name->Text;
                if(d_dtd.ShortrefMaps.Find(mapName) == nullptr)
                {
                    error = "undeclared short reference map";
                    return false;
                }
            }
            const DeclParam* element = cursor.AcceptNameToken();
            if(element != nullptr)
            {
                d_dtd.UseMaps.Add(element->Text, mapName);
            }
            else
            {
                d_dtd.UseMaps.Add(U"", mapName);
            }
            return true;
        }

        const ConcreteSyntax& d_config;
        bool d_xmlSubset;
        Dtd& d_dtd;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_PROLOG
