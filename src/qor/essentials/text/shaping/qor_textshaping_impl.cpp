// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/qor_textshaping_impl.md

// Implementation TU for the qor_textshaping.h copy. The vendored
// kb_text_shape implementation is compiled inside the header itself
// (plan Step B removed the KB_TEXT_SHAPE_IMPLEMENTATION gate), so this
// TU simply pulls it into the module. The kbts_* symbols stay inside
// qor_textshaping and never share a binary with the reference target
// until Step D moves the copy into qor::textshaping.
#include "src/configuration/configuration.h"

namespace qor{ namespace textshaping{

}}//qor::textshaping

#include "qor_textshaping.h"