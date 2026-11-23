// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "exact_space_run_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int ExactSpaceRunBase::ConsumeExactSpaces(YamlEnv& e, const char* label)
{
    for(;;)
    {
        if(m_done >= m_n)
        {
            return 1;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious(std::string("yaml grammar: ") + label + " ran out of input");
            }
            return 0;
        }
        if(!charclass::s_space(e.At(0)))
        {
            throw Serious(std::string("yaml grammar: ") + label + " expected a space");
        }
        e.Commit(1);
        ++m_done;
    }
}

}}} //qor::protocols::yaml
