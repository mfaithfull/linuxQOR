// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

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

namespace qor { namespace protocols { namespace yaml {

    //Scoped Warning flyer handler: the %YAML directive productions issue
    //qor::warning for a 1.x minor other than 2 (YAML 1.2 section 6.8.1).
    //Left unresolved the flyer chain escalates Warning -> Continuable ->
    //Serious -> throw and latches the parse, which is not the contract:
    //a tolerated version must still produce a document. Constructed in a
    //narrow scope around the warning() call (directives.cpp) it logs the
    //warning through the log system and resolves it. It must NOT live in
    //a member of the long-lived parse states: ParserSink::Reset recreates
    //the root state (new handler pushed before the old one is released)
    //and Flyer::Pop clears whatever entry sits at the handler's GUID, so
    //an out-of-order pop deletes the live entry and the flyer lookup
    //fails from then on.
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

    //Shared parse environment handed by reference to every streaming yaml state.
    //It owns the wrap-safe bounded lookahead view over the code point buffer (so
    //states never see ring-wrap truncation), tracks column/line for indentation
    //decisions, holds the model assembly slots (where a completed node value is
    //attached), and ports the model construction and scalar resolution logic of
    //the buffered scanner. Items pulled into the view are NOT consumed until
    //Commit() says so, which is what replaces the scanner's p=save rewinds: the
    //scanner only ever backtracked over whitespace, so lookahead decisions here
    //just decline to commit.
    class qor_pp_module_interface(QOR_YAML) YamlEnv
    {
    public:

        YamlEnv();

        void Init(pipeline::BufferContext<uint32_t>* context);
        pipeline::BufferContext<uint32_t>* Context() const { return m_context; }

        //---- stream primitives ----

        //Grow the lookahead view to at least count items. False means the ring
        //cannot supply any more right now; the view still holds everything
        //pulled so far. Check AtEnd() to tell EOS from a mere starved ring.
        bool Ensure(size_t count);
        uint32_t At(size_t n) const;      //view item n, 0 past the end
        size_t ViewSize() const { return m_view.size(); }
        bool AtEnd() const;               //no further item can arrive (ring dry + EOS)
        bool IsEOS() const;
        void Commit(size_t n);            //consume n items from the view front
        size_t ConsumedTotal() const { return m_consumedTotal; }

        //---- position-independent lookahead (no consumption) ----
        //n is an offset from the current position. Callers must Ensure() far
        //enough first; these report what the view holds.

        size_t PeekColumn(size_t n) const;    //column reached after committing items [0,n)
        //return 1 yes, 0 no, -1 more data needed (not EOS)
        int PeekDocMarker(size_t n);
        int PeekDashSpace(size_t n);
        int PeekKeyColon(size_t n);           //line opens a map entry: '?' shape, or ':' + space/EOL/end
                                              //from n with quotes/flow spans skipped; a comment start
                                              //(# after white/EOL, no flow open) ends the line
        //b-break as one unit at view offset n: 2 for CRLF, 1 for a lone CR or
        //LF, 0 when the item at n is not a break, -1 when more data is needed
        //to decide (check AtEnd() to tell EOS from a starved ring).
        int BreakLenAt(size_t n);

        //---- whitespace helpers (consume as far as data allows) ----

        void ConsumeInlineWS();           //spaces/tabs, trailing comment to EOL
        void ConsumeEol();                //one line break (CRLF as one)
        void DiscardLine();               //everything through the next EOL
        void SkipBlankLines();            //blank/comment lines, stops at content
                                          //or end; sets LineIndent at content
        void ConsumeFlowWS();             //inline WS + EOLs + comments, across lines
        size_t ConsumeBlanksInline();     //spaces/tabs only, returns count eaten

        size_t Column() const { return m_column; }
        size_t Line() const { return m_line; }
        size_t LineIndent() const { return m_lineIndent; }
        void SetLineIndent(size_t indent) { m_lineIndent = indent; }

        //---- structural tests (from the current position) ----
        //return 1 yes, 0 no, -1 more data needed

        int AtDocMarker() { return PeekDocMarker(0); }
        int AtDashSpace() { return PeekDashSpace(0); }
        bool AtCommentStart() const;      //'#' preceded by space/EOL/start

        //---- model construction ----

        ref_of<model::yaml::Value>::type MakeValue() const;
        ref_of<model::yaml::Value>::type MakeNull() const;
        ref_of<model::yaml::Value>::type MakeBool(bool b) const;
        ref_of<model::yaml::Value>::type MakeString(const std::string& text) const;
        ref_of<model::yaml::Value>::type MakeNumber(double d) const;
        ref_of<model::yaml::Value>::type Wrap(const ref_of<model::yaml::Mapping>::type& m) const;
        ref_of<model::yaml::Value>::type Wrap(const ref_of<model::yaml::Sequence>::type& seq) const;
        ref_of<model::yaml::Value>::type ResolveScalar(const std::string& text, const std::string& tag) const;

