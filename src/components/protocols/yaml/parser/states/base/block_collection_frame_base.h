// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_COLLECTION_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_COLLECTION_FRAME_BASE

#include "../../env.h"
#include "block_shape_probe_base.h"
#include "property_stash_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base for the block sequence and mapping frame classes:
    //the shared frame-open stash and the sibling-loop column compare and
    //close conditions over the line-shape probes (D1/D7).
    class qor_pp_module_interface(QOR_YAML) BlockCollectionFrameBase : public PropertyStashBase, public BlockShapeProbeBase
    {
    protected:
        BlockCollectionFrameBase() = default;
        ~BlockCollectionFrameBase() = default;

        //Classify the content line at the view front against the pinned
        //entry column n: -1 = more data, 0 = close the frame (document
        //marker, EOS, or a line at a column below n), 1 = a line at
        //exactly n, 2 = a line deeper than n (the caller latches).
        static int FrameLineProbe(YamlEnv& e, size_t n, size_t& spaces);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_COLLECTION_FRAME_BASE
