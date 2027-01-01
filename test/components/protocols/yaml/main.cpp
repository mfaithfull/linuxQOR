// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/components/protocols/yaml/main.md

//YAML parsing example
//YAML equivalent of the JSON test app at test/components/formats/json: runs
//every yaml_*.yaml fixture in test/data through the
//FileConnector -> UnicodeTextFilter -> ParserSink pipeline and checks each
//against its conformance expectation (status, document count, root type,
//tag/anchor probes, %YAML version). The parser emits one DocumentNode per
//document; the reader reports them all in stream order and the probe
//columns check the LAST document. The yaml_gap_* names are early probe
//fixtures kept as regression coverage; they are now expected to parse like
//the rest.

#include "src/configuration/configuration.h"
#include <string>
#include <cstddef>
#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdio>

#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/framework/app/application/builder.h"
#include "src/framework/app/role/role.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "src/components/io/pipeline/connectors/fileconnector/fileconnector.h"
#include "src/components/protocols/yaml/model/document.h"
#include "src/components/protocols/yaml/model/sequence.h"
#include "src/components/protocols/yaml/model/mapping.h"
#include "src/components/protocols/yaml/model/pair.h"
#include "src/platform/platform.h"
#include "yamlreader.h"

qor_pp_module_requires(ICurrentThread);
qor_pp_module_requires(IFileSystem);
qor_pp_module_requires(LogAggregatorService)

constexpr const char* appName = "YAML Read";
constexpr const char* logTag = "yamlread";

using namespace qor;
using namespace qor::log;
using namespace qor::io;
using namespace qor::io::filesystem;
using namespace qor::io::components;
using namespace qor::components;

qor_pp_implement_module(appName)

void SetupLogging(DefaultLogHandler& logHandler, LogAggregatorService::ref logAggregator)
{
    connect(
        logHandler, logHandler.GetForwardSignal(),
        logAggregator(qor_shared).Receiver(), &LogReceiver::ReceiveLog,
        ConnectionKind::QueuedConnection);

    auto fileSystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();
    auto logPath = fileSystem(qor_shared).ApplicationLogPath() / logTag;

    //Configure the log aggregator to write to the file system and to standard output
    logAggregator(qor_shared).Receiver().WriteToFileSystem(logPath, logTag);
    logAggregator(qor_shared).Receiver().WriteToStandardOutput(false);
}

struct YamlFixture
{
    const char* m_file;
    const char* m_feature;
    //Conformance expectation (grammar fixtures): "parse" or "error" for the
    //document status, and the expected root type ("-" = not asserted). The
    //original 40 rows keep parse behavior via these defaults.
    const char* m_status{ "parse" };
    const char* m_root{ "-" };
    //Tag probes (D8): the resolved tag of the root node and of the first
    //collection child (first sequence element, or first pair value for a
    //mapping root). "-" = not asserted, "" = expect no tag. Probes apply
    //to the LAST document in the stream.
    const char* m_tag{ "-" };
    const char* m_childTag{ "-" };
    //Anchor probes (model::yaml::Value::GetAnchor): same node positions for
    //the anchor name. "-" = not asserted, "" = expect no anchor.
    const char* m_anchor{ "-" };
    const char* m_childAnchor{ "-" };
    //%YAML version probe (model::yaml::Value::HasYamlVersion/GetYamlMajor/
    //GetYamlMinor on the last document's root node): "-" = not asserted,
    //"none" = that document declared no %YAML version, otherwise the
    //expected "major.minor" as declared by that document's own directive
    //(a tolerated 1.x minor carries a warning).
    const char* m_version{ "none" };
    //Document count the parser must export as DocumentNodes ("-" = not
    //asserted): every parsed stream emits one node per document, so most
    //fixtures expect the single-document default.
    const char* m_docs{ "1" };
};

