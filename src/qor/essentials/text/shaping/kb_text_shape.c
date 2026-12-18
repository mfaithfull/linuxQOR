// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/kb_text_shape.md

// Reference TU: compiles the unmodified kb_text_shape.h implementation.
// Built as a dedicated static library and never linked into qor_textshaping,
// so the vendored kbts_* symbols stay isolated from the ported copy (plan D7).
#define KB_TEXT_SHAPE_IMPLEMENTATION
#include "kb_text_shape.h"