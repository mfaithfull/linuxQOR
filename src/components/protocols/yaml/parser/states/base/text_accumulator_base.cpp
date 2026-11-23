// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

void TextAccumulatorBase::AppendFoldText(size_t blanks)
{
    if(blanks == 0)
    {
        m_text->push_back(' ');
        return;
    }
    for(size_t i = 0; i < blanks; ++i)
    {
        m_text->push_back('\n');
    }
}

}}} //qor::protocols::yaml
