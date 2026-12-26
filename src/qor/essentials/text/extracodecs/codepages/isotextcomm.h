// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/isotextcomm.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISOTEXTCOMM
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISOTEXTCOMM

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISOTextCommCodePage : public CodePage< char8_t, Mib::ISOTextComm >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISOTextCommCodePage();
		ISOTextCommCodePage& operator = (const ISOTextCommCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISOTextCommCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISOTextComm>
	{
		typedef ISOTextCommCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISOTEXTCOMM