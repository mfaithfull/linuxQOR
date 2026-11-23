// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "blank_line_probe_base.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int BlankLineProbeBase::ConsumeBlankLines(YamlEnv& e, size_t n, EContext ctx, size_t& blanks)
{
    size_t scan = 0;
    for(;;)
    {
        e.Ensure(scan + 1);
        if(e.ViewSize() < scan + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(scan);
        if(charclass::s_space(c))
        {
            ++scan;
            continue;
        }
        if(charclass::s_tab(c))
        {
            if((ctx == EContext::FLOW_OUT || ctx == EContext::FLOW_IN) && scan >= n)
            {
                ++scan;
                continue;
            }
            return 0;
        }
        int brk = 0;
        if(charclass::b_line_feed(c))
        {
            brk = 1;
        }
        else if(charclass::b_carriage_return(c))
        {
            e.Ensure(scan + 2);
            if(e.ViewSize() < scan + 2)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                brk = 1;
            }
            else
            {
                brk = e.At(scan + 1) == 0x0A ? 2 : 1;
            }
        }
        else
        {
            return 0;
        }
        e.Commit(scan + static_cast<size_t>(brk));
        ++blanks;
        return 1;
    }
}

}}} //qor::protocols::yaml
