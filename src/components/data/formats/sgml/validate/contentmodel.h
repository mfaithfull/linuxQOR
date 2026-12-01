// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/validate/contentmodel.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_VALIDATE_CONTENTMODEL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_VALIDATE_CONTENTMODEL

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/dtd/dtdmodel.h"

namespace qor { namespace data { namespace sgml {

    inline bool NameGroupContains(const NameGroup& group, const std::u32string& name)
    {
        for(const std::u32string& entry : group.Names)
        {
            if(entry == name) return true;
        }
        return false;
    }

    class ContentModelMatcher
    {
    public:
        explicit ContentModelMatcher(const ModelNode& root) : d_src(root)
        {
            Build(d_src, d_root);
        }

        bool CanAccept(const std::u32string& gi) const { return NodeCanAccept(d_root, false, gi); }
        bool CanAcceptText() const { return NodeCanAccept(d_root, true, std::u32string()); }
        bool Accept(const std::u32string& gi) { return NodeAccept(d_root, false, gi); }
        bool AcceptText() { return NodeAccept(d_root, true, std::u32string()); }
        bool CanFinish() const { return NodeCanFinish(d_root); }

        bool RequiredElement(std::u32string& out) const
        {
            if(NodeCanFinish(d_root)) return false;
            std::vector<std::u32string> names;
            CollectAcceptable(d_root, names);
            for(std::size_t i = 0; i < names.size(); ++i)
            {
                for(std::size_t j = i + 1; j < names.size(); ++j)
                {
                    if(names[i] == names[j]) names.erase(names.begin() + j);
                }
            }
            if(names.size() != 1) return false;
            out = names[0];
            return true;
        }

    private:
        struct State
        {
            const ModelNode* Src{ nullptr };
            std::vector<State> Kids;
            std::size_t Pos{ 0 };
            std::vector<char> Alive;
            bool Consumed{ false };
            std::size_t Cycles{ 0 };
        };

        static void Build(const ModelNode& src, State& st)
        {
            st.Src = &src;
            st.Pos = 0;
            st.Consumed = false;
            st.Cycles = 0;
            st.Kids.clear();
            st.Alive.clear();
            for(const ModelNode& child : src.Children)
            {
                st.Kids.emplace_back();
                Build(child, st.Kids.back());
                st.Alive.push_back(1);
            }
        }

        static bool LeafCanAccept(const State& st, bool text, const std::u32string& gi)
        {
            if(st.Src->Kind == ModelNode::Kind::Pcdata)
            {
                if(!text) return false;
            }
            else if(st.Src->Kind == ModelNode::Kind::Element)
            {
                if(text || st.Src->Name != gi) return false;
            }
            else
            {
                return false;
            }
            switch(st.Src->Occ)
            {
            case Occurrence::None:
            case Occurrence::Opt:
                return !st.Consumed;
            default:
                return true;
            }
        }

        static bool LeafCanFinish(const State& st)
        {
            if(st.Src->Kind == ModelNode::Kind::Pcdata) return true;
            switch(st.Src->Occ)
            {
            case Occurrence::Opt:
            case Occurrence::Rep:
                return true;
            default:
                return st.Consumed;
            }
        }