//Every yaml_*.yaml in test/data, grouped by the grammar area they probe.
constexpr YamlFixture fixtures[] = {
    //Flow-style core: expected to parse
    { "yaml_empty_mapping.yaml",     "flow mapping, empty" },
    { "yaml_empty_sequence.yaml",    "flow sequence, empty" },
    { "yaml_mapping_one.yaml",       "flow mapping, one double-quoted pair" },
    { "yaml_mapping_multi.yaml",     "flow mapping, multiple pairs" },
    { "yaml_mapping_scalars.yaml",   "flow mapping, true/false/null values" },
    { "yaml_nested.yaml",            "nested flow mapping and sequence" },
    { "yaml_sequence_scalars.yaml",  "flow sequence, true/false/null" },
    { "yaml_sequence_strings.yaml",  "flow sequence, double-quoted strings" },
    { "yaml_string_plain.yaml",      "double-quoted scalar at document root" },
    { "yaml_string_utf8.yaml",       "double-quoted scalar, non-ASCII UTF-8" },
    { "yaml_string_ws.yaml",         "double-quoted scalar containing spaces" },
    { "yaml_value_true.yaml",        "bare true at document root" },
    { "yaml_value_false.yaml",       "bare false at document root" },
    { "yaml_value_null.yaml",        "bare null at document root" },
    //Plain numbers: core-schema integer/float resolution at root and in
    //flow collections
    { "yaml_number_int.yaml",        "plain integer at document root" },
    { "yaml_number_decimal.yaml",    "plain decimal at document root" },
    { "yaml_number_exp.yaml",        "plain exponent notation at document root" },
    { "yaml_number_signed.yaml",     "signed integer at document root" },
    { "yaml_number_signed_exp.yaml", "signed exponent at document root" },
    { "yaml_number_sequence.yaml",   "plain numbers in a flow sequence" },
    { "yaml_number_mapping.yaml",    "plain numbers in a flow mapping" },
    { "yaml_number_nested.yaml",     "plain numbers nested in flow collections" },
    //Early gap probes (kept as regression coverage): once-unimplemented
    //grammar, now parsed
    { "yaml_gap_block_mapping.yaml",   "block mapping (key: value)" },
    { "yaml_gap_block_sequence.yaml",  "block sequence (- item)" },
    { "yaml_gap_comment.yaml",         "# comment" },
    { "yaml_gap_multidoc.yaml",        "--- / ... document boundaries" },
    { "yaml_gap_plain_scalar.yaml",    "plain (unquoted) scalar at document root" },
    { "yaml_gap_plain_value.yaml",     "plain scalar as a flow mapping value" },
    { "yaml_gap_plain_key.yaml",       "plain scalar as a flow mapping key" },
    { "yaml_gap_single_quote.yaml",    "single-quoted scalar" },
    { "yaml_gap_escape.yaml",          "escape sequence in a double-quoted scalar" },
    { "yaml_gap_empty_value.yaml",     "empty value in a flow mapping" },
    { "yaml_gap_anchor.yaml",          "anchor (&name)" },
    { "yaml_gap_alias.yaml",           "alias (*name)" },
    { "yaml_gap_tag.yaml",             "tag (!!str)" },
    { "yaml_gap_folded.yaml",          "folded block scalar (>)" },
    { "yaml_gap_literal.yaml",         "literal block scalar (|)" },
    { "yaml_gap_number_flow.yaml",     "plain numbers in a flow sequence (gap fixture)" },
    { "yaml_gap_number_int.yaml",      "plain integer at document root (gap fixture)" },
    { "yaml_gap_number_mapping.yaml",  "plain numbers in a flow mapping (gap fixture)" },
    //Grammar conformance fixtures (D12), by production cluster.
    //Indent/line-break cluster (LandGrammarFoundation / indent item):
    { "yaml_g_indent_map_blank.yaml",  "l-empty and line prefixes in a block mapping", "parse", "mapping" },
    { "yaml_g_indent_seq_blank.yaml",  "l-empty between block sequence entries", "parse", "sequence" },
    { "yaml_g_indent_nested.yaml",     "s-indent(n+1) nesting chain", "parse", "mapping" },
    { "yaml_g_indent_blank_tail.yaml", "trailing blank line at BLOCK-OUT", "parse", "-" },
    { "yaml_g_indent_flow_breaks.yaml","s-flow-line-prefix / s-flow-folded in flow", "parse", "sequence" },
    { "yaml_g_indent_empty_doc.yaml",  "document of blank lines only", "parse", "null" },
    { "yaml_g_indent_tab.yaml",        "tab used for indentation (reject)", "error", "-" },
    //Separator/comment cluster (LandGrammarFoundation / separator item):
    { "yaml_g_sep_inline.yaml",        "c-nb-comment-text after s-separate-in-line", "parse", "mapping" },
    { "yaml_g_sep_line.yaml",          "s-l-comments between block entries", "parse", "mapping" },
    { "yaml_g_sep_blank.yaml",         "blank line carrying trailing s-white", "parse", "mapping" },
    { "yaml_g_sep_eof_comment.yaml",   "comment line at EOS (b-comment empty match)", "parse", "mapping" },
    { "yaml_g_sep_hash_value.yaml",    "# without s-separate stays plain-scalar text", "parse", "mapping" },
    //Directive cluster (LandGrammarFoundation / directives item):
    { "yaml_g_dir_yaml_ok.yaml",       "%YAML 1.2 accepted", "parse", "mapping", "-", "-", "-", "-", "1.2" },
    { "yaml_g_dir_yaml_11.yaml",       "%YAML 1.1 accepted with warning", "parse", "mapping", "-", "-", "-", "-", "1.1" },
    { "yaml_g_dir_yaml_120.yaml",      "%YAML 1.20 accepted with warning", "parse", "mapping", "-", "-", "-", "-", "1.20" },
    { "yaml_g_dir_yaml_20.yaml",       "%YAML 2.0 major version != 1 (reject)", "error", "-" },
    { "yaml_g_dir_yaml_bad.yaml",      "%YAML 1.x malformed version falls back to reserved", "parse", "mapping" },
    { "yaml_g_dir_yaml_bare.yaml",     "%YAML name without version falls back to reserved", "parse", "mapping" },
    { "yaml_g_dir_tag.yaml",           "%TAG handle+prefix shorthand", "parse", "sequence" },
    { "yaml_g_dir_reserved.yaml",      "reserved %FOO directive passes", "parse", "mapping" },
    //Tag-handle/prefix cluster (LandGrammarFoundation / tag item):
    { "yaml_g_tag_primary.yaml",       "primary '!' handle with local prefix", "parse", "mapping" },
    { "yaml_g_tag_secondary.yaml",     "'!!' secondary handle shorthand", "parse", "sequence" },
    { "yaml_g_tag_named.yaml",         "named !word! handle", "parse", "mapping" },
    { "yaml_g_tag_global_prefix.yaml", "global ns-tag-char prefix in %TAG", "parse", "mapping" },
    { "yaml_g_tag_dup.yaml",           "duplicate %TAG handle (reject)", "error", "-" },
    //Property/anchor cluster (LandGrammarFoundation / properties item):
    { "yaml_g_prop_anchor.yaml",       "anchor plus alias", "parse", "mapping" },
    { "yaml_g_prop_verbatim.yaml",     "verbatim !<uri> tag", "parse", "mapping" },
    //URI-escape validation (review 3.5 regression):
    { "yaml_g_tag_verbatim_esc.yaml",  "verbatim !<%20> legal escape", "parse", "mapping" },
    { "yaml_g_tag_verbatim_badesc.yaml","verbatim !<%zz> bad escape (reject)", "error", "-" },
    { "yaml_g_tag_shorthand_badesc.yaml","shorthand suffix stops at bare '%' (reject)", "error", "-" },
    { "yaml_g_dir_tagprefix_badesc.yaml","%TAG prefix with bad escape falls to reserved", "parse", "mapping" },
    { "yaml_g_dir_tagprefix_firstchar.yaml","%TAG prefix first char must be ns-tag-char (reserved)", "parse", "mapping" },
    { "yaml_g_prop_nonspecific.yaml",  "non-specific '!' tag", "parse", "mapping" },
    { "yaml_g_prop_tag_anchor.yaml",   "tag-then-anchor property order", "parse", "sequence" },
    { "yaml_g_prop_bad_anchor.yaml",   "empty anchor name before flow indicator (reject)", "error", "-" },
    //Collection property probes: the tag/anchor in front of a collection
    //must land on the collection node, not be stolen by its first child.
    { "yaml_g_prop_flowseq_tag.yaml",    "'!!seq' tag on a flow sequence node", "parse", "sequence", "tag:yaml.org,2002:seq", "" },
    { "yaml_g_prop_flowmap_tag.yaml",    "'!!map' tag on a flow mapping node", "parse", "mapping", "tag:yaml.org,2002:map", "-" },
    { "yaml_g_prop_nested_coll_tag.yaml","tagged/anchored flow mapping as a flow sequence entry", "parse", "sequence", "", "tag:yaml.org,2002:map" },
    { "yaml_g_prop_flowseq_empty_tag.yaml","'!!seq &x' tag and anchor on an empty flow sequence", "parse", "sequence", "tag:yaml.org,2002:seq", "-" },
    //Properties-only line in front of a block node (block-node chain and
    //the document bare-document branch): the property lands on the node
    //the following line starts; mapping-pair value slots carry their own
    //tag/anchor (AttachCompleted MapPair copy).
    { "yaml_g_prop_doc_map_tag.yaml",    "'--- !!map' then a block mapping", "parse", "mapping", "tag:yaml.org,2002:map" },
    { "yaml_g_prop_doc_seq_tag.yaml",    "'--- !!seq' then a block sequence", "parse", "sequence", "tag:yaml.org,2002:seq" },
    { "yaml_g_prop_doc_anchor.yaml",     "'--- &root' then a block sequence", "parse", "sequence", "-", "-", "root" },
    { "yaml_g_prop_bmap_value_tag.yaml", "'k: !!str 1' tag on a pair value", "parse", "mapping", "", "tag:yaml.org,2002:str" },
    { "yaml_g_prop_bmap_value_anchor.yaml","'k: &x 1' anchor on a pair value", "parse", "mapping", "-", "-", "", "x" },
    { "yaml_g_prop_bmap_value_seq.yaml", "'k: !!seq' then a block sequence value", "parse", "mapping", "", "tag:yaml.org,2002:seq" },
    { "yaml_g_prop_bseq_entry_map.yaml", "'- !!map' then a block mapping entry", "parse", "sequence", "", "tag:yaml.org,2002:map" },
    { "yaml_g_prop_bmap_explkey_seq.yaml","'? !!seq' explicit key then a block sequence", "parse", "mapping" },
    { "yaml_g_prop_crossline.yaml",      "tag and anchor separated across a line break (review 3.2)", "parse", "mapping", "-", "-", "-", "b" },
    { "yaml_g_alias_anchorcolon.yaml",   "alias name runs through ':' like the anchor (review 3.3)", "parse", "mapping", "-", "-", "-", "a:b" },
    //Double-quoted scalar cluster (LandFlowGrammar / double-quoted item):
    { "yaml_g_dq_escapes.yaml",        "c-double-quoted full escape table", "parse", "string" },
    { "yaml_g_dq_hex.yaml",            "ns-esc-8/16/32-bit hex escapes", "parse", "string" },
    { "yaml_g_dq_folded.yaml",         "s-double-break folding across lines", "parse", "string" },
    { "yaml_g_dq_escaped_break.yaml",  "s-double-escaped line continuation", "parse", "string" },
    { "yaml_g_dq_in_seq.yaml",         "double-quoted strings in a flow sequence", "parse", "sequence" },
    { "yaml_g_dq_empty.yaml",          "empty c-double-quoted scalar", "parse", "string" },
    { "yaml_g_dq_unclosed.yaml",       "unclosed double quote at EOS (reject)", "error", "-" },
    { "yaml_g_dq_bad_escape.yaml",     "unknown escape character (reject)", "error", "-" },
    //Single-quoted scalar cluster (LandFlowGrammar / single-quoted item):
    { "yaml_g_sq_doubling.yaml",       "c-quoted-quote doubled single quote", "parse", "string" },
    { "yaml_g_sq_folded.yaml",         "s-single-next-line folding across lines", "parse", "string" },
    { "yaml_g_sq_spaces.yaml",         "single-quoted leading/trailing spaces kept", "parse", "string" },
    { "yaml_g_sq_backslash.yaml",      "single-quoted backslash is ordinary text", "parse", "string" },
    { "yaml_g_sq_in_seq.yaml",         "single-quoted strings in a flow sequence", "parse", "sequence" },
    { "yaml_g_sq_empty.yaml",          "empty c-single-quoted scalar", "parse", "string" },
    { "yaml_g_sq_unclosed.yaml",       "unclosed single quote at EOS (reject)", "error", "-" },
    //Plain scalar cluster (LandFlowGrammar / plain item):
    { "yaml_g_plain_root.yaml",        "plain scalar at document root", "parse", "string" },
    { "yaml_g_plain_flow.yaml",        "plain scalars in a flow sequence (ns-plain-safe-in)", "parse", "sequence" },
    { "yaml_g_plain_flow_map.yaml",    "plain scalars in a flow mapping", "parse", "mapping" },
    { "yaml_g_plain_term_colon.yaml",  "plain scalar terminated by ': ' (ns-plain-char colon rule)", "parse", "mapping" },
    { "yaml_g_plain_hash_text.yaml",   "'#' with no preceding space stays plain text (lookbehind)", "parse", "mapping" },
    { "yaml_g_plain_folded.yaml",      "s-ns-plain-next-line folding across lines", "parse", "mapping" },
    { "yaml_g_plain_number.yaml",      "plain integer core-schema resolution", "parse", "-" },
    { "yaml_g_plain_bool.yaml",        "plain true core-schema resolution", "parse", "-" },
    { "yaml_g_plain_reserved.yaml",    "reserved '@' starting a plain scalar (reject)", "error", "-" },
    { "yaml_g_plain_double_colon.yaml","mapping value carrying a ': ' (reject)", "error", "-" },
    //Flow sequence/content cluster (LandFlowGrammar / alias-sequence item):
    { "yaml_g_seq_empty.yaml",         "empty flow sequence []", "parse", "sequence" },
    { "yaml_g_seq_json.yaml",          "JSON-style scalars in a flow sequence", "parse", "sequence" },
    { "yaml_g_seq_nested.yaml",        "nested flow sequences (JSON-style)", "parse", "sequence" },
    { "yaml_g_seq_alias.yaml",         "anchor plus alias entry resolving to same node", "parse", "sequence" },
    { "yaml_g_seq_unterminated.yaml",  "unterminated [ at EOS (reject)", "error", "-" },
    { "yaml_g_seq_unknown_anchor.yaml","alias to unknown anchor (reject)", "error", "-" },
    //Flow mapping cluster (LandFlowGrammar / flow-mapping item):
    { "yaml_g_fmap_implicit.yaml",     "implicit entry: plain key, separate value", "parse", "mapping" },
    { "yaml_g_fmap_json.yaml",         "JSON key entry with quoted keys", "parse", "mapping" },
    { "yaml_g_fmap_explicit.yaml",     "explicit '? k : v' entry", "parse", "mapping" },
    { "yaml_g_fmap_empty_key.yaml",    "empty-key entry ': v'", "parse", "mapping" },
    { "yaml_g_fmap_adjacent.yaml",     "adjacent-value JSON colon without space", "parse", "mapping" },
    { "yaml_g_fmap_missing_colon.yaml","JSON key entry without ':' (reject)", "error", "-" },
    { "yaml_g_fmap_unterminated.yaml", "unterminated { at EOS (reject)", "error", "-" },
    //Flow pair cluster (LandFlowGrammar / flow-pair item):
    { "yaml_g_pair_implicit.yaml",       "implicit pair 'a: b' in a flow sequence", "parse", "sequence" },
    { "yaml_g_pair_explicit.yaml",       "explicit '? [a,b] : v' pair with collection key", "parse", "sequence" },
    { "yaml_g_pair_empty_key.yaml",      "empty-key pair ': v'", "parse", "sequence" },
    { "yaml_g_pair_json_key.yaml",       "JSON quoted key pair with spaced colon", "parse", "sequence" },
    { "yaml_g_pair_adjacent.yaml",       "adjacent-value pair '\"k\":v' no space", "parse", "sequence" },
    { "yaml_g_pair_coll_key.yaml",       "flow collection as implicit pair key '[a,b]: v'", "parse", "sequence" },
    { "yaml_g_pair_two_pairs.yaml",      "two pairs in one entry (reject)", "error", "-" },
    { "yaml_g_pair_key_line.yaml",       "line break inside an implicit key (reject)", "error", "-" },
    //Block scalar header/chomping cluster (LandBlockGrammar / header item):
    { "yaml_g_hdr_clip.yaml",          "c-b-block-header both indicators absent (CLIP)", "parse", "mapping" },
    { "yaml_g_hdr_strip.yaml",         "'-' chomping indicator (STRIP)", "parse", "mapping" },
    { "yaml_g_hdr_keep.yaml",          "'+' chomping indicator (KEEP) across a blank line", "parse", "mapping" },
    { "yaml_g_hdr_indent.yaml",        "c-indentation-indicator digit", "parse", "mapping" },
    { "yaml_g_hdr_indent_chomp.yaml",  "indent digit then chomp indicator", "parse", "mapping" },
    { "yaml_g_hdr_chomp_indent.yaml",  "chomp indicator then indent digit (alt order)", "parse", "mapping" },
    { "yaml_g_hdr_root_literal.yaml",  "literal block scalar at document root", "parse", "string" },
    { "yaml_g_hdr_keep_empty.yaml",    "KEEP with empty content keeps blank lines", "parse", "mapping" },
    { "yaml_g_hdr_double_chomp.yaml",  "second chomping indicator char (reject)", "error", "-" },
    { "yaml_g_hdr_double_indent.yaml", "second indentation digit (reject)", "error", "-" },
    { "yaml_g_hdr_tab_block.yaml",     "tab-indented block scalar line (reject)", "error", "-" },
    //Literal/folded block scalar content cluster (LandBlockGrammar / content item):
    { "yaml_g_lit_clip.yaml",          "l-nb-literal-text join + CLIP chomping", "parse", "mapping" },
    { "yaml_g_lit_strip.yaml",         "STRIP drops the final break", "parse", "mapping" },
    { "yaml_g_lit_keep.yaml",          "KEEP keeps every trailing break (l-keep-empty)", "parse", "mapping" },
    { "yaml_g_lit_explicit.yaml",      "explicit indentation indicator digit", "parse", "mapping" },
    { "yaml_g_lit_more.yaml",          "more-indented literal lines kept verbatim", "parse", "mapping" },
    { "yaml_g_lit_blank_runs.yaml",    "blank line runs inside literal content", "parse", "mapping" },
    { "yaml_g_lit_header_comment.yaml","trailing comment on the header line", "parse", "mapping" },
    { "yaml_g_lit_empty.yaml",         "empty literal content", "parse", "mapping" },
    { "yaml_g_lit_tab.yaml",           "tab-indented literal line (reject)", "error", "-" },
    { "yaml_g_fold_basic.yaml",        "single break folds to one space", "parse", "mapping" },
    { "yaml_g_fold_blanks.yaml",       "blank line run folds to line feeds", "parse", "mapping" },
    { "yaml_g_fold_more.yaml",         "spaced (more-indented) lines keep breaks", "parse", "mapping" },
    { "yaml_g_fold_keep.yaml",         "KEEP keeps folded trailing breaks", "parse", "mapping" },
    { "yaml_g_fold_strip.yaml",        "STRIP drops folded final break", "parse", "mapping" },
    { "yaml_g_fold_explicit.yaml",     "folded with indentation indicator", "parse", "mapping" },
    { "yaml_g_fold_header_comment.yaml","trailing comment on the folded header", "parse", "mapping" },
    { "yaml_g_fold_empty.yaml",        "empty folded content", "parse", "mapping" },
    { "yaml_g_fold_tab.yaml",          "tab-indented folded line (reject)", "error", "-" },
    //Block collection entry cluster (LandBlockGrammar / collection item):
    { "yaml_g_bseq_basic.yaml",          "c-l-block-seq-entry plain entries", "parse", "sequence" },
    { "yaml_g_bseq_nested.yaml",         "nested/compact sequence inside a block sequence", "parse", "mapping" },
    { "yaml_g_bseq_bad_indent.yaml",     "deeper block sequence entry folds into the entry scalar", "parse", "mapping" },
    { "yaml_g_bseq_tab.yaml",            "tab-indented block sequence entry (reject)", "error", "-" },
    { "yaml_g_bmap_basic.yaml",          "ns-l-block-map-implicit-entry basics", "parse", "mapping" },
    { "yaml_g_bmap_explicit.yaml",       "c-l-block-map-explicit-entry '? k' / ': v' lines", "parse", "mapping" },
    { "yaml_g_bmap_explicit_novalue.yaml","explicit key with no value line", "parse", "mapping" },
    { "yaml_g_bmap_explicit_collkey.yaml","flow sequence as an explicit block key", "parse", "mapping" },
    { "yaml_g_bmap_empty_value.yaml",    "implicit entries with empty values", "parse", "mapping" },
    { "yaml_g_compact_seq.yaml",         "ns-l-compact-sequence at the key column", "parse", "mapping" },
    { "yaml_g_compact_map.yaml",         "ns-l-compact-mapping inside sequence entries", "parse", "sequence" },
    { "yaml_g_compact_seqvalue.yaml",    "compact sequence as compact mapping value", "parse", "sequence" },
    //PeekKeyColon probe cluster (env line-scan vs the grammar's key/colon
    //productions: quoted keys with escaped quotes/colons, '#' comment
    //starts mid-peek, flow-depth colon handling):
    { "yaml_g_pkcol_quoted_escapes.yaml","quoted block keys with escaped quotes/backslashes and colons", "parse", "mapping" },
    { "yaml_g_pkcol_comment_scalar.yaml","bare scalar followed by '# comment:' run (no key colon)", "parse", "string" },
    { "yaml_g_pkcol_comment_after_key.yaml","colon-bearing trailing comment on a real entry", "parse", "mapping" },
    { "yaml_g_pkcol_flow_key.yaml",      "flow sequence/mapping as implicit block map key", "parse", "mapping" },
    { "yaml_g_pkcol_url_scalar.yaml",    "':' not space-followed stays plain scalar text", "parse", "string" },
    { "yaml_g_pkcol_flow_comment.yaml",  "colon-bearing comment inside a multi-line flow value", "parse", "mapping" },
    { "yaml_g_pkcol_flow_key_break.yaml","line break inside an implicit flow key at block root (reject)", "error", "-" },
    { "yaml_g_pkcol_question_plain.yaml","'?content' plain implicit key (ns-plain-first '?' lookahead)", "parse", "mapping" },
    //Document stream cluster (LandDocumentLayer / stream fixtures):
    { "yaml_g_doc_stream_single.yaml",   "single-document stream, no markers", "parse", "mapping" },
    { "yaml_g_doc_stream_two.yaml",      "two-document '---' stream, both nodes emitted", "parse", "mapping", "-", "-", "-", "-", "-", "2" },
    { "yaml_g_doc_stream_three.yaml",    "three-document stream, all nodes emitted", "parse", "mapping", "-", "-", "-", "-", "-", "3" },
    { "yaml_g_doc_stream_enddots.yaml",  "stream ending after '...' suffix", "parse", "mapping" },
    { "yaml_g_doc_anchor_scope.yaml",    "anchor from document 1 is out of scope in document 2 (reject)", "error", "-" },
    { "yaml_g_doc_anchor_reshadow.yaml", "same anchor name redefined inside document 2", "parse", "sequence", "-", "-", "-", "-", "-", "2" },
    { "yaml_g_doc_tag_scope.yaml",       "tag handle from document 1 is out of scope in document 2 (reject)", "error", "-" },
    { "yaml_g_doc_tag_reshadow.yaml",    "same %TAG handle redeclared for document 2", "parse", "sequence", "-", "-", "-", "-", "-", "2" },
    { "yaml_g_doc_version_scope.yaml",   "%YAML directive scope per document", "parse", "mapping", "-", "-", "-", "-", "1.2", "2" },
    //Document marker cluster (LandDocumentLayer / marker fixtures):
    { "yaml_g_doc_marker_dash.yaml",     "valid '---' directives-end marker", "parse", "string" },
    { "yaml_g_doc_marker_four.yaml",     "'----' folds as a plain scalar start", "parse", "string" },
    { "yaml_g_doc_marker_dots.yaml",     "valid '...' document-end between docs", "parse", "mapping", "-", "-", "-", "-", "-", "2" },
    //Document prefix/suffix cluster (LandDocumentLayer / affix fixtures):
    { "yaml_g_doc_affix_bom.yaml",       "leading BOM accepted at stream start", "parse", "mapping" },
    { "yaml_g_doc_affix_blank.yaml",     "blank/comment lines before '---'", "parse", "mapping" },
    { "yaml_g_doc_affix_tail.yaml",      "trailing comment/break lines after content", "parse", "mapping" },
    //Bare document cluster (LandDocumentLayer / bare fixtures):
    { "yaml_g_doc_bare_scalar.yaml",     "bare plain scalar document", "parse", "string" },
    { "yaml_g_doc_bare_flowseq.yaml",    "bare flow sequence document", "parse", "sequence" },
    { "yaml_g_doc_bare_flowmap.yaml",    "bare flow mapping document", "parse", "mapping" },
    //Explicit document cluster (LandDocumentLayer / explicit fixtures):
    { "yaml_g_doc_explicit_content.yaml","'---' followed by a content document", "parse", "mapping" },
    { "yaml_g_doc_explicit_empty.yaml",  "empty explicit document '---' then '...'", "parse", "null" },
    //Directive document cluster (LandDocumentLayer / directive-document fixtures):
    { "yaml_g_doc_dirdoc_yaml.yaml",     "'%YAML 1.2' + '---' + content", "parse", "mapping", "-", "-", "-", "-", "1.2" },
    { "yaml_g_doc_dirdoc_tag.yaml",      "'%TAG' directive document with shorthand tag", "parse", "sequence" },
    { "yaml_g_doc_dirdoc_nocloser.yaml", "directives without '---' (reject)", "error", "-" },
    { "yaml_g_doc_dirdoc_eof.yaml",      "directives then EOS, no document (reject)", "error", "-" },
    //s-l-comments after directives (review 3.1 regression):
    { "yaml_g_doc_dirdoc_comment.yaml",  "comment line after '%YAML' before '---'", "parse", "mapping", "-", "-", "-", "-", "1.2" },
    { "yaml_g_doc_dirdoc_between.yaml",  "blank/comment lines between directives", "parse", "sequence", "-", "tag:example.com,2000:foo", "-", "-", "1.2" },
    //reserved-directive fallback (review 3.4/3.7 regression):
    { "yaml_g_dir_reserved_yaml.yaml",   "'%YAML foo' falls back to reserved", "parse", "mapping" },
    { "yaml_g_dir_reserved_tag.yaml",    "'%TAG !x' falls back to reserved", "parse", "mapping" },
    { "yaml_g_dir_reserved_name.yaml",   "unknown directive name is reserved", "parse", "mapping" },
    { "yaml_g_dir_reserved_nobreak.yaml","reserved directive with no line break (reject)", "error", "-" },
    //c-forbidden cluster (LandDocumentLayer / forbidden fixture):
    { "yaml_g_doc_forbidden_bom.yaml",   "BOM inside the stream after a document (reject)", "error", "-" },
};

