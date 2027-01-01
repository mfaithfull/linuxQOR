// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

/*
	LICENSE
		zlib License

		(C) Copyright 2024-2025 Jimmy Lefevre

		This software is provided 'as-is', without any express or implied
		warranty.  In no event will the authors be held liable for any damages
		arising from the use of this software.

		Permission is granted to anyone to use this software for any purpose,
		including commercial applications, and to alter it and redistribute it
		freely, subject to the following restrictions:

		1. The origin of this software must not be misrepresented; you must not
				claim that you wrote the original software. If you use this software
				in a product, an acknowledgment in the product documentation would be
				appreciated but is not required.
		2. Altered source versions must be plainly marked as such, and must not be
				misrepresented as being the original software.
		3. This notice may not be removed or altered from any source distribution.
*/

// doc: docs/src/qor/essentials/text/shaping/engine/variation.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/blob.h"
#include "../engine/variation.h"

namespace qor{ namespace textshaping{

float TSFixed16_16ToFloat(TSfixed16_16 X)
{
	float Result = (float)(X.Value >> 16) + (float)(X.Value & 0xFFFF) * (1.0f / 65536.0f);
	return Result;
}

float TSFixed16_16ToFloatFromMemory(TSfixed16_16 *X)
{
	TSfixed16_16 Loaded;
	std::memcpy(&Loaded, X, sizeof(Loaded));
	float Result = TSFixed16_16ToFloat(Loaded);
	return Result;
}

void TS_GetVariationInfo(TS_font *Font, int *AxisCount_, int *InstanceCount_)
{
	int AxisCount = 0;
	int InstanceCount = 0;

	if(Font && Font->Blob)
	{
		TSfvar *Fvar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_FVAR, TSfvar);

		if(Fvar)
		{
			AxisCount = TSReadU16Unaligned(&Fvar->AxisCount);
			InstanceCount = TSReadU16Unaligned(&Fvar->InstanceCount);
		}
	}

	if(AxisCount_)
	{
		*AxisCount_ = AxisCount;
	}

	if(InstanceCount_)
	{
		*InstanceCount_ = InstanceCount;
	}
}

void TS_NormalizeVariationVector(TS_font *Font, float *VariationVector, int16_t *VariationVectorNormalized)
{
	if(Font && Font->Blob &&
		 VariationVector)
	{
		TSfvar *Fvar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_FVAR, TSfvar);
		TSavar *Avar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_AVAR, TSavar);