        static void AppendUTF8(std::string& out, uint32_t cp);
        static bool IsSpace(uint32_t c) { return c == ' ' || c == '\t'; }
        static bool IsEol(uint32_t c) { return c == '\n' || c == '\r'; }
        static bool IsHexDigit(uint32_t c);
        static uint32_t HexValue(uint32_t c);

        //---- node attachment ----
        //A state that pushes a child which will produce a node for one of its
        //containers pushes a slot naming that container first; the child (or
        //its own subtree) calls AttachCompleted, which attaches to the slot on
        //top of the stack without popping it, so sibling items can attach to
        //the same slot repeatedly. The state that pushed the slot pops it when
        //the child has completed. Frames attach their own wrap to the slot
        //their parent pushed, and never pop it themselves.

        struct Pending
        {
            enum EKind
            {
                None,
                RootDoc,
                MapPair,
                SeqItem
            };
            EKind m_kind{None};
            ref_of<model::yaml::Pair>::type m_pair;
            ref_of<model::yaml::Sequence>::type m_seq;
        };
        void PushSlot(const Pending& slot) { m_slots.push_back(slot); }
        void PopSlot() { if(!m_slots.empty()) { m_slots.pop_back(); } }
        void AttachCompleted(const ref_of<model::yaml::Value>::type& v);
        void RegisterAnchor(const ref_of<model::yaml::Value>::type& v);
        //Null ref when the anchor name is unknown (alias error path).
        ref_of<model::yaml::Value>::type LookupAnchor(const std::string& name) const;

        //---- incremental token readers over the view ----
        //Return false when more data is needed mid-token; re-call to continue.

        enum ENameStop { TagStop, AnchorStop, AliasStop };
        bool ReadNameToken(std::string& name, ENameStop stops); //up to ws/EOL/flow delimiters
        bool ReadProperties();                                   //into m_props
        bool ReadAlias(ref_of<model::yaml::Value>::type& out);   //'*' + name

        //---- cross-state frames ----
        //The mutable slots shared between productions, grouped by the
        //cluster that writes them and the cluster that consumes them. The
        //grouping keeps the cross-state contract visible per cluster: stale
        //data can still leak only inside its own frame, and the per-document
        //state has a single reset point.

        //Node properties pending on the next completed node: written by the
        //property productions (parser/states/tagprops.{h,cpp}) and
        //ReadProperties(); applied and cleared by AttachCompleted /
        //RegisterAnchor. Collection node states stash the pair in their own
        //m_pending* members while their children attach, then restore it.
        struct PendingProperties
        {
            std::string m_tag;
            std::string m_anchor;
        };

        //Version-directive storage: filled by the %YAML directive
        //productions under the 1.x-with-warning policy (parser/states/
        //directives.{h,cpp}); the root value state stamps it onto the
        //document root of the object model (states/value.cpp). Reset
        //per document (parser/states/document/stream/l_yaml_stream.cpp).
        struct YamlVersion
        {
            size_t m_major{0};
            size_t m_minor{0};
            bool m_seen{false};
            void Reset() { m_major = 0; m_minor = 0; m_seen = false; }
        };

        //Block scalar header results (c-b-block-header, parser/states/
        //blocks/scalar/header/): the c-indentation-indicator digit (0 = no
        //indicator, auto-detect the content indent from the first content
        //line) and the c-chomping-indicator mode (-1 STRIP, 0 CLIP, +1
        //KEEP), alongside the parent indentation recorded by the header
        //state. Read by the block-scalar content state and by every
        //collection state that opens a block scalar.
        struct BlockScalarHeader
        {
            size_t m_parentIndent{0};
            size_t m_explicitDigit{0};
            int m_chomp{0};
        };

        //Names scoped to the current document: anchors registered by
        //RegisterAnchor and resolved by LookupAnchor, and the %TAG
        //directive handle -> prefix map (D8) filled by AddTagHandle and
        //consulted by shorthand-tag resolution. Reset per document; the
        //scope/re-shadow fixtures depend on this boundary.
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
        //The node of the last completed document (RootDoc AttachCompleted);
        //l-yaml-stream reads it at each document completion and emits one
        //DocumentNode per document onto the parser's node stack (the
        //emission helper is parser/nodes/document.h). m_docCount counts the
        //emitted documents: the root value state (states/value.cpp) uses
        //it to add the null-document fallback only for a document-less
        //stream. Both are stream-scoped: deliberately NOT part of the
        //per-document reset.
        ref_of<model::yaml::Value>::type m_lastDoc;
        size_t m_docCount{0};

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

        pipeline::BufferContext<uint32_t>* m_context{nullptr};
        std::deque<uint32_t> m_view;
        std::vector<Pending> m_slots;
        size_t m_column{0};
        size_t m_line{0};
        size_t m_lineIndent{0};
        size_t m_consumedTotal{0};
        bool m_ringStarved{false};   //last Ensure() found the pipeline dry
        uint32_t m_lastCommitted{0};
        bool m_aliasStarted{false};
        std::string m_aliasName;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_ENV
