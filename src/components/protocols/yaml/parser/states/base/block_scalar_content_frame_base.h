// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/block_scalar_content_frame_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SCALAR_CONTENT_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SCALAR_CONTENT_FRAME_BASE

#include <string>

#include "../../env.h"
#include "../blocks/scalar/header/echomp.h"
#include "block_blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the shared l-literal-content and
    //l-folded-content auto-detect probe, chomp mode read, and string
    //finalization (SplitBlockScalarStates).
    class qor_pp_module_interface(QOR_YAML) BlockScalarContentFrameBase : public BlockBlankLineProbeBase
    {
    protected:
        BlockScalarContentFrameBase() = default;
        ~BlockScalarContentFrameBase() = default;

        //Content-group probe: scan the leading blank lines and, when no
        //explicit digit was recorded, auto-detect the content indent from
        //the first line holding a non-white code point (deeper than the
        //parent indent). Returns that first line's offset and updates n;
        //-1 = more data, -2 = the text group is absent.
        static int ScanContentStart(YamlEnv& e, size_t& n, size_t off);

        //The chomp mode the header recorded on the env.
        static EChomp ChompMode(YamlEnv& e);

        //Attaches the finished string node through the env's pending
        //property onto the open container (the container is not popped).
        static void FinalizeStringNode(YamlEnv& e, std::string& text, model::yaml::ScalarStyle style);

    private:
        static int DetectLineAt(YamlEnv& e, size_t off);
        static int SpaceRunAt(YamlEnv& e, size_t off);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SCALAR_CONTENT_FRAME_BASE
