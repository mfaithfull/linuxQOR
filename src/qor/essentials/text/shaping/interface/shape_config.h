// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_config.md

#ifndef QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_CONFIG
#define QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_CONFIG

#include "src/configuration/configuration.h"

#include "../definitions.h"

namespace qor{ namespace textshaping{

	class qor_pp_module_interface(QOR_TEXTSHAPING) ShapeConfig
	{
	public:

		ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, TS_allocator_function *Allocator, void *AllocatorData);
		ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, TS_allocator_function *Allocator, void *AllocatorData, TS_uid *Uid);
		ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, void *Memory);
		ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, void *Memory, TS_uid *Uid);

		ShapeConfig(const ShapeConfig & src) = delete;
		ShapeConfig & operator =(const ShapeConfig & src) = delete;

		ShapeConfig(ShapeConfig && src) noexcept;
		ShapeConfig & operator =(ShapeConfig && src) noexcept;

		~ShapeConfig();

		static int SizeOf(TS_font *Font, TS_script Script, TS_language Language);
		static int SizeOf2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector);

		void Uid(TS_uid *Uid);

		void CompressBufferSizes(int *MaximumOutputSize, int *ScratchSize);
		TS_shape_config *Compress(void *ScratchMemory, void *OutputMemory, int OutputCapacity, int *OutputSize);

		TS_shape_config *Config() const;

	private:

		TS_shape_config *m_config;
	};

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_CONFIG