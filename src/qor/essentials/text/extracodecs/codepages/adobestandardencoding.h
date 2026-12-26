// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/adobestandardencoding.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ADOBESTANDARDENCODING
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ADOBESTANDARDENCODING

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) AdobeStandardEncodingCodePage : public CodePage< char8_t, Mib::AdobeStandardEncoding >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) AdobeStandardEncodingCodePage();
		AdobeStandardEncodingCodePage& operator = (const AdobeStandardEncodingCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~AdobeStandardEncodingCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::AdobeStandardEncoding>
	{
		typedef AdobeStandardEncodingCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ADOBESTANDARDENCODING