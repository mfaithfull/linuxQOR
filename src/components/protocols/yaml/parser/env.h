// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/env.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_ENV
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_ENV

#include <cstdint>
#include <deque>
#include <map>
#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/polymorphic.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/data/pipeline/buffercontext.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"
#include "src/qor/flyers/log/important.h"
#include "../model/value.h"
#include "../model/mapping.h"
#include "../model/pair.h"
#include "../model/sequence.h"
#include "../model/container.h"
#include "../model/document.h"
#include "../model/stream.h"
#include "charclass.h"

namespace qor { namespace protocols { namespace yaml {

    //Scoped handler that resolves the Warning flyer the %YAML productions
    //raise for a tolerated 1.x minor, so the flyer chain does not latch.
    class qor_pp_module_interface(QOR_YAML) YamlWarningHandler : public IssueHandler<Warning>
    {
    public:
        YamlWarningHandler() = default;
        virtual ~YamlWarningHandler() = default;
        virtual bool Handle(const Warning& issue) override
        {
            log::important("yaml warning: {0}", issue.what().Content());
            return true;
        }
    };

    //Shared parse environment handed by reference to every streaming yaml
    //state: lookahead view, column tracking, open-container stack, scalar resolution.
    class qor_pp_module_interface(QOR_YAML) YamlEnv
    {
    public:

        YamlEnv();

        void Init(pipeline::BufferContext<uint32_t>* context);

        //---- stream primitives ----

        //Grow the view to at least count items; false means the ring cannot
        //supply more right now. AtEnd() tells EOS from a starved ring.
        bool Ensure(size_t count);
        uint32_t At(size_t n) const;      //view item n, 0 past the end
        size_t ViewSize() const { return m_view.size(); }
        bool AtEnd() const;               //no further item can arrive (ring dry + EOS)
        bool IsEOS() const;
        void Commit(size_t n);            //consume n items from the view front
        size_t ConsumedTotal() const { return m_consumedTotal; }

        //---- position-independent lookahead (no consumption) ----
        //n is an offset from the current position; Ensure() far enough first.

        size_t PeekColumn(size_t n) const;    //column reached after committing items [0,n)
        //return 1 yes, 0 no, -1 more data needed (not EOS)
        int PeekDocMarker(size_t n);
        int PeekDashSpace(size_t n);
        //Marker probe: the len code points of marker at n followed by
        //s-space, eol, or EOS. 1 yes, 0 no, -1 more data needed.
        int PeekMarkerAt(size_t n, const uint32_t* marker, size_t len);
        int PeekKeyColon(size_t n);           //'?' shape, or ':' + space/EOL/end, spans skipped
                                              //a comment start (# after white/EOL) ends the line
        //b-break as one unit at n: 2 CRLF, 1 lone CR/LF, 0 not a break,
        //-1 more data needed (AtEnd() tells EOS from a starved ring).
        int BreakLenAt(size_t n);

        //---- whitespace helpers (consume as far as data allows) ----

        void ConsumeInlineWS();           //spaces/tabs, trailing comment to EOL
        void ConsumeEol();                //one line break (CRLF as one)
        void DiscardLine();               //everything through the next EOL
        void SkipBlankLines();            //blank/comment lines, stops at content

        size_t Column() const { return m_column; }

        //---- structural tests (from the current position) ----
        //return 1 yes, 0 no, -1 more data needed

        int AtDocMarker() { return PeekDocMarker(0); }
        bool AtCommentStart() const;      //'#' preceded by space/EOL/start

        //---- model construction ----

        ref_of<model::yaml::Value>::type MakeValue() const;
        ref_of<model::yaml::Value>::type MakeNull(model::yaml::ScalarStyle style = model::yaml::ScalarStyle::plain) const;
        ref_of<model::yaml::Value>::type MakeBool(bool b, model::yaml::ScalarStyle style = model::yaml::ScalarStyle::plain) const;
        ref_of<model::yaml::Value>::type MakeString(const std::string& text, model::yaml::ScalarStyle style = model::yaml::ScalarStyle::plain) const;
        ref_of<model::yaml::Value>::type MakeNumber(double d, model::yaml::ScalarStyle style = model::yaml::ScalarStyle::plain) const;
        ref_of<model::yaml::Value>::type Wrap(const ref_of<model::yaml::Mapping>::type& m) const;
        ref_of<model::yaml::Value>::type Wrap(const ref_of<model::yaml::Sequence>::type& seq) const;
        ref_of<model::yaml::Value>::type ResolveScalar(const std::string& text, const std::string& tag, model::yaml::ScalarStyle style = model::yaml::ScalarStyle::plain) const;

