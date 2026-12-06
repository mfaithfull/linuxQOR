// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/componentvalue.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/css/cssparse.h"
#include "componentvalue.h"

namespace qor { namespace data { namespace model { namespace css {

    //D140: the view materializes through the exported component-value entry so
    //the model header carries no parser dependency.
    const std::vector<ComponentValue>& ComponentValues::get()
    {
        if(!m_materialized)
        {
            m_values = qor::data::css::parseComponentValues(m_text);
            m_materialized = true;
        }
        return m_values;
    }

}}}}//qor::data::model::css