        static bool GroupCanFinishBase(const State& st)
        {
            switch(st.Src->Conn)
            {
            case Connector::Seq:
                for(std::size_t i = st.Pos; i < st.Kids.size(); ++i)
                {
                    if(!NodeCanFinish(st.Kids[i])) return false;
                }
                return true;
            case Connector::Or:
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i] && NodeCanFinish(st.Kids[i])) return true;
                }
                return false;
            case Connector::And:
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i] && !NodeCanFinish(st.Kids[i])) return false;
                }
                return true;
            }
            return false;
        }

        static bool NodeCanAccept(const State& st, bool text, const std::u32string& gi)
        {
            if(st.Src->Kind == ModelNode::Kind::Pcdata || st.Src->Kind == ModelNode::Kind::Element)
            {
                return LeafCanAccept(st, text, gi);
            }
            if(st.Src->Kind == ModelNode::Kind::DataTag) return false;
            switch(st.Src->Conn)
            {
            case Connector::Seq:
                for(std::size_t i = st.Pos; i < st.Kids.size(); ++i)
                {
                    if(NodeCanAccept(st.Kids[i], text, gi)) return true;
                    if(!NodeCanFinish(st.Kids[i])) return false;
                }
                return false;
            case Connector::Or:
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i] && NodeCanAccept(st.Kids[i], text, gi)) return true;
                }
                return false;
            case Connector::And:
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i] && !NodeCanFinish(st.Kids[i]) && NodeCanAccept(st.Kids[i], text, gi)) return true;
                }
                return false;
            }
            return false;
        }

        static bool NodeCanFinish(const State& st)
        {
            if(st.Src->Kind == ModelNode::Kind::Pcdata || st.Src->Kind == ModelNode::Kind::Element)
            {
                return LeafCanFinish(st);
            }
            switch(st.Src->Occ)
            {
            case Occurrence::Opt:
            case Occurrence::Rep:
                return true;
            case Occurrence::Plus:
                return st.Cycles > 0;
            default:
                break;
            }
            return GroupCanFinishBase(st);
        }

        static bool NodeAccept(State& st, bool text, const std::u32string& gi)
        {
            if(st.Src->Kind == ModelNode::Kind::Pcdata || st.Src->Kind == ModelNode::Kind::Element)
            {
                if(!LeafCanAccept(st, text, gi)) return false;
                st.Consumed = true;
                return true;
            }
            if(st.Src->Kind == ModelNode::Kind::DataTag) return false;
            if(AcceptGroup(st, text, gi))
            {
                if(st.Src->Occ != Occurrence::None && GroupCanFinishBase(st)) ++st.Cycles;
                return true;
            }
            const bool canCycle = GroupCanFinishBase(st);
            const bool mayRestart = st.Src->Occ == Occurrence::Opt || st.Src->Occ == Occurrence::Rep ||
                (st.Src->Occ == Occurrence::Plus && st.Cycles > 0);
            if(canCycle && mayRestart)
            {
                Build(*st.Src, st);
                ++st.Cycles;
                if(AcceptGroup(st, text, gi))
                {
                    if(GroupCanFinishBase(st)) ++st.Cycles;
                    return true;
                }
            }
            return false;
        }

        static bool AcceptGroup(State& st, bool text, const std::u32string& gi)
        {
            switch(st.Src->Conn)
            {
            case Connector::Seq:
                for(std::size_t i = st.Pos; i < st.Kids.size(); ++i)
                {
                    if(NodeAccept(st.Kids[i], text, gi))
                    {
                        st.Pos = i;
                        return true;
                    }
                    if(!NodeCanFinish(st.Kids[i])) return false;
                }
                return false;
            case Connector::Or:
            {
                std::vector<char> can(st.Kids.size(), 0);
                bool any = false;
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i] && NodeCanAccept(st.Kids[i], text, gi))
                    {
                        can[i] = 1;
                        any = true;
                    }
                }
                if(!any) return false;
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(!st.Alive[i]) continue;
                    if(can[i]) NodeAccept(st.Kids[i], text, gi);
                    else st.Alive[i] = 0;
                }
                return true;
            }
            case Connector::And:
            {
                bool advanced = false;
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(!st.Alive[i] || NodeCanFinish(st.Kids[i])) continue;
                    if(NodeCanAccept(st.Kids[i], text, gi))
                    {
                        NodeAccept(st.Kids[i], text, gi);
                        advanced = true;
                    }
                }
                return advanced;
            }
            }
            return false;
        }

        static void CollectAcceptable(const State& st, std::vector<std::u32string>& names)
        {
            if(st.Src->Kind == ModelNode::Kind::Element)
            {
                if(LeafCanAccept(st, false, st.Src->Name)) names.push_back(st.Src->Name);
                return;
            }
            if(st.Src->Kind != ModelNode::Kind::Group) return;
            switch(st.Src->Conn)
            {
            case Connector::Seq:
                for(std::size_t i = st.Pos; i < st.Kids.size(); ++i)
                {
                    CollectAcceptable(st.Kids[i], names);
                    if(!NodeCanFinish(st.Kids[i])) return;
                }
                break;
            case Connector::Or:
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i]) CollectAcceptable(st.Kids[i], names);
                }
                break;
            case Connector::And:
                for(std::size_t i = 0; i < st.Kids.size(); ++i)
                {
                    if(st.Alive[i] && !NodeCanFinish(st.Kids[i])) CollectAcceptable(st.Kids[i], names);
                }
                break;
            }
        }

        ModelNode d_src;
        State d_root;
    };

    class DeclMatcher
    {
    public:
        explicit DeclMatcher(const ElementDecl& decl) : d_decl(decl)
        {
            if(decl.Content == ElementDecl::DeclContent::Model && !decl.Any)
            {
                d_model = std::make_unique<ContentModelMatcher>(decl.Model);
            }
        }

        bool CanAccept(const std::u32string& gi) const
        {
            if(d_decl.Any) return true;
            switch(d_decl.Content)
            {
            case ElementDecl::DeclContent::Empty:
            case ElementDecl::DeclContent::CData:
            case ElementDecl::DeclContent::RcData:
                return false;
            default:
                break;
            }
            return d_model != nullptr && d_model->CanAccept(gi);
        }

        bool CanAcceptText() const
        {
            if(d_decl.Any) return true;
            switch(d_decl.Content)
            {
            case ElementDecl::DeclContent::Empty:
                return false;
            case ElementDecl::DeclContent::CData:
            case ElementDecl::DeclContent::RcData:
                return true;
            default:
                break;
            }
            return d_model != nullptr && d_model->CanAcceptText();
        }

        bool Accept(const std::u32string& gi)
        {
            if(d_decl.Any) return true;
            if(d_decl.Content != ElementDecl::DeclContent::Model) return false;
            return d_model != nullptr && d_model->Accept(gi);
        }

        bool AcceptText()
        {
            if(d_decl.Any) return true;
            if(d_decl.Content != ElementDecl::DeclContent::Model)
            {
                return d_decl.Content == ElementDecl::DeclContent::CData ||
                    d_decl.Content == ElementDecl::DeclContent::RcData;
            }
            return d_model != nullptr && d_model->AcceptText();
        }

        bool CanFinish() const
        {
            if(d_decl.Any) return true;
            if(d_decl.Content != ElementDecl::DeclContent::Model) return true;
            return d_model == nullptr || d_model->CanFinish();
        }

        bool RequiredElement(std::u32string& out) const
        {
            return d_model != nullptr && d_model->RequiredElement(out);
        }

    private:
        const ElementDecl& d_decl;
        std::unique_ptr<ContentModelMatcher> d_model;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_VALIDATE_CONTENTMODEL
