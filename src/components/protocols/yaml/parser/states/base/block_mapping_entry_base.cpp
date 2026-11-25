// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/block_mapping_entry_base.md

#include "src/configuration/configuration.h"

#include "block_mapping_entry_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int BlockMappingEntryBase::ExplicitValueAhead(YamlEnv& e, size_t n)
{
    size_t sp = 0;
    const int scan = ScanIndent(e, sp);
    if(scan <= 0)
    {
        return scan == 0 ? 0 : -1;
    }
    if(sp != n || !charclass::c_mapping_value(e.At(n)))
    {
        return 0;
    }
    e.Ensure(n + 2);
    if(n + 1 >= e.ViewSize())
    {
        return e.AtEnd() ? 1 : -1;   //':' at EOS is a legal guard end
    }
    const uint32_t nxt = e.At(n + 1);
    return (YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt)) ? 1 : 0;
}

}}} //qor::protocols::yaml
