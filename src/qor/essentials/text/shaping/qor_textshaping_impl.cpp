// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/qor_textshaping_impl.md

// Implementation TU for the qor_textshaping.h copy. The vendored
// kb_text_shape implementation is compiled inside the header itself
// (plan Step B removed the KB_TEXT_SHAPE_IMPLEMENTATION gate), so this
// TU simply pulls it into the module. Step D decomposes the copy into one
// TU per extracted header; this TU is deleted once the last header is
// converted, having nothing left to compile.
#include "src/configuration/configuration.h"

#include "qor_textshaping.h"