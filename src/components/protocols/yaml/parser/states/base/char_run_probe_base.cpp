// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/char_run_probe_base.md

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

size_t CharRunProbeBase::UriRunAt(YamlEnv& e, size_t off, bool (*pred)(uint32_t))
{
    size_t k = 0;
    for(;;)
    {
        e.Ensure(off + k + 1);
        if(e.ViewSize() < off + k + 1)
        {
            return e.AtEnd() ? k : SIZE_MAX;
        }
        const uint32_t c = e.At(off + k);
        if(!pred(c))
        {
            return k;
        }
        if(c == 0x25)   //'%' must carry a '%' ns-hex-digit{2} escape
        {
            e.Ensure(off + k + 3);
            if(e.ViewSize() < off + k + 3)
            {
                return e.AtEnd() ? k : SIZE_MAX;
            }
            if(!charclass::ns_hex_digit(e.At(off + k + 1)) ||
               !charclass::ns_hex_digit(e.At(off + k + 2)))
            {
                return k;   //bare '%': the run ends before it
            }
            k += 3;
            continue;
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

void CharRunProbeBase::ConsumeWhiteRun(YamlEnv& e)
{
    for(;;)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return;
        }
        if(!charclass::s_white(e.At(0)))
        {
            return;
        }
        e.Commit(1);
    }
}

}}} //qor::protocols::yaml
