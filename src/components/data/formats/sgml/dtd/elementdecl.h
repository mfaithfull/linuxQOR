// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/dtd/elementdecl.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ELEMENTDECL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ELEMENTDECL

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/dtd/decltokens.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"

namespace qor { namespace data { namespace sgml {

    class ElementDeclParser
    {
    public:
        explicit ElementDeclParser(const ConcreteSyntax& config)
        : d_config(config)
        {
        }

        bool Parse(DeclCursor& cursor, ElementDecl& out, std::string& error)
        {
            if(!ParseElementType(cursor, out, error)) return false;
            if(!ParseOmit(cursor, out, error)) return false;
            if(!ParseContent(cursor, out, error)) return false;
            if(!ParseExceptions(cursor, out, error)) return false;
            return true;
        }

    private:
        static bool IsNumber(const std::u32string& text)
        {
            if(text.empty()) return false;
            for(char32_t ch : text)
            {
                if(ch < U'0' || ch > U'9') return false;
            }
            return true;
        }

        static std::int32_t ParseNumber(const std::u32string& text)
        {
            std::int32_t value = 0;
            for(char32_t ch : text) value = value * 10 + static_cast<std::int32_t>(ch - U'0');
            return value;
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

        bool ParseElementType(DeclCursor& cursor, ElementDecl& out, std::string& error)
        {
            if(cursor.IsGroup(DelimiterRole::GRPO))
            {
                NameGroup group;
                if(!ParseNameGroup(cursor, group, error)) return false;
                const DeclParam* rank = cursor.Peek();
                if(rank != nullptr && rank->Kind == DeclParam::Kind::Name && IsNumber(rank->Text))
                {
                    if(!d_config.Features.Rank)
                    {
                        error = "ranked name group not allowed";
                        return false;
                    }
                    out.IsRanked = true;
                    out.RankStem = group.Names.front();
                    out.Rank = ParseNumber(rank->Text);
                    cursor.Next();
                    out.Gi = out.RankStem;
                }
                else
                {
                    out.IsNameGroup = true;
                    out.Group = group;
                    out.Gi = group.Names.empty() ? std::u32string() : group.Names.front();
                }
                return true;
            }
            const DeclParam* name = cursor.AcceptNameToken();
            if(name == nullptr)
            {
                error = "expected element type";
                return false;
            }
            out.Gi = name->Text;
            const DeclParam* rank = cursor.Peek();
            if(rank != nullptr && rank->Kind == DeclParam::Kind::Name && IsNumber(rank->Text))
            {
                if(!d_config.Features.Rank)
                {
                    error = "ranked element not allowed";
                    return false;
                }
                out.IsRanked = true;
                out.RankStem = out.Gi;
                out.Rank = ParseNumber(rank->Text);
                cursor.Next();
            }
            return true;
        }

        bool ParseOmit(DeclCursor& cursor, ElementDecl& out, std::string& error)
        {
            const bool startO = cursor.IsName(U"O");
            const bool startMinus = cursor.IsGroup(DelimiterRole::MINUS);
            if(!startO && !startMinus) return true;
            if(!d_config.Features.OmitTag)
            {
                error = "omitted tag minimization not allowed";
                return false;
            }
            cursor.Next();
            out.HasOmit = true;
            out.StartOmissible = startO;
            const bool endO = cursor.IsName(U"O");
            const bool endMinus = cursor.IsGroup(DelimiterRole::MINUS);
            if(!endO && !endMinus)
            {
                error = "expected end-tag minimization";
                return false;
            }
            cursor.Next();
            out.EndOmissible = endO;
            return true;
        }

        Occurrence ParseOccurrence(DeclCursor& cursor)
        {
            if(cursor.AcceptGroup(DelimiterRole::OPT)) return Occurrence::Opt;
            if(cursor.AcceptGroup(DelimiterRole::REP)) return Occurrence::Rep;
            if(cursor.AcceptGroup(DelimiterRole::PLUS)) return Occurrence::Plus;
            return Occurrence::None;
        }

        bool ParseContentToken(DeclCursor& cursor, ModelNode& node, std::string& error)
        {
            if(cursor.IsGroup(DelimiterRole::GRPO))
            {
                ++d_groupDepth;
                if(d_groupDepth > d_config.Quantities.Get(Quantity::GRPLVL))
                {
                    error = "content model group nesting exceeds GRPLVL";
                    return false;
                }
                if(++d_groupCount > d_config.Quantities.Get(Quantity::GRPCNT))
                {
                    error = "content model exceeds GRPCNT";
                    return false;
                }
                node.Kind = ModelNode::Kind::Group;
                cursor.Next();
                for(;;)
                {
                    ModelNode child;
                    if(!ParseContentToken(cursor, child, error)) return false;
                    node.Children.push_back(std::move(child));
                    if(cursor.IsGroup(DelimiterRole::GRPC)) break;
                    if(cursor.IsGroup(DelimiterRole::SEQ)) node.Conn = Connector::Seq;
                    else if(cursor.IsGroup(DelimiterRole::AND)) node.Conn = Connector::And;
                    else if(cursor.IsGroup(DelimiterRole::OR)) node.Conn = Connector::Or;
                    else
                    {
                        error = "expected connector in content model group";
                        return false;
                    }
                    cursor.Next();
                }
                cursor.AcceptGroup(DelimiterRole::GRPC);
                node.Occ = ParseOccurrence(cursor);
                --d_groupDepth;
                return true;
            }
            if(cursor.IsGroup(DelimiterRole::RNI))
            {
                cursor.Next();
                const DeclParam* pcdata = cursor.AcceptNameToken();
                if(pcdata == nullptr || pcdata->Text != U"PCDATA")
                {
                    error = "expected #PCDATA";
                    return false;
                }
                node.Kind = ModelNode::Kind::Pcdata;
                node.Occ = ParseOccurrence(cursor);
                return true;
            }
            if(cursor.IsGroup(DelimiterRole::DSO))
            {
                if(!d_config.Features.DataTag)
                {
                    error = "data tag group not allowed";
                    return false;
                }
                cursor.Next();
                const DeclParam* gi = cursor.AcceptNameToken();
                if(gi == nullptr)
                {
                    error = "expected generic identifier in data tag group";
                    return false;
                }
                node.Kind = ModelNode::Kind::DataTag;
                node.Name = gi->Text;
                if(!cursor.AcceptGroup(DelimiterRole::SEQ))
                {
                    error = "expected sequence in data tag group";
                    return false;
                }
                if(cursor.IsGroup(DelimiterRole::GRPO))
                {
                    cursor.Next();
                    for(;;)
                    {
                        const std::u32string* tmpl = cursor.AcceptLiteral();
                        if(tmpl == nullptr)
                        {
                            error = "expected data tag template";
                            return false;
                        }
                        node.Templates.push_back(*tmpl);
                        if(cursor.IsGroup(DelimiterRole::GRPC)) break;
                        if(!cursor.AcceptGroup(DelimiterRole::OR))
                        {
                            error = "expected or in data tag template group";
                            return false;
                        }
                    }
                    cursor.AcceptGroup(DelimiterRole::GRPC);
                }
                else
                {
                    const std::u32string* tmpl = cursor.AcceptLiteral();
                    if(tmpl == nullptr)
                    {
                        error = "expected data tag template";
                        return false;
                    }
                    node.Templates.push_back(*tmpl);
                }
                if(cursor.AcceptGroup(DelimiterRole::SEQ))
                {
                    const std::u32string* padding = cursor.AcceptLiteral();
                    if(padding == nullptr)
                    {
                        error = "expected data tag padding template";
                        return false;
                    }
                    node.Padding = *padding;
                }
                if(!cursor.AcceptGroup(DelimiterRole::DSC))
                {
                    error = "expected data tag group close";
                    return false;
                }
                node.Occ = ParseOccurrence(cursor);
                return true;
            }
            const DeclParam* name = cursor.AcceptNameToken();
            if(name == nullptr)
            {
                error = "expected content token";
                return false;
            }
            node.Kind = ModelNode::Kind::Element;
            node.Name = name->Text;
            node.Occ = ParseOccurrence(cursor);
            return true;
        }

        bool ParseContent(DeclCursor& cursor, ElementDecl& out, std::string& error)
        {
            if(cursor.IsName(U"CDATA"))
            {
                cursor.Next();
                out.Content = ElementDecl::DeclContent::CData;
                return true;
            }
            if(cursor.IsName(U"RCDATA"))
            {
                cursor.Next();
                out.Content = ElementDecl::DeclContent::RcData;
                return true;
            }
            if(cursor.IsName(U"EMPTY"))
            {
                cursor.Next();
                out.Content = ElementDecl::DeclContent::Empty;
                return true;
            }
            if(cursor.IsName(U"ANY"))
            {
                cursor.Next();
                out.Any = true;
                return true;
            }
            d_groupDepth = 0;
            d_groupCount = 0;
            if(!ParseContentToken(cursor, out.Model, error)) return false;
            return true;
        }

        bool ParseExceptions(DeclCursor& cursor, ElementDecl& out, std::string& error)
        {
            const std::int32_t nameCap = d_config.Capacities.Get(Capacity::EXNMCAP);
            if(cursor.IsGroup(DelimiterRole::MINUS))
            {
                cursor.Next();
                if(!ParseNameGroup(cursor, out.Exclusions, error)) return false;
                out.HasExclusions = true;
                if(static_cast<std::int32_t>(out.Exclusions.Names.size()) > nameCap)
                {
                    error = "exclusions exceed EXNMCAP";
                    return false;
                }
            }
            if(cursor.IsGroup(DelimiterRole::PLUS))
            {
                cursor.Next();
                if(!ParseNameGroup(cursor, out.Inclusions, error)) return false;
                out.HasInclusions = true;
                if(static_cast<std::int32_t>(out.Inclusions.Names.size()) > nameCap)
                {
                    error = "inclusions exceed EXNMCAP";
                    return false;
                }
            }
            return true;
        }

        const ConcreteSyntax& d_config;
        std::size_t d_groupDepth{ 0 };
        std::size_t d_groupCount{ 0 };
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_ELEMENTDECL
