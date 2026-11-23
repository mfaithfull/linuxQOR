// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "scalar_line_text_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int ScalarLineTextBase::ProbeIndentChar(YamlEnv& e, size_t n, bool (*pred)(uint32_t))
{
    e.Ensure(n + 1);
    if(e.ViewSize() < n + 1)
    {
        return e.AtEnd() ? -2 : -1;
    }
    return pred(e.At(n)) ? 1 : 0;
}

bool ScalarLineTextBase::AppendNbRunToText(YamlEnv& e)
{
    for(;;)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                return false;
            }
            break;
        }
        const uint32_t c = e.At(0);
        if(!charclass::nb_char(c))
        {
            break;
        }
        YamlEnv::AppendUTF8(*m_text, c);
        e.Commit(1);
    }
    return true;
}

}}} //qor::protocols::yaml
