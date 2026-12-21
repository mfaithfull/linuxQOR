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

// doc: docs/src/qor/essentials/text/shaping/engine/pipeline.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "pipeline.h"

namespace qor{ namespace textshaping{

	TSop_kind TSOps_Default[] =
	{
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Default[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{19, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom) | QOR_PP_TS__FEATURE_FLAG0(ccmp) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(ltra) | QOR_PP_TS__FEATURE_FLAG2(ltrm) | QOR_PP_TS__FEATURE_FLAG2(locl) | QOR_PP_TS__FEATURE_FLAG2(rlig) | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
	};

	TSop_list TSOpList_Default = {27, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Default), TSFeatureStages_Default, QOR_PP_TS__ARRAY_LENGTH(TSOps_Default), TSOps_Default};

	TSop_kind TSOps_Hangul[] =
	{
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_NORMALIZE_HANGUL,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Hangul[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{21, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom) | QOR_PP_TS__FEATURE_FLAG0(ljmo) | QOR_PP_TS__FEATURE_FLAG0(vjmo) | QOR_PP_TS__FEATURE_FLAG0(tjmo) | QOR_PP_TS__FEATURE_FLAG0(ccmp) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(ltra) | QOR_PP_TS__FEATURE_FLAG2(ltrm) | QOR_PP_TS__FEATURE_FLAG2(rlig) | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(locl) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
	};

	TSop_list TSOpList_Hangul = {29, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Hangul), TSFeatureStages_Hangul, QOR_PP_TS__ARRAY_LENGTH(TSOps_Hangul), TSOps_Hangul};