        static void AppendUTF8(std::string& out, uint32_t cp);
        //Character tests delegate to charclass: one vocabulary, no re-table.
        static bool IsSpace(uint32_t c);
        static bool IsEol(uint32_t c);
        static bool IsHexDigit(uint32_t c);
        static uint32_t HexValue(uint32_t c);

        //---- node attachment ----
        //A state pushes the container that is currently open; completed
        //nodes attach to the innermost one.

        void PushOpen(const ref_of<model::yaml::Container>::type& container)
        {
            m_open.push_back(container);
        }
        ref_of<model::yaml::Container>::type PopOpen();
        void AttachCompleted(const ref_of<model::yaml::Value>::type& v);
        void RegisterAnchor(const ref_of<model::yaml::Value>::type& v);
        //Null ref when the anchor name is unknown (alias error path).
        ref_of<model::yaml::Value>::type LookupAnchor(const std::string& name) const;

        //---- incremental token readers over the view ----
        //Return false when more data is needed mid-token; re-call to continue.

        enum ENameStop { TagStop, AnchorStop };
        bool ReadNameToken(std::string& name, ENameStop stops); //up to ws/EOL/flow delimiters
        bool ReadAlias(ref_of<model::yaml::Value>::type& out);   //'*' + name

        //---- cross-state frames ----
        //Mutable state shared between productions, grouped by writer/consumer.

        //Node properties pending on the next completed node, applied by
        //AttachCompleted and RegisterAnchor.
        struct PendingProperties
        {
            std::string m_tag;
            std::string m_anchor;
        };

        //Version-directive storage stamped onto the document root and reset
        //per document.
        struct YamlVersion
        {
            size_t m_major{0};
            size_t m_minor{0};
            bool m_seen{false};
            void Reset() { m_major = 0; m_minor = 0; m_seen = false; }
        };

        //Block scalar header results: parent indent, explicit indent digit,
        //and chomping mode consumed by block-scalar content states.
        struct BlockScalarHeader
        {
            size_t m_parentIndent{0};
            size_t m_explicitDigit{0};
            int m_chomp{0};
        };

        //Document-scoped anchor and %TAG handle maps, reset at each document
        //boundary.
        struct DocumentScope
        {
            std::map<std::string, ref_of<model::yaml::Value>::type> m_anchors;
            std::map<std::string, std::string> m_tagHandles;
            void Reset() { m_anchors.clear(); m_tagHandles.clear(); }
        };

        PendingProperties m_props;
        YamlVersion m_version;
        BlockScalarHeader m_blockScalar;
        DocumentScope m_docScope;
        //Completed documents collected for the whole stream; stream-scoped,
        //not reset with the per-document scope.
        model::yaml::Stream m_stream;

        //Tag-handle storage: filled by the directive productions, consulted by
        //shorthand-tag resolution (D8).
        void AddTagHandle(const std::string& handle, const std::string& prefix)
        {
            m_docScope.m_tagHandles[handle] = prefix;
        }
        bool LookupTagHandle(const std::string& handle, std::string& prefix) const
        {
            auto it = m_docScope.m_tagHandles.find(handle);
            if(it == m_docScope.m_tagHandles.end())
            {
                return false;
            }
            prefix = it->second;
            return true;
        }

    private:

        void Advance(uint32_t cp);
        int PeekCommentStart(size_t n) const;
        int PeekQuotedStart(size_t n) const;

        pipeline::BufferContext<uint32_t>* m_context{nullptr};
        std::deque<uint32_t> m_view;
        std::vector<ref_of<model::yaml::Container>::type> m_open;
        size_t m_column{0};
        size_t m_consumedTotal{0};
        bool m_ringStarved{false};   //last Ensure() found the pipeline dry
        uint32_t m_lastCommitted{0};
        bool m_aliasStarted{false};
        std::string m_aliasName;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_ENV
