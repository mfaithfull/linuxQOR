// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ksc5636.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_KSC5636
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_KSC5636

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) KSC5636CodePage : public CodePage< char8_t, Mib::KSC5636 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) KSC5636CodePage();
		KSC5636CodePage& operator = (const KSC5636CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~KSC5636CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::KSC5636>
	{
		typedef KSC5636CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_KSC5636