		if(Fvar)
		{
			TSvariation_axis_record *Axes = QOR_PP_TS__POINTER_OFFSET(TSvariation_axis_record, Fvar, TSReadU16Unaligned(&Fvar->AxesArrayOffset));
			size_t AxisCount = TSReadU16Unaligned(&Fvar->AxisCount);

			TSsegment_maps *SegmentMaps = Avar ? QOR_PP_TS__POINTER_AFTER(TSsegment_maps, Avar) : 0;

			QOR_PP_TS__FOR(AxisIndex, 0, AxisCount)
			{
				TSvariation_axis_record *Axis = &Axes[AxisIndex];

				size_t PositionMapCount = SegmentMaps ? TSReadU16Unaligned(&SegmentMaps->PositionMapCount) : 0;

				float AxisMin = TSFixed16_16ToFloatFromMemory(&Axis->MinValue);
				float AxisDefault = TSFixed16_16ToFloatFromMemory(&Axis->DefaultValue);
				float AxisMax = TSFixed16_16ToFloatFromMemory(&Axis->MaxValue);

				float InputCoord = VariationVector[AxisIndex];

				if(InputCoord < AxisMin)
				{
					InputCoord = AxisMin;
				}
				else if(InputCoord > AxisMax)
				{
					InputCoord = AxisMax;
				}

				float NormalizedInputFloat;
				if(InputCoord < AxisDefault)
				{
					NormalizedInputFloat = -(AxisDefault - InputCoord) / (AxisDefault - AxisMin);
				}
				else if (InputCoord > AxisDefault)
				{
					NormalizedInputFloat = (InputCoord - AxisDefault) / (AxisMax - AxisDefault);
				}
				else
				{
					NormalizedInputFloat = 0;
				}

				#ifdef QOR_PP_TS__VARIATION_NORMALIZATION_COMPATIBILITY
				NormalizedInputFloat = (float)TSFloor32(NormalizedInputFloat * 65536.0f + 0.5f) / 65536.0f;
				int16_t NormalizedInputFixed = (int16_t)(((int32_t)(NormalizedInputFloat * 65536.0f) + 2) >> 2);
				#else
				int16_t NormalizedInputFixed = TSFloatToFixed2_14(NormalizedInputFloat);
				#endif

				if(PositionMapCount)
				{
					TSaxis_value_map *AxisValueMaps = QOR_PP_TS__POINTER_AFTER(TSaxis_value_map, SegmentMaps);

					// @Speed: Binary search?
					int16_t Last_From = TSReadS16Unaligned(&AxisValueMaps[0].FromCoordinate);
					int16_t Last_To = TSReadS16Unaligned(&AxisValueMaps[0].ToCoordinate);
					float From0 = TSFixed2_14ToFloat(Last_From);

					#ifdef QOR_PP_TS__VARIATION_NORMALIZATION_COMPATIBILITY
					QOR_PP_TS__FOR(PositionMapIndex, 1, PositionMapCount)
					{
						TSaxis_value_map *Current = &AxisValueMaps[PositionMapIndex];
						int16_t Current_From = TSReadS16Unaligned(&Current->FromCoordinate);
						int16_t Current_To = TSReadS16Unaligned(&Current->ToCoordinate);
						float From1 = TSFixed2_14ToFloat(Current_From);

						if(From1 >= NormalizedInputFloat)
						{
							float To0 = TSFixed2_14ToFloat(Last_To);
							float To1 = TSFixed2_14ToFloat(Current_To);

							float LerpFactor = (NormalizedInputFloat - From0) / (From1 - From0);
							float RemappedFloat = To0 + (To1 - To0) * LerpFactor;

							RemappedFloat = (float)TSRound32(RemappedFloat * 65536.0f);
							int16_t RemappedFixed = (int16_t)(((int32_t)RemappedFloat + 2) >> 2);

							VariationVectorNormalized[AxisIndex] = RemappedFixed;

							break;
						}

						From0 = From1;
						Last_From = Current_From;
						Last_To = Current_To;
					}
					#else
					QOR_PP_TS__FOR(PositionMapIndex, 1, PositionMapCount)
					{
						TSaxis_value_map *Current = &AxisValueMaps[PositionMapIndex];
						int16_t Current_From = TSReadS16Unaligned(&Current->FromCoordinate);
						int16_t Current_To = TSReadS16Unaligned(&Current->ToCoordinate);

						if(Current_From >= NormalizedInputFixed)
						{
							float From0 = TSFixed2_14ToFloat(Last_From);
							float To0 = TSFixed2_14ToFloat(Last_To);
							float From1 = TSFixed2_14ToFloat(Current_From);
							float To1 = TSFixed2_14ToFloat(Current_To);

							float LerpFactor = (NormalizedInputFloat - From0) / (From1 - From0);
							float RemappedFloat = To0 + (To1 - To0) * LerpFactor;

							int16_t RemappedFixed = TSFloatToFixed2_14(RemappedFloat);

							VariationVectorNormalized[AxisIndex] = RemappedFixed;

							break;
						}

						Last_From = Current_From;
						Last_To = Current_To;
					}
					#endif
				}
				else
				{
					VariationVectorNormalized[AxisIndex] = NormalizedInputFixed;
				}

				if(SegmentMaps)
				{
					TSaxis_value_map *AxisValueMaps = QOR_PP_TS__POINTER_AFTER(TSaxis_value_map, SegmentMaps);
					SegmentMaps = (TSsegment_maps *)(AxisValueMaps + PositionMapCount);
				}
			}
		}
	}
}

