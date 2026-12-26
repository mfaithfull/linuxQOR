// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/usdk.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_USDK
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_USDK

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) USDKCodePage : public CodePage< char8_t, Mib::USDK >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) USDKCodePage();
		USDKCodePage& operator = (const USDKCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~USDKCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::USDK>
	{
		typedef USDKCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_USDK