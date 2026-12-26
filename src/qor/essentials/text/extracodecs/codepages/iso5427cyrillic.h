// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso5427cyrillic.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO5427CYRILLIC
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO5427CYRILLIC

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO5427CyrillicCodePage : public CodePage< char8_t, Mib::ISO5427Cyrillic >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO5427CyrillicCodePage();
		ISO5427CyrillicCodePage& operator = (const ISO5427CyrillicCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO5427CyrillicCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO5427Cyrillic>
	{
		typedef ISO5427CyrillicCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO5427CYRILLIC