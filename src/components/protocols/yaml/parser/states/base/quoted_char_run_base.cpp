// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "quoted_char_run_base.h"

namespace qor { namespace protocols { namespace yaml {

int QuotedCharRunBase::QuotedRun(YamlEnv& e, bool allowWhite)
{
    for(;;)
    {
        const int r = CharStep(e, allowWhite);
        if(r == 1)
        {
            continue;
        }
        if(r < 0)
        {
            return -1;
        }
        const size_t scan = WsRunLen(e);
        if(scan == SIZE_MAX)
        {
            return -1;
        }
        if(scan == 0)
        {
            return 0;
        }
        const int s = StartsCharAt(e, scan, allowWhite);
        if(s < 0)
        {
            return -1;
        }
        if(s == 0)
        {
            return 0;
        }
        CommitInlineWhite(e, scan);
    }
}

void QuotedCharRunBase::CommitInlineWhite(YamlEnv& e, size_t count)
{
    for(size_t i = 0; i < count; ++i)
    {
        YamlEnv::AppendUTF8(*m_text, e.At(i));
    }
    e.Commit(count);
}

}}} //qor::protocols::yaml