	TSop_kind TSOps_ArabicRclt[] =
	{
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_FLAG_JOINING_LETTERS,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_STCH_POSTPASS,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_ArabicRclt[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{5, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom), 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rtla) | QOR_PP_TS__FEATURE_FLAG3(rtlm)}}},
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(stch)}}},
		{2, {{0ull | QOR_PP_TS__FEATURE_FLAG0(ccmp), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(isol), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fina), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fin2), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fin3), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(medi), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(med2), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(init), 0ull, 0ull, 0ull}}},
		{1, {{0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(rlig), 0ull}}},
		{12, {{0ull | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(mset) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
	};

	TSop_list TSOpList_ArabicRclt = {36, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_ArabicRclt), TSFeatureStages_ArabicRclt, QOR_PP_TS__ARRAY_LENGTH(TSOps_ArabicRclt), TSOps_ArabicRclt};

	TSop_kind TSOps_ArabicNoRclt[] =
	{
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_FLAG_JOINING_LETTERS,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_STCH_POSTPASS,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_ArabicNoRclt[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{5, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom), 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rtla) | QOR_PP_TS__FEATURE_FLAG3(rtlm)}}},
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(stch)}}},
		{2, {{0ull | QOR_PP_TS__FEATURE_FLAG0(ccmp), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(isol), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fina), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fin2), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fin3), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(medi), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(med2), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(init), 0ull, 0ull, 0ull}}},
		{1, {{0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(rlig), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(calt), 0ull, 0ull, 0ull}}},
		{10, {{0ull | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(mset) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
	};

	TSop_list TSOpList_ArabicNoRclt = {35, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_ArabicNoRclt), TSFeatureStages_ArabicNoRclt, QOR_PP_TS__ARRAY_LENGTH(TSOps_ArabicNoRclt), TSOps_ArabicNoRclt};

	TSop_kind TSOps_Indic[] =
	{
		QOR_PP_TS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_BEGIN_CLUSTER,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_END_CLUSTER,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_END_SYLLABLE,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Indic[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{5, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(ltra) | QOR_PP_TS__FEATURE_FLAG2(ltrm), 0ull}}},
		{1, {{0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(nukt), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(akhn), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(rphf), 0ull, 0ull, 0ull}}},
		{1, {{0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(rkrf), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(pref), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(blwf), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvf), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(half), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(pstf), 0ull, 0ull, 0ull}}},
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(vatu)}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(cjct), 0ull, 0ull, 0ull}}},
		{6, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvs) | QOR_PP_TS__FEATURE_FLAG0(blws) | QOR_PP_TS__FEATURE_FLAG0(init), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(haln) | QOR_PP_TS__FEATURE_FLAG2(pres) | QOR_PP_TS__FEATURE_FLAG2(psts), 0ull}}},
		{12, {{0ull | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl) | QOR_PP_TS__FEATURE_FLAG2(rlig) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern), 0ull}}},
	};

	TSop_list TSOpList_Indic = {42, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Indic), TSFeatureStages_Indic, QOR_PP_TS__ARRAY_LENGTH(TSOps_Indic), TSOps_Indic};

	TSop_kind TSOps_Khmer[] =
	{
		QOR_PP_TS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_BEGIN_CLUSTER,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_END_CLUSTER,
		QOR_PP_TS__OP_KIND_END_SYLLABLE,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Khmer[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{5, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(ltra) | QOR_PP_TS__FEATURE_FLAG2(ltrm), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(ccmp) | QOR_PP_TS__FEATURE_FLAG0(pref) | QOR_PP_TS__FEATURE_FLAG0(blwf) | QOR_PP_TS__FEATURE_FLAG0(abvf) | QOR_PP_TS__FEATURE_FLAG0(pstf) | QOR_PP_TS__FEATURE_FLAG0(cfar), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl), 0ull}}},
		{15, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvs) | QOR_PP_TS__FEATURE_FLAG0(blws) | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(pres) | QOR_PP_TS__FEATURE_FLAG2(psts) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(rlig) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
	};

	TSop_list TSOpList_Khmer = {35, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Khmer), TSFeatureStages_Khmer, QOR_PP_TS__ARRAY_LENGTH(TSOps_Khmer), TSOps_Khmer};

	TSop_kind TSOps_Myanmar[] =
	{
		QOR_PP_TS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_BEGIN_CLUSTER,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_END_CLUSTER,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_END_SYLLABLE,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Myanmar[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{5, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(ltra) | QOR_PP_TS__FEATURE_FLAG2(ltrm), 0ull}}},
		{2, {{0ull | QOR_PP_TS__FEATURE_FLAG0(ccmp), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(rphf), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(pref), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(blwf), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(pstf), 0ull, 0ull, 0ull}}},
		{16, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvs) | QOR_PP_TS__FEATURE_FLAG0(blws) | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(pres) | QOR_PP_TS__FEATURE_FLAG2(psts) | QOR_PP_TS__FEATURE_FLAG2(rlig) | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
	};

	TSop_list TSOpList_Myanmar = {35, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Myanmar), TSFeatureStages_Myanmar, QOR_PP_TS__ARRAY_LENGTH(TSOps_Myanmar), TSOps_Myanmar};

	TSop_kind TSOps_Tibetan[] =
	{
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Tibetan[] =
	{
		{1, {{0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(ccmp), 0ull, 0ull, 0ull}}},
		{8, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvs) | QOR_PP_TS__FEATURE_FLAG0(blws) | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
		{4, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
	};

	TSop_list TSOpList_Tibetan = {14, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Tibetan), TSFeatureStages_Tibetan, QOR_PP_TS__ARRAY_LENGTH(TSOps_Tibetan), TSOps_Tibetan};

	TSop_kind TSOps_Use[] =
	{
		QOR_PP_TS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_FLAG_JOINING_LETTERS,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_BEGIN_CLUSTER,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_END_CLUSTER,
		QOR_PP_TS__OP_KIND_END_SYLLABLE,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
	};

	TSfeature_stage TSFeatureStages_Use[] =
	{
		{1, {{0ull, 0ull, 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG3(rvrn)}}},
		{5, {{0ull | QOR_PP_TS__FEATURE_FLAG0(frac) | QOR_PP_TS__FEATURE_FLAG0(numr) | QOR_PP_TS__FEATURE_FLAG0(dnom), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(ltra) | QOR_PP_TS__FEATURE_FLAG2(ltrm), 0ull}}},
		{4, {{0ull | QOR_PP_TS__FEATURE_FLAG0(ccmp) | QOR_PP_TS__FEATURE_FLAG0(akhn), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(locl) | QOR_PP_TS__FEATURE_FLAG2(nukt), 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(rphf), 0ull, 0ull, 0ull}}},
		{1, {{0ull | QOR_PP_TS__FEATURE_FLAG0(pref), 0ull, 0ull, 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvf) | QOR_PP_TS__FEATURE_FLAG0(blwf) | QOR_PP_TS__FEATURE_FLAG0(cjct) | QOR_PP_TS__FEATURE_FLAG0(half) | QOR_PP_TS__FEATURE_FLAG0(pstf), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(rkrf), 0ull | QOR_PP_TS__FEATURE_FLAG3(vatu)}}},
		{4, {{0ull | QOR_PP_TS__FEATURE_FLAG0(fina) | QOR_PP_TS__FEATURE_FLAG0(init) | QOR_PP_TS__FEATURE_FLAG0(isol) | QOR_PP_TS__FEATURE_FLAG0(medi), 0ull, 0ull, 0ull}}},
		{24, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvs) | QOR_PP_TS__FEATURE_FLAG0(blws) | QOR_PP_TS__FEATURE_FLAG0(calt) | QOR_PP_TS__FEATURE_FLAG0(clig) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs) | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(haln) | QOR_PP_TS__FEATURE_FLAG2(pres) | QOR_PP_TS__FEATURE_FLAG2(psts) | QOR_PP_TS__FEATURE_FLAG2(liga) | QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(rlig) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk) | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
		{7, {{0ull | QOR_PP_TS__FEATURE_FLAG0(abvm) | QOR_PP_TS__FEATURE_FLAG0(blwm) | QOR_PP_TS__FEATURE_FLAG0(curs), 0ull, 0ull | QOR_PP_TS__FEATURE_FLAG2(dist) | QOR_PP_TS__FEATURE_FLAG2(kern) | QOR_PP_TS__FEATURE_FLAG2(mark) | QOR_PP_TS__FEATURE_FLAG2(mkmk), 0ull}}},
	};

	TSop_list TSOpList_Use = {54, QOR_PP_TS__ARRAY_LENGTH(TSFeatureStages_Use), TSFeatureStages_Use, QOR_PP_TS__ARRAY_LENGTH(TSOps_Use), TSOps_Use};

	TSscript_properties TSScriptProperties[QOR_PP_TS_SCRIPT_COUNT] =
	{
		{QOR_PP_TS_FOURCC(' ', ' ', ' ', ' '), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('a', 'd', 'l', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('a', 'h', 'o', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('h', 'l', 'u', 'w'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('a', 'r', 'a', 'b'), QOR_PP_TS_SHAPER_ARABIC},
		{QOR_PP_TS_FOURCC('a', 'r', 'm', 'n'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('a', 'v', 's', 't'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'a', 'l', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'a', 'm', 'u'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('b', 'a', 's', 's'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'a', 't', 'k'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'n', 'g', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('b', 'h', 'k', 's'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'o', 'p', 'o'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('b', 'r', 'a', 'h'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'u', 'g', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'u', 'h', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('c', 'a', 'n', 's'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('c', 'a', 'r', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('a', 'g', 'h', 'b'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('c', 'a', 'k', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('c', 'h', 'a', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('c', 'h', 'e', 'r'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('c', 'h', 'r', 's'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('h', 'a', 'n', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('c', 'o', 'p', 't'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('c', 'p', 'r', 't'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('c', 'p', 'm', 'n'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('c', 'y', 'r', 'l'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('D', 'F', 'L', 'T'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('D', 'F', 'L', 'T'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('d', 's', 'r', 't'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('d', 'e', 'v', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('d', 'i', 'a', 'k'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('d', 'o', 'g', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('d', 'u', 'p', 'l'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('e', 'g', 'y', 'p'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('e', 'l', 'b', 'a'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('e', 'l', 'y', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('e', 't', 'h', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('g', 'a', 'r', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('g', 'e', 'o', 'r'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('g', 'l', 'a', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('g', 'o', 't', 'h'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('g', 'r', 'a', 'n'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('g', 'r', 'e', 'k'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('g', 'j', 'r', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('g', 'o', 'n', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('g', 'u', 'r', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('g', 'u', 'k', 'h'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('h', 'a', 'n', 'g'), QOR_PP_TS_SHAPER_HANGUL},
		{QOR_PP_TS_FOURCC('r', 'o', 'h', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('h', 'a', 'n', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('h', 'a', 't', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('h', 'e', 'b', 'r'), QOR_PP_TS_SHAPER_HEBREW},
		{QOR_PP_TS_FOURCC('k', 'a', 'n', 'a'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('a', 'r', 'm', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('p', 'h', 'l', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('p', 'r', 't', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('j', 'a', 'v', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 't', 'h', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 'n', 'd', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('k', 'a', 'n', 'a'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('k', 'a', 'w', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 'a', 'l', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 'h', 'a', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 'i', 't', 's'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 'h', 'm', 'r'), QOR_PP_TS_SHAPER_KHMER},
		{QOR_PP_TS_FOURCC('k', 'h', 'o', 'j'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'i', 'n', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('k', 'r', 'a', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('l', 'a', 'o', ' '), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('l', 'a', 't', 'n'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('l', 'e', 'p', 'c'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('l', 'i', 'm', 'b'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('l', 'i', 'n', 'a'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('l', 'i', 'n', 'b'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('l', 'i', 's', 'u'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('l', 'y', 'c', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('l', 'y', 'd', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('m', 'a', 'h', 'j'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'a', 'k', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'l', 'm', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('m', 'a', 'n', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'a', 'n', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'a', 'r', 'c'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('g', 'o', 'n', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'e', 'd', 'f'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 't', 'e', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'e', 'n', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'e', 'r', 'c'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'e', 'r', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('p', 'l', 'r', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'o', 'd', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'o', 'n', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'r', 'o', 'o'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('m', 'u', 'l', 't'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('m', 'y', 'm', '2'), QOR_PP_TS_SHAPER_MYANMAR},
		{QOR_PP_TS_FOURCC('n', 'b', 'a', 't'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('n', 'a', 'g', 'm'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('n', 'a', 'n', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('n', 'e', 'w', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'l', 'u'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('n', 'k', 'o', ' '), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('n', 's', 'h', 'u'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('h', 'm', 'n', 'p'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('o', 'g', 'a', 'm'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('o', 'l', 'c', 'k'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('o', 'n', 'a', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('i', 't', 'a', 'l'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('h', 'u', 'n', 'g'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('n', 'a', 'r', 'b'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('p', 'e', 'r', 'm'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('x', 'p', 'e', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'o', 'g', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'a', 'r', 'b'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('o', 'r', 'k', 'h'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('o', 'u', 'g', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('o', 'r', 'y', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('o', 's', 'g', 'e'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('o', 's', 'm', 'a'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('h', 'm', 'n', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('p', 'a', 'l', 'm'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('p', 'a', 'u', 'c'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('p', 'h', 'a', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('p', 'h', 'n', 'x'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('p', 'h', 'l', 'p'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('r', 'j', 'n', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('r', 'u', 'n', 'r'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('s', 'a', 'm', 'r'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('s', 'a', 'u', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'h', 'r', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'h', 'a', 'w'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('s', 'i', 'd', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'g', 'n', 'w'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'o', 'g', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'i', 'n', 'h'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'o', 'r', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'o', 'y', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('x', 's', 'u', 'x'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'u', 'n', 'd'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'u', 'n', 'u'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'y', 'l', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'y', 'r', 'c'), QOR_PP_TS_SHAPER_ARABIC},
		{QOR_PP_TS_FOURCC('t', 'g', 'l', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'g', 'b'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'l', 'e'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('l', 'a', 'n', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'v', 't'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'k', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'm', 'l', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('t', 'n', 's', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'n', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'e', 'l', '2'), QOR_PP_TS_SHAPER_INDIC},
		{QOR_PP_TS_FOURCC('t', 'h', 'a', 'a'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('t', 'h', 'a', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('t', 'i', 'b', 't'), QOR_PP_TS_SHAPER_TIBETAN},
		{QOR_PP_TS_FOURCC('t', 'f', 'n', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'i', 'r', 'h'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'o', 'd', 'r'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'o', 't', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'u', 't', 'g'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('u', 'g', 'a', 'r'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('v', 'a', 'i', ' '), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('v', 'i', 't', 'h'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('w', 'c', 'h', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('w', 'a', 'r', 'a'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('y', 'e', 'z', 'i'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('y', 'i', ' ', ' '), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('z', 'a', 'n', 'b'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'r', 'a', 'i'), QOR_PP_TS_SHAPER_DEFAULT},
		{QOR_PP_TS_FOURCC('s', 'i', 'd', 't'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'o', 'l', 's'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('b', 'e', 'r', 'f'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('t', 'a', 'y', 'o'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('j', 'u', 'r', 'c'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('s', 'e', 'a', 'l'), QOR_PP_TS_SHAPER_USE},
		{QOR_PP_TS_FOURCC('p', 'c', 'u', 'n'), QOR_PP_TS_SHAPER_USE},
	};

	TSfeature_id TSFeatureTagToId(TS_feature_tag Tag)
{
  TSfeature_id Result = 0;
  switch(Tag)
  {
  case QOR_PP_TS_FEATURE_TAG_isol: Result = QOR_PP_TS__FEATURE_ID_isol; break;
  case QOR_PP_TS_FEATURE_TAG_fina: Result = QOR_PP_TS__FEATURE_ID_fina; break;
  case QOR_PP_TS_FEATURE_TAG_fin2: Result = QOR_PP_TS__FEATURE_ID_fin2; break;
  case QOR_PP_TS_FEATURE_TAG_fin3: Result = QOR_PP_TS__FEATURE_ID_fin3; break;
  case QOR_PP_TS_FEATURE_TAG_medi: Result = QOR_PP_TS__FEATURE_ID_medi; break;
  case QOR_PP_TS_FEATURE_TAG_med2: Result = QOR_PP_TS__FEATURE_ID_med2; break;
  case QOR_PP_TS_FEATURE_TAG_init: Result = QOR_PP_TS__FEATURE_ID_init; break;
  case QOR_PP_TS_FEATURE_TAG_ljmo: Result = QOR_PP_TS__FEATURE_ID_ljmo; break;
  case QOR_PP_TS_FEATURE_TAG_vjmo: Result = QOR_PP_TS__FEATURE_ID_vjmo; break;
  case QOR_PP_TS_FEATURE_TAG_tjmo: Result = QOR_PP_TS__FEATURE_ID_tjmo; break;
  case QOR_PP_TS_FEATURE_TAG_rphf: Result = QOR_PP_TS__FEATURE_ID_rphf; break;
  case QOR_PP_TS_FEATURE_TAG_blwf: Result = QOR_PP_TS__FEATURE_ID_blwf; break;
  case QOR_PP_TS_FEATURE_TAG_half: Result = QOR_PP_TS__FEATURE_ID_half; break;
  case QOR_PP_TS_FEATURE_TAG_pstf: Result = QOR_PP_TS__FEATURE_ID_pstf; break;
  case QOR_PP_TS_FEATURE_TAG_abvf: Result = QOR_PP_TS__FEATURE_ID_abvf; break;
  case QOR_PP_TS_FEATURE_TAG_pref: Result = QOR_PP_TS__FEATURE_ID_pref; break;
  case QOR_PP_TS_FEATURE_TAG_numr: Result = QOR_PP_TS__FEATURE_ID_numr; break;
  case QOR_PP_TS_FEATURE_TAG_frac: Result = QOR_PP_TS__FEATURE_ID_frac; break;
  case QOR_PP_TS_FEATURE_TAG_dnom: Result = QOR_PP_TS__FEATURE_ID_dnom; break;
  case QOR_PP_TS_FEATURE_TAG_cfar: Result = QOR_PP_TS__FEATURE_ID_cfar; break;
  case QOR_PP_TS_FEATURE_TAG_aalt: Result = QOR_PP_TS__FEATURE_ID_aalt; break;
  case QOR_PP_TS_FEATURE_TAG_abvm: Result = QOR_PP_TS__FEATURE_ID_abvm; break;
  case QOR_PP_TS_FEATURE_TAG_abvs: Result = QOR_PP_TS__FEATURE_ID_abvs; break;
  case QOR_PP_TS_FEATURE_TAG_afrc: Result = QOR_PP_TS__FEATURE_ID_afrc; break;
  case QOR_PP_TS_FEATURE_TAG_akhn: Result = QOR_PP_TS__FEATURE_ID_akhn; break;
  case QOR_PP_TS_FEATURE_TAG_apkn: Result = QOR_PP_TS__FEATURE_ID_apkn; break;
  case QOR_PP_TS_FEATURE_TAG_blwm: Result = QOR_PP_TS__FEATURE_ID_blwm; break;
  case QOR_PP_TS_FEATURE_TAG_blws: Result = QOR_PP_TS__FEATURE_ID_blws; break;
  case QOR_PP_TS_FEATURE_TAG_calt: Result = QOR_PP_TS__FEATURE_ID_calt; break;
  case QOR_PP_TS_FEATURE_TAG_case: Result = QOR_PP_TS__FEATURE_ID_case; break;
  case QOR_PP_TS_FEATURE_TAG_ccmp: Result = QOR_PP_TS__FEATURE_ID_ccmp; break;
  case QOR_PP_TS_FEATURE_TAG_chws: Result = QOR_PP_TS__FEATURE_ID_chws; break;
  case QOR_PP_TS_FEATURE_TAG_cjct: Result = QOR_PP_TS__FEATURE_ID_cjct; break;
  case QOR_PP_TS_FEATURE_TAG_clig: Result = QOR_PP_TS__FEATURE_ID_clig; break;
  case QOR_PP_TS_FEATURE_TAG_cpct: Result = QOR_PP_TS__FEATURE_ID_cpct; break;
  case QOR_PP_TS_FEATURE_TAG_cpsp: Result = QOR_PP_TS__FEATURE_ID_cpsp; break;
  case QOR_PP_TS_FEATURE_TAG_cswh: Result = QOR_PP_TS__FEATURE_ID_cswh; break;
  case QOR_PP_TS_FEATURE_TAG_curs: Result = QOR_PP_TS__FEATURE_ID_curs; break;
  case QOR_PP_TS_FEATURE_TAG_cv01: Result = QOR_PP_TS__FEATURE_ID_cv01; break;
  case QOR_PP_TS_FEATURE_TAG_cv02: Result = QOR_PP_TS__FEATURE_ID_cv02; break;
  case QOR_PP_TS_FEATURE_TAG_cv03: Result = QOR_PP_TS__FEATURE_ID_cv03; break;
  case QOR_PP_TS_FEATURE_TAG_cv04: Result = QOR_PP_TS__FEATURE_ID_cv04; break;
  case QOR_PP_TS_FEATURE_TAG_cv05: Result = QOR_PP_TS__FEATURE_ID_cv05; break;
  case QOR_PP_TS_FEATURE_TAG_cv06: Result = QOR_PP_TS__FEATURE_ID_cv06; break;
  case QOR_PP_TS_FEATURE_TAG_cv07: Result = QOR_PP_TS__FEATURE_ID_cv07; break;
  case QOR_PP_TS_FEATURE_TAG_cv08: Result = QOR_PP_TS__FEATURE_ID_cv08; break;
  case QOR_PP_TS_FEATURE_TAG_cv09: Result = QOR_PP_TS__FEATURE_ID_cv09; break;
  case QOR_PP_TS_FEATURE_TAG_cv10: Result = QOR_PP_TS__FEATURE_ID_cv10; break;
  case QOR_PP_TS_FEATURE_TAG_cv11: Result = QOR_PP_TS__FEATURE_ID_cv11; break;
  case QOR_PP_TS_FEATURE_TAG_cv12: Result = QOR_PP_TS__FEATURE_ID_cv12; break;
  case QOR_PP_TS_FEATURE_TAG_cv13: Result = QOR_PP_TS__FEATURE_ID_cv13; break;
  case QOR_PP_TS_FEATURE_TAG_cv14: Result = QOR_PP_TS__FEATURE_ID_cv14; break;
  case QOR_PP_TS_FEATURE_TAG_cv15: Result = QOR_PP_TS__FEATURE_ID_cv15; break;
  case QOR_PP_TS_FEATURE_TAG_cv16: Result = QOR_PP_TS__FEATURE_ID_cv16; break;
  case QOR_PP_TS_FEATURE_TAG_cv17: Result = QOR_PP_TS__FEATURE_ID_cv17; break;
  case QOR_PP_TS_FEATURE_TAG_cv18: Result = QOR_PP_TS__FEATURE_ID_cv18; break;
  case QOR_PP_TS_FEATURE_TAG_cv19: Result = QOR_PP_TS__FEATURE_ID_cv19; break;
  case QOR_PP_TS_FEATURE_TAG_cv20: Result = QOR_PP_TS__FEATURE_ID_cv20; break;
  case QOR_PP_TS_FEATURE_TAG_cv21: Result = QOR_PP_TS__FEATURE_ID_cv21; break;
  case QOR_PP_TS_FEATURE_TAG_cv22: Result = QOR_PP_TS__FEATURE_ID_cv22; break;
  case QOR_PP_TS_FEATURE_TAG_cv23: Result = QOR_PP_TS__FEATURE_ID_cv23; break;
  case QOR_PP_TS_FEATURE_TAG_cv24: Result = QOR_PP_TS__FEATURE_ID_cv24; break;
  case QOR_PP_TS_FEATURE_TAG_cv25: Result = QOR_PP_TS__FEATURE_ID_cv25; break;
  case QOR_PP_TS_FEATURE_TAG_cv26: Result = QOR_PP_TS__FEATURE_ID_cv26; break;
  case QOR_PP_TS_FEATURE_TAG_cv27: Result = QOR_PP_TS__FEATURE_ID_cv27; break;
  case QOR_PP_TS_FEATURE_TAG_cv28: Result = QOR_PP_TS__FEATURE_ID_cv28; break;
  case QOR_PP_TS_FEATURE_TAG_cv29: Result = QOR_PP_TS__FEATURE_ID_cv29; break;
  case QOR_PP_TS_FEATURE_TAG_cv30: Result = QOR_PP_TS__FEATURE_ID_cv30; break;
  case QOR_PP_TS_FEATURE_TAG_cv31: Result = QOR_PP_TS__FEATURE_ID_cv31; break;
  case QOR_PP_TS_FEATURE_TAG_cv32: Result = QOR_PP_TS__FEATURE_ID_cv32; break;
  case QOR_PP_TS_FEATURE_TAG_cv33: Result = QOR_PP_TS__FEATURE_ID_cv33; break;
  case QOR_PP_TS_FEATURE_TAG_cv34: Result = QOR_PP_TS__FEATURE_ID_cv34; break;
  case QOR_PP_TS_FEATURE_TAG_cv35: Result = QOR_PP_TS__FEATURE_ID_cv35; break;
  case QOR_PP_TS_FEATURE_TAG_cv36: Result = QOR_PP_TS__FEATURE_ID_cv36; break;
  case QOR_PP_TS_FEATURE_TAG_cv37: Result = QOR_PP_TS__FEATURE_ID_cv37; break;
  case QOR_PP_TS_FEATURE_TAG_cv38: Result = QOR_PP_TS__FEATURE_ID_cv38; break;
  case QOR_PP_TS_FEATURE_TAG_cv39: Result = QOR_PP_TS__FEATURE_ID_cv39; break;
  case QOR_PP_TS_FEATURE_TAG_cv40: Result = QOR_PP_TS__FEATURE_ID_cv40; break;
  case QOR_PP_TS_FEATURE_TAG_cv41: Result = QOR_PP_TS__FEATURE_ID_cv41; break;
  case QOR_PP_TS_FEATURE_TAG_cv42: Result = QOR_PP_TS__FEATURE_ID_cv42; break;
  case QOR_PP_TS_FEATURE_TAG_cv43: Result = QOR_PP_TS__FEATURE_ID_cv43; break;
  case QOR_PP_TS_FEATURE_TAG_cv44: Result = QOR_PP_TS__FEATURE_ID_cv44; break;
  case QOR_PP_TS_FEATURE_TAG_cv45: Result = QOR_PP_TS__FEATURE_ID_cv45; break;
  case QOR_PP_TS_FEATURE_TAG_cv46: Result = QOR_PP_TS__FEATURE_ID_cv46; break;
  case QOR_PP_TS_FEATURE_TAG_cv47: Result = QOR_PP_TS__FEATURE_ID_cv47; break;
  case QOR_PP_TS_FEATURE_TAG_cv48: Result = QOR_PP_TS__FEATURE_ID_cv48; break;
  case QOR_PP_TS_FEATURE_TAG_cv49: Result = QOR_PP_TS__FEATURE_ID_cv49; break;
  case QOR_PP_TS_FEATURE_TAG_cv50: Result = QOR_PP_TS__FEATURE_ID_cv50; break;
  case QOR_PP_TS_FEATURE_TAG_cv51: Result = QOR_PP_TS__FEATURE_ID_cv51; break;
  case QOR_PP_TS_FEATURE_TAG_cv52: Result = QOR_PP_TS__FEATURE_ID_cv52; break;
  case QOR_PP_TS_FEATURE_TAG_cv53: Result = QOR_PP_TS__FEATURE_ID_cv53; break;
  case QOR_PP_TS_FEATURE_TAG_cv54: Result = QOR_PP_TS__FEATURE_ID_cv54; break;
  case QOR_PP_TS_FEATURE_TAG_cv55: Result = QOR_PP_TS__FEATURE_ID_cv55; break;
  case QOR_PP_TS_FEATURE_TAG_cv56: Result = QOR_PP_TS__FEATURE_ID_cv56; break;
  case QOR_PP_TS_FEATURE_TAG_cv57: Result = QOR_PP_TS__FEATURE_ID_cv57; break;
  case QOR_PP_TS_FEATURE_TAG_cv58: Result = QOR_PP_TS__FEATURE_ID_cv58; break;
  case QOR_PP_TS_FEATURE_TAG_cv59: Result = QOR_PP_TS__FEATURE_ID_cv59; break;
  case QOR_PP_TS_FEATURE_TAG_cv60: Result = QOR_PP_TS__FEATURE_ID_cv60; break;
  case QOR_PP_TS_FEATURE_TAG_cv61: Result = QOR_PP_TS__FEATURE_ID_cv61; break;
  case QOR_PP_TS_FEATURE_TAG_cv62: Result = QOR_PP_TS__FEATURE_ID_cv62; break;
  case QOR_PP_TS_FEATURE_TAG_cv63: Result = QOR_PP_TS__FEATURE_ID_cv63; break;
  case QOR_PP_TS_FEATURE_TAG_cv64: Result = QOR_PP_TS__FEATURE_ID_cv64; break;
  case QOR_PP_TS_FEATURE_TAG_cv65: Result = QOR_PP_TS__FEATURE_ID_cv65; break;
  case QOR_PP_TS_FEATURE_TAG_cv66: Result = QOR_PP_TS__FEATURE_ID_cv66; break;
  case QOR_PP_TS_FEATURE_TAG_cv67: Result = QOR_PP_TS__FEATURE_ID_cv67; break;
  case QOR_PP_TS_FEATURE_TAG_cv68: Result = QOR_PP_TS__FEATURE_ID_cv68; break;
  case QOR_PP_TS_FEATURE_TAG_cv69: Result = QOR_PP_TS__FEATURE_ID_cv69; break;
  case QOR_PP_TS_FEATURE_TAG_cv70: Result = QOR_PP_TS__FEATURE_ID_cv70; break;
  case QOR_PP_TS_FEATURE_TAG_cv71: Result = QOR_PP_TS__FEATURE_ID_cv71; break;
  case QOR_PP_TS_FEATURE_TAG_cv72: Result = QOR_PP_TS__FEATURE_ID_cv72; break;
  case QOR_PP_TS_FEATURE_TAG_cv73: Result = QOR_PP_TS__FEATURE_ID_cv73; break;
  case QOR_PP_TS_FEATURE_TAG_cv74: Result = QOR_PP_TS__FEATURE_ID_cv74; break;
  case QOR_PP_TS_FEATURE_TAG_cv75: Result = QOR_PP_TS__FEATURE_ID_cv75; break;
  case QOR_PP_TS_FEATURE_TAG_cv76: Result = QOR_PP_TS__FEATURE_ID_cv76; break;
  case QOR_PP_TS_FEATURE_TAG_cv77: Result = QOR_PP_TS__FEATURE_ID_cv77; break;
  case QOR_PP_TS_FEATURE_TAG_cv78: Result = QOR_PP_TS__FEATURE_ID_cv78; break;
  case QOR_PP_TS_FEATURE_TAG_cv79: Result = QOR_PP_TS__FEATURE_ID_cv79; break;
  case QOR_PP_TS_FEATURE_TAG_cv80: Result = QOR_PP_TS__FEATURE_ID_cv80; break;
  case QOR_PP_TS_FEATURE_TAG_cv81: Result = QOR_PP_TS__FEATURE_ID_cv81; break;
  case QOR_PP_TS_FEATURE_TAG_cv82: Result = QOR_PP_TS__FEATURE_ID_cv82; break;
  case QOR_PP_TS_FEATURE_TAG_cv83: Result = QOR_PP_TS__FEATURE_ID_cv83; break;
  case QOR_PP_TS_FEATURE_TAG_cv84: Result = QOR_PP_TS__FEATURE_ID_cv84; break;
  case QOR_PP_TS_FEATURE_TAG_cv85: Result = QOR_PP_TS__FEATURE_ID_cv85; break;
  case QOR_PP_TS_FEATURE_TAG_cv86: Result = QOR_PP_TS__FEATURE_ID_cv86; break;
  case QOR_PP_TS_FEATURE_TAG_cv87: Result = QOR_PP_TS__FEATURE_ID_cv87; break;
  case QOR_PP_TS_FEATURE_TAG_cv88: Result = QOR_PP_TS__FEATURE_ID_cv88; break;
  case QOR_PP_TS_FEATURE_TAG_cv89: Result = QOR_PP_TS__FEATURE_ID_cv89; break;
  case QOR_PP_TS_FEATURE_TAG_cv90: Result = QOR_PP_TS__FEATURE_ID_cv90; break;
  case QOR_PP_TS_FEATURE_TAG_cv91: Result = QOR_PP_TS__FEATURE_ID_cv91; break;
  case QOR_PP_TS_FEATURE_TAG_cv92: Result = QOR_PP_TS__FEATURE_ID_cv92; break;
  case QOR_PP_TS_FEATURE_TAG_cv93: Result = QOR_PP_TS__FEATURE_ID_cv93; break;
  case QOR_PP_TS_FEATURE_TAG_cv94: Result = QOR_PP_TS__FEATURE_ID_cv94; break;
  case QOR_PP_TS_FEATURE_TAG_cv95: Result = QOR_PP_TS__FEATURE_ID_cv95; break;
  case QOR_PP_TS_FEATURE_TAG_cv96: Result = QOR_PP_TS__FEATURE_ID_cv96; break;
  case QOR_PP_TS_FEATURE_TAG_cv97: Result = QOR_PP_TS__FEATURE_ID_cv97; break;
  case QOR_PP_TS_FEATURE_TAG_cv98: Result = QOR_PP_TS__FEATURE_ID_cv98; break;
  case QOR_PP_TS_FEATURE_TAG_cv99: Result = QOR_PP_TS__FEATURE_ID_cv99; break;
  case QOR_PP_TS_FEATURE_TAG_c2pc: Result = QOR_PP_TS__FEATURE_ID_c2pc; break;
  case QOR_PP_TS_FEATURE_TAG_c2sc: Result = QOR_PP_TS__FEATURE_ID_c2sc; break;
  case QOR_PP_TS_FEATURE_TAG_dist: Result = QOR_PP_TS__FEATURE_ID_dist; break;
  case QOR_PP_TS_FEATURE_TAG_dlig: Result = QOR_PP_TS__FEATURE_ID_dlig; break;
  case QOR_PP_TS_FEATURE_TAG_dtls: Result = QOR_PP_TS__FEATURE_ID_dtls; break;
  case QOR_PP_TS_FEATURE_TAG_expt: Result = QOR_PP_TS__FEATURE_ID_expt; break;
  case QOR_PP_TS_FEATURE_TAG_falt: Result = QOR_PP_TS__FEATURE_ID_falt; break;
  case QOR_PP_TS_FEATURE_TAG_flac: Result = QOR_PP_TS__FEATURE_ID_flac; break;
  case QOR_PP_TS_FEATURE_TAG_fwid: Result = QOR_PP_TS__FEATURE_ID_fwid; break;
  case QOR_PP_TS_FEATURE_TAG_haln: Result = QOR_PP_TS__FEATURE_ID_haln; break;
  case QOR_PP_TS_FEATURE_TAG_halt: Result = QOR_PP_TS__FEATURE_ID_halt; break;
  case QOR_PP_TS_FEATURE_TAG_hist: Result = QOR_PP_TS__FEATURE_ID_hist; break;
  case QOR_PP_TS_FEATURE_TAG_hkna: Result = QOR_PP_TS__FEATURE_ID_hkna; break;
  case QOR_PP_TS_FEATURE_TAG_hlig: Result = QOR_PP_TS__FEATURE_ID_hlig; break;
  case QOR_PP_TS_FEATURE_TAG_hngl: Result = QOR_PP_TS__FEATURE_ID_hngl; break;
  case QOR_PP_TS_FEATURE_TAG_hojo: Result = QOR_PP_TS__FEATURE_ID_hojo; break;
  case QOR_PP_TS_FEATURE_TAG_hwid: Result = QOR_PP_TS__FEATURE_ID_hwid; break;
  case QOR_PP_TS_FEATURE_TAG_ital: Result = QOR_PP_TS__FEATURE_ID_ital; break;
  case QOR_PP_TS_FEATURE_TAG_jalt: Result = QOR_PP_TS__FEATURE_ID_jalt; break;
  case QOR_PP_TS_FEATURE_TAG_jp78: Result = QOR_PP_TS__FEATURE_ID_jp78; break;
  case QOR_PP_TS_FEATURE_TAG_jp83: Result = QOR_PP_TS__FEATURE_ID_jp83; break;
  case QOR_PP_TS_FEATURE_TAG_jp90: Result = QOR_PP_TS__FEATURE_ID_jp90; break;
  case QOR_PP_TS_FEATURE_TAG_jp04: Result = QOR_PP_TS__FEATURE_ID_jp04; break;
  case QOR_PP_TS_FEATURE_TAG_kern: Result = QOR_PP_TS__FEATURE_ID_kern; break;
  case QOR_PP_TS_FEATURE_TAG_lfbd: Result = QOR_PP_TS__FEATURE_ID_lfbd; break;
  case QOR_PP_TS_FEATURE_TAG_liga: Result = QOR_PP_TS__FEATURE_ID_liga; break;
  case QOR_PP_TS_FEATURE_TAG_lnum: Result = QOR_PP_TS__FEATURE_ID_lnum; break;
  case QOR_PP_TS_FEATURE_TAG_locl: Result = QOR_PP_TS__FEATURE_ID_locl; break;
  case QOR_PP_TS_FEATURE_TAG_ltra: Result = QOR_PP_TS__FEATURE_ID_ltra; break;
  case QOR_PP_TS_FEATURE_TAG_ltrm: Result = QOR_PP_TS__FEATURE_ID_ltrm; break;
  case QOR_PP_TS_FEATURE_TAG_mark: Result = QOR_PP_TS__FEATURE_ID_mark; break;
  case QOR_PP_TS_FEATURE_TAG_mgrk: Result = QOR_PP_TS__FEATURE_ID_mgrk; break;
  case QOR_PP_TS_FEATURE_TAG_mkmk: Result = QOR_PP_TS__FEATURE_ID_mkmk; break;
  case QOR_PP_TS_FEATURE_TAG_mset: Result = QOR_PP_TS__FEATURE_ID_mset; break;
  case QOR_PP_TS_FEATURE_TAG_nalt: Result = QOR_PP_TS__FEATURE_ID_nalt; break;
  case QOR_PP_TS_FEATURE_TAG_nlck: Result = QOR_PP_TS__FEATURE_ID_nlck; break;
  case QOR_PP_TS_FEATURE_TAG_nukt: Result = QOR_PP_TS__FEATURE_ID_nukt; break;
  case QOR_PP_TS_FEATURE_TAG_onum: Result = QOR_PP_TS__FEATURE_ID_onum; break;
  case QOR_PP_TS_FEATURE_TAG_opbd: Result = QOR_PP_TS__FEATURE_ID_opbd; break;
  case QOR_PP_TS_FEATURE_TAG_ordn: Result = QOR_PP_TS__FEATURE_ID_ordn; break;
  case QOR_PP_TS_FEATURE_TAG_ornm: Result = QOR_PP_TS__FEATURE_ID_ornm; break;
  case QOR_PP_TS_FEATURE_TAG_palt: Result = QOR_PP_TS__FEATURE_ID_palt; break;
  case QOR_PP_TS_FEATURE_TAG_pcap: Result = QOR_PP_TS__FEATURE_ID_pcap; break;
  case QOR_PP_TS_FEATURE_TAG_pkna: Result = QOR_PP_TS__FEATURE_ID_pkna; break;
  case QOR_PP_TS_FEATURE_TAG_pnum: Result = QOR_PP_TS__FEATURE_ID_pnum; break;
  case QOR_PP_TS_FEATURE_TAG_pres: Result = QOR_PP_TS__FEATURE_ID_pres; break;
  case QOR_PP_TS_FEATURE_TAG_psts: Result = QOR_PP_TS__FEATURE_ID_psts; break;
  case QOR_PP_TS_FEATURE_TAG_pwid: Result = QOR_PP_TS__FEATURE_ID_pwid; break;
  case QOR_PP_TS_FEATURE_TAG_qwid: Result = QOR_PP_TS__FEATURE_ID_qwid; break;
  case QOR_PP_TS_FEATURE_TAG_rand: Result = QOR_PP_TS__FEATURE_ID_rand; break;
  case QOR_PP_TS_FEATURE_TAG_rclt: Result = QOR_PP_TS__FEATURE_ID_rclt; break;
  case QOR_PP_TS_FEATURE_TAG_rkrf: Result = QOR_PP_TS__FEATURE_ID_rkrf; break;
  case QOR_PP_TS_FEATURE_TAG_rlig: Result = QOR_PP_TS__FEATURE_ID_rlig; break;
  case QOR_PP_TS_FEATURE_TAG_rtbd: Result = QOR_PP_TS__FEATURE_ID_rtbd; break;
  case QOR_PP_TS_FEATURE_TAG_rtla: Result = QOR_PP_TS__FEATURE_ID_rtla; break;
  case QOR_PP_TS_FEATURE_TAG_rtlm: Result = QOR_PP_TS__FEATURE_ID_rtlm; break;
  case QOR_PP_TS_FEATURE_TAG_ruby: Result = QOR_PP_TS__FEATURE_ID_ruby; break;
  case QOR_PP_TS_FEATURE_TAG_rvrn: Result = QOR_PP_TS__FEATURE_ID_rvrn; break;
  case QOR_PP_TS_FEATURE_TAG_salt: Result = QOR_PP_TS__FEATURE_ID_salt; break;
  case QOR_PP_TS_FEATURE_TAG_sinf: Result = QOR_PP_TS__FEATURE_ID_sinf; break;
  case QOR_PP_TS_FEATURE_TAG_size: Result = QOR_PP_TS__FEATURE_ID_size; break;
  case QOR_PP_TS_FEATURE_TAG_smcp: Result = QOR_PP_TS__FEATURE_ID_smcp; break;
  case QOR_PP_TS_FEATURE_TAG_smpl: Result = QOR_PP_TS__FEATURE_ID_smpl; break;
  case QOR_PP_TS_FEATURE_TAG_ss01: Result = QOR_PP_TS__FEATURE_ID_ss01; break;
  case QOR_PP_TS_FEATURE_TAG_ss02: Result = QOR_PP_TS__FEATURE_ID_ss02; break;
  case QOR_PP_TS_FEATURE_TAG_ss03: Result = QOR_PP_TS__FEATURE_ID_ss03; break;
  case QOR_PP_TS_FEATURE_TAG_ss04: Result = QOR_PP_TS__FEATURE_ID_ss04; break;
  case QOR_PP_TS_FEATURE_TAG_ss05: Result = QOR_PP_TS__FEATURE_ID_ss05; break;
  case QOR_PP_TS_FEATURE_TAG_ss06: Result = QOR_PP_TS__FEATURE_ID_ss06; break;
  case QOR_PP_TS_FEATURE_TAG_ss07: Result = QOR_PP_TS__FEATURE_ID_ss07; break;
  case QOR_PP_TS_FEATURE_TAG_ss08: Result = QOR_PP_TS__FEATURE_ID_ss08; break;
  case QOR_PP_TS_FEATURE_TAG_ss09: Result = QOR_PP_TS__FEATURE_ID_ss09; break;
  case QOR_PP_TS_FEATURE_TAG_ss10: Result = QOR_PP_TS__FEATURE_ID_ss10; break;
  case QOR_PP_TS_FEATURE_TAG_ss11: Result = QOR_PP_TS__FEATURE_ID_ss11; break;
  case QOR_PP_TS_FEATURE_TAG_ss12: Result = QOR_PP_TS__FEATURE_ID_ss12; break;
  case QOR_PP_TS_FEATURE_TAG_ss13: Result = QOR_PP_TS__FEATURE_ID_ss13; break;
  case QOR_PP_TS_FEATURE_TAG_ss14: Result = QOR_PP_TS__FEATURE_ID_ss14; break;
  case QOR_PP_TS_FEATURE_TAG_ss15: Result = QOR_PP_TS__FEATURE_ID_ss15; break;
  case QOR_PP_TS_FEATURE_TAG_ss16: Result = QOR_PP_TS__FEATURE_ID_ss16; break;
  case QOR_PP_TS_FEATURE_TAG_ss17: Result = QOR_PP_TS__FEATURE_ID_ss17; break;
  case QOR_PP_TS_FEATURE_TAG_ss18: Result = QOR_PP_TS__FEATURE_ID_ss18; break;
  case QOR_PP_TS_FEATURE_TAG_ss19: Result = QOR_PP_TS__FEATURE_ID_ss19; break;
  case QOR_PP_TS_FEATURE_TAG_ss20: Result = QOR_PP_TS__FEATURE_ID_ss20; break;
  case QOR_PP_TS_FEATURE_TAG_ssty: Result = QOR_PP_TS__FEATURE_ID_ssty; break;
  case QOR_PP_TS_FEATURE_TAG_stch: Result = QOR_PP_TS__FEATURE_ID_stch; break;
  case QOR_PP_TS_FEATURE_TAG_subs: Result = QOR_PP_TS__FEATURE_ID_subs; break;
  case QOR_PP_TS_FEATURE_TAG_sups: Result = QOR_PP_TS__FEATURE_ID_sups; break;
  case QOR_PP_TS_FEATURE_TAG_swsh: Result = QOR_PP_TS__FEATURE_ID_swsh; break;
  case QOR_PP_TS_FEATURE_TAG_test: Result = QOR_PP_TS__FEATURE_ID_test; break;
  case QOR_PP_TS_FEATURE_TAG_titl: Result = QOR_PP_TS__FEATURE_ID_titl; break;
  case QOR_PP_TS_FEATURE_TAG_tnam: Result = QOR_PP_TS__FEATURE_ID_tnam; break;
  case QOR_PP_TS_FEATURE_TAG_tnum: Result = QOR_PP_TS__FEATURE_ID_tnum; break;
  case QOR_PP_TS_FEATURE_TAG_trad: Result = QOR_PP_TS__FEATURE_ID_trad; break;
  case QOR_PP_TS_FEATURE_TAG_twid: Result = QOR_PP_TS__FEATURE_ID_twid; break;
  case QOR_PP_TS_FEATURE_TAG_unic: Result = QOR_PP_TS__FEATURE_ID_unic; break;
  case QOR_PP_TS_FEATURE_TAG_valt: Result = QOR_PP_TS__FEATURE_ID_valt; break;
  case QOR_PP_TS_FEATURE_TAG_vapk: Result = QOR_PP_TS__FEATURE_ID_vapk; break;
  case QOR_PP_TS_FEATURE_TAG_vatu: Result = QOR_PP_TS__FEATURE_ID_vatu; break;
  case QOR_PP_TS_FEATURE_TAG_vchw: Result = QOR_PP_TS__FEATURE_ID_vchw; break;
  case QOR_PP_TS_FEATURE_TAG_vert: Result = QOR_PP_TS__FEATURE_ID_vert; break;
  case QOR_PP_TS_FEATURE_TAG_vhal: Result = QOR_PP_TS__FEATURE_ID_vhal; break;
  case QOR_PP_TS_FEATURE_TAG_vkna: Result = QOR_PP_TS__FEATURE_ID_vkna; break;
  case QOR_PP_TS_FEATURE_TAG_vkrn: Result = QOR_PP_TS__FEATURE_ID_vkrn; break;
  case QOR_PP_TS_FEATURE_TAG_vpal: Result = QOR_PP_TS__FEATURE_ID_vpal; break;
  case QOR_PP_TS_FEATURE_TAG_vrt2: Result = QOR_PP_TS__FEATURE_ID_vrt2; break;
  case QOR_PP_TS_FEATURE_TAG_vrtr: Result = QOR_PP_TS__FEATURE_ID_vrtr; break;
  case QOR_PP_TS_FEATURE_TAG_zero: Result = QOR_PP_TS__FEATURE_ID_zero; break;
  default: break;
  }
  return Result;
}

}}//qor::textshaping