uint16_t TSStringIdFromOpenTypeStringId(uint16_t OpenTypeStringId)
{
	uint16_t Result = OpenTypeStringId;

	if(OpenTypeStringId < QOR_PP_TS_FONT_INFO_STRING_ID_COUNT1)
	{
		static const uint8_t OpenTypeStringIdToKbts[QOR_PP_TS_FONT_INFO_STRING_ID_COUNT1] = {
			QOR_PP_TS_FONT_INFO_STRING_ID_COPYRIGHT,
			QOR_PP_TS_FONT_INFO_STRING_ID_FAMILY,
			QOR_PP_TS_FONT_INFO_STRING_ID_SUBFAMILY,
			QOR_PP_TS_FONT_INFO_STRING_ID_UID,
			QOR_PP_TS_FONT_INFO_STRING_ID_FULL_NAME,
			QOR_PP_TS_FONT_INFO_STRING_ID_VERSION,
			QOR_PP_TS_FONT_INFO_STRING_ID_POSTSCRIPT_NAME,
			QOR_PP_TS_FONT_INFO_STRING_ID_TRADEMARK,
			QOR_PP_TS_FONT_INFO_STRING_ID_MANUFACTURER,
			QOR_PP_TS_FONT_INFO_STRING_ID_DESIGNER,
			QOR_PP_TS_FONT_INFO_STRING_ID_DESCRIPTION,
			QOR_PP_TS_FONT_INFO_STRING_ID_VENDOR_URL,
			QOR_PP_TS_FONT_INFO_STRING_ID_DESIGNER_URL,
			QOR_PP_TS_FONT_INFO_STRING_ID_LICENSE,
			QOR_PP_TS_FONT_INFO_STRING_ID_LICENSE_URL,
			QOR_PP_TS_FONT_INFO_STRING_ID_RESERVED,
			QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY,
			QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY,
			QOR_PP_TS_FONT_INFO_STRING_ID_COMPATIBLE_FULL_NAME,
			QOR_PP_TS_FONT_INFO_STRING_ID_SAMPLE_TEXT,
			QOR_PP_TS_FONT_INFO_STRING_ID_POSTSCRIPT_CID_FINDFONT_NAME,
			QOR_PP_TS_FONT_INFO_STRING_ID_WWS_FAMILY_NAME,
			QOR_PP_TS_FONT_INFO_STRING_ID_WWS_SUBFAMILY_NAME,
			QOR_PP_TS_FONT_INFO_STRING_ID_LIGHT_BACKGROUND_PALETTE,
			QOR_PP_TS_FONT_INFO_STRING_ID_DARK_BACKGROUND_PALETTE,
			QOR_PP_TS_FONT_INFO_STRING_ID_VARIATIONS_POSTSCRIPT_NAME_PREFIX,
		};

		Result = OpenTypeStringIdToKbts[OpenTypeStringId];
	}

	return Result;
}

int TS_GetVariationAxisInfo(TS_font *Font, int AxisIndex, TS_variation_axis_info *Info)
{
	int Result = 0;

	if(Font && Font->Blob)
	{
		TSfvar *Fvar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_FVAR, TSfvar);

		if(Fvar &&
			 ((unsigned)AxisIndex < TSReadU16Unaligned(&Fvar->AxisCount)))
		{
			TSvariation_axis_record *Axes = QOR_PP_TS__POINTER_OFFSET(TSvariation_axis_record, Fvar, TSReadU16Unaligned(&Fvar->AxesArrayOffset));
			TSvariation_axis_record *Axis = &Axes[AxisIndex];

			Info->Tag = TSReadU32Unaligned(&Axis->Tag);
			Info->MinimumValue = TSFixed16_16ToFloatFromMemory(&Axis->MinValue);
			Info->DefaultValue = TSFixed16_16ToFloatFromMemory(&Axis->DefaultValue);
			Info->MaximumValue = TSFixed16_16ToFloatFromMemory(&Axis->MaxValue);
			Info->Flags = TSReadU16Unaligned(&Axis->Flags);
			Info->NameStringId = TSStringIdFromOpenTypeStringId(TSReadU16Unaligned(&Axis->AxisNameId));

			Result = 1;
		}
	}

	return Result;
}

