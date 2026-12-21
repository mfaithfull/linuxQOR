// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_other.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_other.h"

namespace qor{ namespace textshaping{

	TS_decode ShapeOther::DecodeUtf8(const char *Utf8, size_t Length)
	{
		return TS_DecodeUtf8(Utf8, Length);
	}

	TS_decode ShapeOther::DecodeUtf16(const uint16_t *Utf16, size_t Length, TS_decode_utf16_flags Flags)
	{
		return TS_DecodeUtf16(Utf16, Length, Flags);
	}

	TS_encode_utf8 ShapeOther::EncodeUtf8(int Codepoint)
	{
		return TS_EncodeUtf8(Codepoint);
	}

	TS_direction ShapeOther::ScriptDirection(TS_script Script)
	{
		return TS_ScriptDirection(Script);
	}

	int ShapeOther::ScriptIsComplex(TS_script Script)
	{
		return TS_ScriptIsComplex(Script);
	}

	TS_script ShapeOther::ScriptTagToScript(TS_script_tag Tag)
	{
		return TS_ScriptTagToScript(Tag);
	}

	void ShapeOther::CoverageTestBegin(TS_font_coverage_test *Test, TS_font *Font)
	{
		TS_FontCoverageTestBegin(Test, Font);
	}

	void ShapeOther::CoverageTestCodepoint(TS_font_coverage_test *Test, int Codepoint)
	{
		TS_FontCoverageTestCodepoint(Test, Codepoint);
	}

	int ShapeOther::CoverageTestEnd(TS_font_coverage_test *Test)
	{
		return TS_FontCoverageTestEnd(Test);
	}

}}//qor::textshaping