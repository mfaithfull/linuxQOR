// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "char_run_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

size_t CharRunProbeBase::RunLenAt(YamlEnv& e, size_t off, bool (*pred)(uint32_t))
{
    size_t k = 0;
    for(;;)
    {
        e.Ensure(off + k + 1);
        if(e.ViewSize() < off + k + 1)
        {
            return e.AtEnd() ? k : SIZE_MAX;
        }
        if(!pred(e.At(off + k)))
        {
            return k;
        }
        ++k;
    }
}

size_t CharRunProbeBase::WsRunLen(YamlEnv& e)
{
    size_t k = 0;
    for(;;)
    {
        e.Ensure(k + 1);
        if(e.ViewSize() < k + 1)
        {
            return e.AtEnd() ? k : SIZE_MAX;
        }
        if(!charclass::s_white(e.At(k)))
        {
            return k;
        }
        ++k;
    }
}

}}} //qor::protocols::yaml
