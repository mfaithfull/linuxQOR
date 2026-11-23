// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "separate_start_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//1 = an s-separate(n,ctx) starts at the view front: inline s-white, or in
//the non-key contexts a line-crossing start (a b-non-content break or a
//valid comment start). In the BLOCK_KEY / FLOW_KEY contexts s-separate(n,c)
//is s-separate-in-line, so only inline white qualifies. Peek-only; EOS is
//not a separator start (the caller's close check decides).
int SeparateStartProbeBase::StartsSeparate(YamlEnv& e, EContext ctx)
{
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        return 0;
    }
    const uint32_t c = e.At(0);
    if(charclass::s_white(c))
    {
        return 1;
    }
    if(ctx == EContext::BLOCK_KEY || ctx == EContext::FLOW_KEY)
    {
        return 0;   //s-separate(key,c) is s-separate-in-line: white only
    }
    if(charclass::b_non_content(c))
    {
        return 1;
    }
    if(e.AtCommentStart())
    {
        return 1;
    }
    return 0;
}

}}} //qor::protocols::yaml
