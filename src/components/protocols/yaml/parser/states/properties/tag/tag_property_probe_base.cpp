// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/properties/tag/tag_property_probe_base.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "tag_property_probe_base.h"
#include "../../../charclass.h"

//Tag resolution policy (LandPropertyAnchorProdu context, root D8): the
//shorthand handle resolves through the env handle table landed by the %TAG
//directives - primary '!' keeps the suffix as a local tag ("!" + suffix),
//"!!" expands to the core schema prefix tag:yaml.org,2002:, a named handle is
//looked up (an unregistered named handle latches a grammar error through the
//parser error path (Serious)). A verbatim tag stores its URI without the
//!< > delimiters; a lone '!' becomes the non-specific tag "!". The property
//classes write only the env pending properties (m_props.m_tag /
//m_props.m_anchor); node classes apply them later.
namespace qor { namespace protocols { namespace yaml {

size_t TagPropertyProbeBase::ShorthandTagAt(YamlEnv& e, size_t off, std::string& out)
{
    size_t h = 0;
    int hkind = 0;
    const int hr = TagHandleAt(e, off, h, hkind);
    if(hr < 0)
    {
        return SIZE_MAX;
    }
    if(hr == 0)
    {
        return 0;
    }
    const size_t sfx = UriRunAt(e, off + h, charclass::ns_tag_char);
    if(sfx == SIZE_MAX)
    {
        return SIZE_MAX;
    }
    if(sfx == 0)
    {
        return 0;       //the grammar shorthand alternative needs a suffix
    }
    std::string suffix;
    for(size_t i = 0; i < sfx; ++i)
    {
        YamlEnv::AppendUTF8(suffix, e.At(off + h + i));
    }
    if(hkind == 0)
    {
        std::string handle;
        for(size_t i = 0; i < h; ++i)
        {
            handle += static_cast<char>(e.At(off + i));
        }
        std::string prefix;
        if(!e.LookupTagHandle(handle, prefix))
        {
            throw Serious("yaml grammar: undefined tag handle");
        }
        out = prefix + suffix;
    }
    else if(hkind == 1)
    {
        out = "tag:yaml.org,2002:" + suffix;
    }
    else
    {
        out = "!" + suffix;
    }
    return h + sfx;
}

size_t TagPropertyProbeBase::PeekTagAt(YamlEnv& e, size_t off, std::string& out)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return e.AtEnd() ? 0 : SIZE_MAX;
    }
    if(!charclass::c_tag(e.At(off)))
    {
        return 0;
    }
    e.Ensure(off + 2);
    const bool have2 = e.ViewSize() >= off + 2;
    if(!have2 && !e.AtEnd())
    {
        return SIZE_MAX;
    }
    if(have2 && e.At(off + 1) == 0x3C)      //'!' '<'
    {
        //c-verbatim-tag: once '<' opens it, the URI and closing '>' are
        //mandatory - a malformed URI or missing '>' is a hard error, not a
        //fall-back to the shorthand alternative.
        const size_t uri = UriRunAt(e, off + 2, charclass::ns_uri_char);
        if(uri == SIZE_MAX)
        {
            return SIZE_MAX;
        }
        if(uri == 0)
        {
            throw Serious("yaml grammar: verbatim tag needs a nonempty URI");
        }
        e.Ensure(off + 2 + uri + 1);
        if(e.ViewSize() < off + 2 + uri + 1)
        {
            if(!e.AtEnd())
            {
                return SIZE_MAX;
            }
            throw Serious("yaml grammar: unterminated verbatim tag");
        }
        if(e.At(off + 2 + uri) != 0x3E)   //'>'
        {
            throw Serious("yaml grammar: unterminated verbatim tag");
        }
        for(size_t i = 0; i < uri; ++i)
        {
            YamlEnv::AppendUTF8(out, e.At(off + 2 + i));
        }
        return 2 + uri + 1;
    }
    const size_t sh = ShorthandTagAt(e, off, out);
    if(sh != 0)
    {
        return sh;
    }
    if(out.empty() && e.At(off) == 0x21)
    {
        //c-non-specific-tag: a lone '!' (only when the shorthand
        //alternative did not match with a longer handle).
        if(e.ViewSize() >= off + 2 &&
           (charclass::c_tag(e.At(off + 1)) || charclass::ns_word_char(e.At(off + 1))))
        {
            return 0;   //a '!!'/named handle with no suffix matches nothing
        }
        if(!have2 && !e.AtEnd())
        {
            return SIZE_MAX;
        }
        if(e.ViewSize() >= off + 2)
        {
            const size_t sfx = RunLenAt(e, off + 1, charclass::ns_tag_char);
            if(sfx == SIZE_MAX)
            {
                return SIZE_MAX;
            }
            if(sfx >= 1)
            {
                return 0;   //shorthand with primary handle: already covered
            }
        }
        out = "!";
        return 1;
    }
    return 0;
}

}}} //qor::protocols::yaml
