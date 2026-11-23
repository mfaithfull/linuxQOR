// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "tag_handle_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int TagHandleProbeBase::TagHandleAt(YamlEnv& e, size_t off, size_t& len, int& kind)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return -1;
    }
    if(!charclass::c_tag(e.At(off)))
    {
        return 0;
    }
    const size_t w = RunLenAt(e, off + 1, charclass::ns_word_char);
    if(w == SIZE_MAX)
    {
        return -1;
    }
    if(w >= 1)
    {
        e.Ensure(off + w + 2);
        if(e.ViewSize() < off + w + 2)
        {
            if(!e.AtEnd())
            {
                return -1;
            }
            len = 1;      //no closing '!': named fails, primary matches
            kind = 2;
            return 1;
        }
        if(charclass::c_tag(e.At(off + 1 + w)))
        {
            len = w + 2;
            kind = 0;
            return 1;
        }
        len = 1;
        kind = 2;
        return 1;
    }
    e.Ensure(off + 2);
    if(e.ViewSize() < off + 2)
    {
        if(!e.AtEnd())
        {
            return -1;
        }
        len = 1;
        kind = 2;
        return 1;
    }
    if(charclass::c_tag(e.At(off + 1)))
    {
        len = 2;
        kind = 1;
        return 1;
    }
    len = 1;
    kind = 2;
    return 1;
}

}}} //qor::protocols::yaml
