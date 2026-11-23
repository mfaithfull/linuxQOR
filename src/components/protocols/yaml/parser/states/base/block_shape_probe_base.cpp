// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "block_shape_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

int BlockShapeProbeBase::DashShapeAt(YamlEnv& e, size_t off)
{
    return e.PeekDashSpace(off);
}

}}} //qor::protocols::yaml
