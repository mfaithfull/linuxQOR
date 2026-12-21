// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_font.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_font.h"

namespace qor{ namespace textshaping{

	ShapeFont::ShapeFont(const TS_font & Font) :
		m_font(Font)
	{
	}

	ShapeFont::ShapeFont(ShapeFont && src) noexcept :
		m_font(src.m_font)
	{
		src.m_font.Blob = 0;
	}

	ShapeFont & ShapeFont::operator =(ShapeFont && src) noexcept
	{
		if(this != &src)
		{
			TS_FreeFont(&m_font);
			m_font = src.m_font;
			src.m_font.Blob = 0;
		}

		return *this;
	}

	ShapeFont::~ShapeFont()
	{
		TS_FreeFont(&m_font);
	}

	ShapeFont ShapeFont::FromFile(const char *FileName, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData)
	{
		TS_font Font = TS_FontFromFile(FileName, FontIndex, Allocator, AllocatorData, 0, 0);

		return ShapeFont(Font);
	}

	ShapeFont ShapeFont::FromMemory(void *FileData, int FileSize, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData)
	{
		TS_font Font = TS_FontFromMemory(FileData, FileSize, FontIndex, Allocator, AllocatorData);

		return ShapeFont(Font);
	}

	int ShapeFont::IsValid()
	{
		return TS_FontIsValid(&m_font);
	}

	void ShapeFont::GetInfo(TS_font_info *Info)
	{
		TS_GetFontInfo(&m_font, Info);
	}

	void ShapeFont::GetInfo2(TS_font_info2 *Info)
	{
		TS_GetFontInfo2(&m_font, Info);
	}

	void ShapeFont::GetVariationInfo(int *AxisCount, int *InstanceCount)
	{
		TS_GetVariationInfo(&m_font, AxisCount, InstanceCount);
	}

	void ShapeFont::NormalizeVariationVector(float *VariationVector, int16_t *VariationVectorNormalized)
	{
		TS_NormalizeVariationVector(&m_font, VariationVector, VariationVectorNormalized);
	}

	int ShapeFont::GetVariationAxisInfo(int AxisIndex, TS_variation_axis_info *Info)
	{
		return TS_GetVariationAxisInfo(&m_font, AxisIndex, Info);
	}

	int ShapeFont::GetVariationInstance(int InstanceIndex, TS_variation_instance_info *Info, float *VariationVector)
	{
		return TS_GetVariationInstance(&m_font, InstanceIndex, Info, VariationVector);
	}

	float ShapeFont::Metric(uint32_t Tag, float *VariationVector)
	{
		return TS_FontMetric(&m_font, Tag, VariationVector);
	}

	int ShapeFont::LookupFontString(TS_font_info_string_id StringId, TS_windows_language_id LanguageId, char *String, int StringCapacity)
	{
		return TS_LookupFontString(&m_font, StringId, LanguageId, String, StringCapacity);
	}

	int ShapeFont::Count(void *FileData, int FileSize)
	{
		return TS_FontCount(FileData, FileSize);
	}

	int ShapeFont::WindowsIdsForLanguage(TS_language Language, TS_windows_language_id *Ids, int IdCapacity)
	{
		return TS_WindowsIdsForLanguage(Language, Ids, IdCapacity);
	}

	TS_font *ShapeFont::Font()
	{
		return &m_font;
	}

}}//qor::textshaping