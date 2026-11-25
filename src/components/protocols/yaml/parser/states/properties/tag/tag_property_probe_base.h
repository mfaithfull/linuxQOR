// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/properties/tag/tag_property_probe_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_TAG_PROPERTY_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_TAG_PROPERTY_PROBE_BASE

#include "../../base/tag_handle_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Folder base owning the tag property scanning and handle-table resolution
    //shared by the tag property classes (SplitDirectivesAndProp).
    class qor_pp_module_interface(QOR_YAML) TagPropertyProbeBase : public TagHandleProbeBase
    {
    protected:
        TagPropertyProbeBase() = default;
        ~TagPropertyProbeBase() = default;

        //c-ns-shorthand-tag peeked at view offset off: handle + ns-tag-char+
        //suffix, resolved through the env handle table. SIZE_MAX = more data
        //needed, 0 = no match (no suffix, or no handle), otherwise the total
        //length with the resolved tag in out. An unregistered named handle
        //throws.
        static size_t ShorthandTagAt(YamlEnv& e, size_t off, std::string& out);

        //c-ns-tag-property alternatives peeked at view offset off, tried in
        //grammar order (verbatim, shorthand, non-specific). SIZE_MAX = more
        //data, 0 = no tag at off, otherwise the total length with the resolved
        //tag in out. A verbatim tag ('!<') commits to that alternative: a
        //malformed URI or a missing '>' is a hard error.
        static size_t PeekTagAt(YamlEnv& e, size_t off, std::string& out);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_TAG_PROPERTY_PROBE_BASE
