// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_content_start_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//1 = the view front starts a c-flow-json-content production (a flow
//collection open or a quote), 0 = it does not (including EOS). The
//flow-mapping open routes through c-flow-json-content to c-flow-mapping.
int FlowContentStartProbeBase::JsonStartAt(YamlEnv& e)
{
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        return 0;
    }
    const uint32_t c = e.At(0);
    if(charclass::c_sequence_start(c) || charclass::c_single_quote(c)
        || charclass::c_double_quote(c))
    {
        return 1;
    }
    return charclass::c_mapping_start(c) ? 1 : 0;
}

//1 = the view front starts the c-ns-properties production ('!' tag or
//'&' anchor), 0 = it does not.
int FlowContentStartProbeBase::PropertiesStartAt(YamlEnv& e)
{
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        return 0;
    }
    const uint32_t c = e.At(0);
    return (charclass::c_tag(c) || charclass::c_anchor(c)) ? 1 : 0;
}

}}} //qor::protocols::yaml
