// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_other.md

#ifndef QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_OTHER
#define QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_OTHER

#include "src/configuration/configuration.h"

#include "../definitions.h"

namespace qor{ namespace textshaping{

	class qor_pp_module_interface(QOR_TEXTSHAPING) ShapeOther
	{
	public:

		static TS_decode DecodeUtf8(const char *Utf8, size_t Length);
		static TS_decode DecodeUtf16(const uint16_t *Utf16, size_t Length, TS_decode_utf16_flags Flags);
		static TS_encode_utf8 EncodeUtf8(int Codepoint);

		static TS_direction ScriptDirection(TS_script Script);
		static int ScriptIsComplex(TS_script Script);
		static TS_script ScriptTagToScript(TS_script_tag Tag);

		static void CoverageTestBegin(TS_font_coverage_test *Test, TS_font *Font);
		static void CoverageTestCodepoint(TS_font_coverage_test *Test, int Codepoint);
		static int CoverageTestEnd(TS_font_coverage_test *Test);
	};

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_OTHER