int TS_GetVariationInstance(TS_font *Font, int InstanceIndex, TS_variation_instance_info *Info, float *VariationVector)
{
	int Result = 0;

	if(Font && Font->Blob)
	{
		TSfvar *Fvar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_FVAR, TSfvar);

		if(Fvar &&
			 ((unsigned)InstanceIndex < TSReadU16Unaligned(&Fvar->InstanceCount)))
		{
			size_t AxisCount = TSReadU16Unaligned(&Fvar->AxisCount);
			size_t InstanceSize = TSReadU16Unaligned(&Fvar->InstanceSize);
			TSvariation_axis_record *Axes = QOR_PP_TS__POINTER_OFFSET(TSvariation_axis_record, Fvar, TSReadU16Unaligned(&Fvar->AxesArrayOffset));
			TSinstance_record *Instance = QOR_PP_TS__POINTER_OFFSET(TSinstance_record, Axes, AxisCount * TSReadU16Unaligned(&Fvar->AxisSize) + InstanceIndex * InstanceSize);
			TSfixed16_16 *InstanceCoordinates = QOR_PP_TS__POINTER_AFTER(TSfixed16_16, Instance);
			uint16_t *PostscriptNameId = (uint16_t *)(InstanceCoordinates + AxisCount);

			TS_variation_instance_flags Flags = 0;
			uint16_t PostscriptNameStringId = 0xFFFF;
			if(InstanceSize == (AxisCount * sizeof(TSfixed16_16) + 6))
			{
				Flags |= QOR_PP_TS_VARIATION_INSTANCE_FLAG_HAS_POSTSCRIPT_NAME;
				PostscriptNameStringId = TSReadU16Unaligned(PostscriptNameId);
			}

			Info->SubfamilyNameStringId = TSStringIdFromOpenTypeStringId(TSReadU16Unaligned(&Instance->SubfamilyNameId));
			Info->PostscriptNameStringId = TSStringIdFromOpenTypeStringId(PostscriptNameStringId);
			Info->Flags = Flags;

			if(VariationVector)
			{
				QOR_PP_TS__FOR(AxisIndex, 0, AxisCount)
				{
					VariationVector[AxisIndex] = TSFixed16_16ToFloatFromMemory(&InstanceCoordinates[AxisIndex]);
				}
			}

			Result = 1;
		}
	}

	return Result;
}

int TSIsNan32(float X)
{
	int Result = (X != X);
	return Result;
}

float TS_FontMetric(TS_font *Font, uint32_t Tag, float *VariationVector)
{
	float Result = 0;

	if(Font && Font->Blob)
	{
		if(VariationVector)
		{
			TSmvar *Mvar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_MVAR, TSmvar);

			if(Mvar)
			{
				TSmvar_value_record *FoundValueRecord = 0;

				char *AtValueRecords = QOR_PP_TS__POINTER_AFTER(char, Mvar);
				size_t Mvar_ValueRecordCount = TSReadU16Unaligned(&Mvar->ValueRecordCount);
				QOR_PP_TS__FOR(ValueRecordIndex, 0, Mvar_ValueRecordCount)
				{
					TSmvar_value_record *ValueRecord = (TSmvar_value_record *)AtValueRecords;

					if(TSReadU32Unaligned(&ValueRecord->Tag) == Tag)
					{
						FoundValueRecord = ValueRecord;

						break;
					}

					AtValueRecords += TSReadU16Unaligned(&Mvar->ValueRecordSize);
				}

				if(FoundValueRecord)
				{
					TSitem_variation_store *Store = QOR_PP_TS__POINTER_OFFSET(TSitem_variation_store, Mvar, TSReadU16Unaligned(&Mvar->ItemVariationStoreOffset));
					uint32_t *Store_VariationRegionListOffset = TSitem_variation_store_VariationRegionListOffset(Store);

					TSvariation_region_list *VariationRegionList = QOR_PP_TS__POINTER_OFFSET(TSvariation_region_list, Store, TSReadU32Unaligned(Store_VariationRegionListOffset));
					// @Hardcoded
					if(TSReadU16Unaligned(&VariationRegionList->AxisCount) <= 64)
					{
						int16_t VariationVectorNormalized[64];
						TS_NormalizeVariationVector(Font, VariationVector, (int16_t *)VariationVectorNormalized);

						Result = TSItemVariationStoreDelta(Store, TSReadU16Unaligned(&FoundValueRecord->DeltaSetOuterIndex), TSReadU16Unaligned(&FoundValueRecord->DeltaSetInnerIndex), VariationVectorNormalized);
					}
				}
			}
			else
			{
				// No valid variation table. Fall back to static font info.
				TS_font_info2_2 Info;
				Info.Base.Size = sizeof(Info);
				TS_GetFontInfo2(Font, &Info.Base);

				switch(Tag)
				{
				case QOR_PP_TS_FOURCC('v', 'a', 's', 'c'): Result = (float)Info.Ascent; break;
				case QOR_PP_TS_FOURCC('v', 'd', 's', 'c'): Result = (float)Info.Descent; break;
				case QOR_PP_TS_FOURCC('v', 'l', 'g', 'p'): Result = (float)Info.LineGap; break;
				case QOR_PP_TS_FOURCC('c', 'p', 'h', 't'): Result = (float)Info.CapitalHeight; break;
				}
			}
		}
	}

	return Result;
}

}}//qor::textshaping