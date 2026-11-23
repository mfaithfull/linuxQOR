// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "document_marker_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

int DocumentMarkerProbeBase::DotsMarkerAt(YamlEnv& e)
{
    e.Ensure(3);
    if(e.ViewSize() < 3)
    {
        return e.AtEnd() ? 0 : -1;
    }
    if(!(e.At(0) == '.' && e.At(1) == '.' && e.At(2) == '.'))
    {
        return 0;
    }
    e.Ensure(4);
    if(e.ViewSize() < 4)
    {
        return e.AtEnd() ? 1 : -1;   //'...' at EOS is a legal marker
    }
    const uint32_t nxt = e.At(3);
    return (YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt)) ? 1 : 0;
}

}}} //qor::protocols::yaml
