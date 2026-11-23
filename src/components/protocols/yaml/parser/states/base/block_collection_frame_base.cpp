// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "block_collection_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

int BlockCollectionFrameBase::FrameLineProbe(YamlEnv& e, size_t n, size_t& spaces)
{
    const int doc = e.AtDocMarker();
    if(doc < 0)
    {
        return -1;
    }
    if(doc == 1)
    {
        return 0;
    }
    const int scan = ScanIndent(e, spaces);
    if(scan < 0)
    {
        return -1;
    }
    if(scan == 0)
    {
        return 0;   //EOS closes the frame
    }
    const size_t col = e.PeekColumn(spaces);
    if(col == n)
    {
        return 1;
    }
    if(col < n)
    {
        return 0;   //shallower: close unconsumed for the parent (D1)
    }
    return 2;   //deeper: the caller latches (D7)
}

}}} //qor::protocols::yaml
