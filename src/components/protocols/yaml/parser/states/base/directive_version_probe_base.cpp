// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "directive_version_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

size_t DirectiveVersionProbeBase::DecValueAt(YamlEnv& e, size_t off, size_t len)
{
    size_t v = 0;
    for(size_t i = 0; i < len; ++i)
    {
        const uint32_t d = e.At(off + i) - 0x30;
        if(v > (SIZE_MAX - d) / 10)
        {
            return SIZE_MAX;
        }
        v = v * 10 + d;
    }
    return v;
}

int DirectiveVersionProbeBase::VersionAt(YamlEnv& e, size_t off, size_t& len, size_t& major, size_t& minor)
{
    const size_t maj = RunLenAt(e, off, charclass::ns_dec_digit);
    if(maj == SIZE_MAX)
    {
        return -1;
    }
    if(maj == 0)
    {
        return 0;
    }
    e.Ensure(off + maj + 1);
    if(e.ViewSize() < off + maj + 1)
    {
        return -1;
    }
    if(e.At(off + maj) != 0x2E)
    {
        return 0;
    }
    const size_t min = RunLenAt(e, off + maj + 1, charclass::ns_dec_digit);
    if(min == SIZE_MAX)
    {
        return -1;
    }
    if(min == 0)
    {
        return 0;
    }
    major = DecValueAt(e, off, maj);
    minor = DecValueAt(e, off + maj + 1, min);
    len = maj + 1 + min;
    return 1;
}

}}} //qor::protocols::yaml