const char* TypeName(const qor::protocols::model::yaml::ValueType& type)
{
    switch(type)
    {
    case qor::protocols::model::yaml::ValueType::_null:    return "null";
    case qor::protocols::model::yaml::ValueType::_true:    return "true";
    case qor::protocols::model::yaml::ValueType::_false:   return "false";
    case qor::protocols::model::yaml::ValueType::number:   return "number";
    case qor::protocols::model::yaml::ValueType::string:   return "string";
    case qor::protocols::model::yaml::ValueType::sequence: return "sequence";
    case qor::protocols::model::yaml::ValueType::mapping:  return "mapping";
    default:                                               return "unknown";
    }
}

int main(const int argc, const char** argv, char** /*env*/)
{
    ThePlatform(qor_shared)->AddSubsystem<FileSystem>();
    qor_pp_fcontext;
    DefaultLogHandler logHandler(log::Level::Informative);

    return AppBuilder().Build(appName)(qor_unlocked).SetRole<app::Role>(
        [&logHandler](ref_of<app::IRole>::type role)
        {
            role->AddFeature<thread::ThreadPool>(
                [](ref_of<thread::ThreadPool>::type threadPool)
                {
                    threadPool->SetThreadCount(2);
                    CurrentThread::GetCurrent().SetName("Main");
                }
            );

            role->AddFeature<LogAggregatorService>(
                [&logHandler](LogAggregatorService::ref logAggregator)->void
                {
                    SetupLogging(logHandler, logAggregator);
                }
            );
        }
    ).Run(
        [&logHandler]()->int
        {
            qor_pp_fcontext;

            Path testsPath = ResolveTestDataDir("../../../../../../test/data");

            struct FailedFixture
            {
                const YamlFixture* m_fixture;
                const char* m_reason;
            };
            std::vector<FailedFixture> failures;

            std::cout << "YAML parser coverage run: " << std::size(fixtures) << " fixtures from test/data" << std::endl;
            std::cout << std::left;

            for(const auto& fixture : fixtures)
            {
                //TryParse resets the reader's sink, so the parser's error
                //latch never carries over between fixtures.
                YAMLDocumentReader reader;
                auto result = reader.TryParse(Index(testsPath, fixture.m_file));

                const bool wantParse = std::string(fixture.m_status) != "error";
                const bool gotParse = result.m_status == YAMLDocumentReader::Status::parsed;

                const char* status = "";
                const char* reason = "";
                std::string detail;
                std::string rootName;
                std::string rootTag;
                std::string childTag;
                std::string rootAnchor;
                std::string childAnchor;
                std::string rootVersion;

                if(result.m_status == YAMLDocumentReader::Status::no_data)
                {
                    //A missing file never matches any expectation.
                    status = "FAIL";
                    reason = "no data pumped (file missing or unreadable)";
                }
                else
                {
                    if(gotParse)
                    {
                        //Probe the LAST document: the original fixtures'
                        //root/tag/anchor/version expectations were written
                        //against the parser's former last-node behavior.
                        auto model = result.m_docs.back();
                        detail = "docs=" + std::to_string(result.m_docs.size());
                        auto root = model->GetRoot();
                        rootName = TypeName(root->GetType());
                        detail += std::string(" root=") + rootName;
                        rootTag = root->GetTag();
                        rootAnchor = root->GetAnchor();
                        rootVersion = model->HasYamlVersion()
                            ? std::to_string(model->GetYamlMajor()) + "." + std::to_string(model->GetYamlMinor())
                            : "none";
                        qor::protocols::model::yaml::ValueModel& rootModel = *root->GetValue();
                        if(qor::protocols::model::yaml::Sequence* seq = dynamic_cast<qor::protocols::model::yaml::Sequence*>(&rootModel))
                        {
                            if(!seq->m_values.empty())
                            {
                                childTag = seq->m_values.front()->GetTag();
                                childAnchor = seq->m_values.front()->GetAnchor();
                            }
                        }
                        else if(qor::protocols::model::yaml::Mapping* map = dynamic_cast<qor::protocols::model::yaml::Mapping*>(&rootModel))
                        {
                            if(!map->m_pairs.empty() && map->m_pairs.front()->m_value.IsNotNull())
                            {
                                childTag = map->m_pairs.front()->m_value->GetTag();
                                childAnchor = map->m_pairs.front()->m_value->GetAnchor();
                            }
                        }
                        if(!rootTag.empty())
                        {
                            detail += " tag=" + rootTag;
                        }
                        if(!childTag.empty())
                        {
                            detail += " childTag=" + childTag;
                        }
                        if(!rootAnchor.empty())
                        {
                            detail += " anchor=" + rootAnchor;
                        }
                        if(!childAnchor.empty())
                        {
                            detail += " childAnchor=" + childAnchor;
                        }
                        if(model->HasYamlVersion())
                        {
                            detail += " yaml=" + rootVersion;
                        }
                    }
                    if(gotParse != wantParse)
                    {
                        status = "FAIL";
                        reason = wantParse
                            ? "document not parsed (expected parse)"
                            : "document parsed but expected error";
                    }
                    else if(gotParse && fixture.m_root[0] != '-' && rootName != fixture.m_root)
                    {
                        status = "FAIL";
                        reason = "root type mismatch";
                        detail = std::string("root=") + rootName + " expected root=" + fixture.m_root;
                    }
                    else if(gotParse && fixture.m_tag[0] != '-' && rootTag != fixture.m_tag)
                    {
                        status = "FAIL";
                        reason = "root tag mismatch";
                        detail = "tag=" + rootTag + " expected tag=" + fixture.m_tag;
                    }
                    else if(gotParse && fixture.m_childTag[0] != '-' && childTag != fixture.m_childTag)
                    {
                        status = "FAIL";
                        reason = "first child tag mismatch";
                        detail = "childTag=" + childTag + " expected childTag=" + fixture.m_childTag;
                    }
                    else if(gotParse && fixture.m_anchor[0] != '-' && rootAnchor != fixture.m_anchor)
                    {
                        status = "FAIL";
                        reason = "root anchor mismatch";
                        detail = "anchor=" + rootAnchor + " expected anchor=" + fixture.m_anchor;
                    }
                    else if(gotParse && fixture.m_childAnchor[0] != '-' && childAnchor != fixture.m_childAnchor)
                    {
                        status = "FAIL";
                        reason = "first child anchor mismatch";
                        detail = "childAnchor=" + childAnchor + " expected childAnchor=" + fixture.m_childAnchor;
                    }
                    else if(gotParse && fixture.m_version[0] != '-' && rootVersion != fixture.m_version)
                    {
                        status = "FAIL";
                        reason = "document %YAML version mismatch";
                        detail = "yaml=" + rootVersion + " expected yaml=" + fixture.m_version;
                    }
                    else if(gotParse && fixture.m_docs[0] != '-'
                        && std::to_string(result.m_docs.size()) != fixture.m_docs)
                    {
                        status = "FAIL";
                        reason = "document count mismatch";
                        detail = "docs=" + std::to_string(result.m_docs.size()) + " expected docs=" + fixture.m_docs;
                    }
                    else
                    {
                        status = "PASS";
                    }
                }

                std::cout << "  " << std::setw(4) << status << "  "
                          << std::setw(32) << fixture.m_file
                          << "  " << fixture.m_feature;
                if(!detail.empty())
                {
                    std::cout << " [" << detail << "]";
                }
                std::cout << std::endl;

                if(std::string(status) == "FAIL")
                {
                    failures.push_back({ &fixture, reason });
                }
            }

            std::cout << std::endl
                      << "Covered: " << (std::size(fixtures) - failures.size())
                      << "/" << std::size(fixtures) << std::endl;
            std::cout << "Not matching expectation:" << std::endl;
            for(const auto& failure : failures)
            {
                std::cout << "  " << std::setw(32) << failure.m_fixture->m_file
                          << "  " << failure.m_fixture->m_feature
                          << "  (" << failure.m_reason << ")" << std::endl;
            }

            //Every fixture carries an explicit conformance expectation;
            //any mismatch is a failure of the run (json-test convention).
            return failures.empty() ? EXIT_SUCCESS : EXIT_FAILURE;
        });
}
