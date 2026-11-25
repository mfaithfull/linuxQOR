// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/document_marker_probe_base.md

#include "src/configuration/configuration.h"

#include "document_marker_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

int DocumentMarkerProbeBase::DotsMarkerAt(YamlEnv& e)
{
    static const uint32_t dots[3] = { '.', '.', '.' };
    return e.PeekMarkerAt(0, dots, 3);
}

}}} //qor::protocols::yaml
