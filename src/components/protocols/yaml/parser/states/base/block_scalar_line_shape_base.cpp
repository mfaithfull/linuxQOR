// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "block_scalar_line_shape_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int BlockScalarLineShapeBase::ColumnShapeAt(YamlEnv& e, size_t n, size_t off, bool (*pred)(uint32_t))
{
    e.Ensure(off + n + 1);
    if(e.ViewSize() < off + n + 1)
    {
        return e.AtEnd() ? 0 : -1;
    }
    for(size_t i = 0; i < n; ++i)
    {
        if(!charclass::s_space(e.At(off + i)))
        {
            return 0;
        }
    }
    return pred(e.At(off + n)) ? 1 : 0;
}

int BlockScalarLineShapeBase::LiteralLineAt(YamlEnv& e, size_t n, size_t off)
{
    return ColumnShapeAt(e, n, off, &charclass::nb_char);
}

int BlockScalarLineShapeBase::FoldedLineAt(YamlEnv& e, size_t n, size_t off)
{
    return ColumnShapeAt(e, n, off, &charclass::ns_char);
}

int BlockScalarLineShapeBase::SpacedLineAt(YamlEnv& e, size_t n, size_t off)
{
    return ColumnShapeAt(e, n, off, &charclass::s_white);
}

}}} //qor::protocols::yaml
