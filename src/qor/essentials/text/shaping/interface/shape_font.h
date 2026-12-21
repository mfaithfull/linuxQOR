// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_font.md

#ifndef QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_FONT
#define QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_FONT

#include "src/configuration/configuration.h"

#include "../definitions.h"

namespace qor{ namespace textshaping{

	class qor_pp_module_interface(QOR_TEXTSHAPING) ShapeFont
	{
	public:

		static ShapeFont FromFile(const char *FileName, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData);
		static ShapeFont FromMemory(void *FileData, int FileSize, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData);

		ShapeFont(const ShapeFont & src) = delete;
		ShapeFont & operator =(const ShapeFont & src) = delete;

		ShapeFont(ShapeFont && src) noexcept;
		ShapeFont & operator =(ShapeFont && src) noexcept;

		~ShapeFont();

		int IsValid();

		void GetInfo(TS_font_info *Info);
		void GetInfo2(TS_font_info2 *Info);
		void GetVariationInfo(int *AxisCount, int *InstanceCount);
		void NormalizeVariationVector(float *VariationVector, int16_t *VariationVectorNormalized);
		int GetVariationAxisInfo(int AxisIndex, TS_variation_axis_info *Info);
		int GetVariationInstance(int InstanceIndex, TS_variation_instance_info *Info, float *VariationVector);
		float Metric(uint32_t Tag, float *VariationVector);
		int LookupFontString(TS_font_info_string_id StringId, TS_windows_language_id LanguageId, char *String, int StringCapacity);

		static int Count(void *FileData, int FileSize);
		static int WindowsIdsForLanguage(TS_language Language, TS_windows_language_id *Ids, int IdCapacity);

		TS_font *Font();

	private:

		explicit ShapeFont(const TS_font & Font);

		TS_font m_font;
	};

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_FONT