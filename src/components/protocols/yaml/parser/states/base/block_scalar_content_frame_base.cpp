// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/block_scalar_content_frame_base.md

#include "src/configuration/configuration.h"

#include "block_scalar_content_frame_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//Auto-detect: a tab-indented line is left for the parent frame to reject,
//never block scalar content.
int BlockScalarContentFrameBase::ScanContentStart(YamlEnv& e, size_t& n, size_t off)
{
    const int start = ScanBlankLinesAt(e, n, off);
    if(start < 0)
    {
        return -1;
    }
    off = static_cast<size_t>(start);
    if(e.m_blockScalar.m_explicitDigit == 0)
    {
        const int d = DetectLineAt(e, off);
        if(d == -1)
        {
            return -1;
        }
        if(d >= 0)
        {
            off = static_cast<size_t>(d);
            const int run = SpaceRunAt(e, static_cast<size_t>(d));
            if(run < 0)
            {
                return -1;
            }
            n = static_cast<size_t>(run);
            if(static_cast<size_t>(run) <= e.m_blockScalar.m_parentIndent)
            {
                return -2;    //no line deeper than the parent: absent
            }
        }
        else
        {
            return -2;    //only blank/white lines to EOS: absent
        }
    }
    return static_cast<int>(off);
}

EChomp BlockScalarContentFrameBase::ChompMode(YamlEnv& e)
{
    return static_cast<EChomp>(e.m_blockScalar.m_chomp);
}

void BlockScalarContentFrameBase::FinalizeStringNode(YamlEnv& e, std::string& text, model::yaml::ScalarStyle style)
{
    e.AttachCompleted(e.MakeString(text, style));
}

//The offset of the first line at or past off holding a non-white code
//point; -1 = more data, -2 = the view ends with only white lines.
int BlockScalarContentFrameBase::DetectLineAt(YamlEnv& e, size_t off)
{
    size_t line = off;
    for(;;)
    {
        size_t scan = line;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? -2 : -1;
            }
            if(charclass::s_white(e.At(scan)))
            {
                ++scan;
                continue;
            }
            const int brk = e.BreakLenAt(scan);
            if(brk < 0)
            {
                return e.AtEnd() ? -2 : -1;
            }
            if(brk > 0)
            {
                line = scan + static_cast<size_t>(brk);
                break;   //white-only line: keep looking
            }
            return static_cast<int>(line);
        }
    }
}

//The number of s-space code points starting at off; -1 = more data.
int BlockScalarContentFrameBase::SpaceRunAt(YamlEnv& e, size_t off)
{
    size_t run = 0;
    for(;;)
    {
        e.Ensure(off + run + 1);
        if(e.ViewSize() < off + run + 1)
        {
            return e.AtEnd() ? static_cast<int>(run) : -1;
        }
        if(!charclass::s_space(e.At(off + run)))
        {
            return static_cast<int>(run);
        }
        ++run;
    }
}

}}} //qor::protocols::yaml
