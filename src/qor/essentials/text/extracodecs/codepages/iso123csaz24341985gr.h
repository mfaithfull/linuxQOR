// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso123csaz24341985gr.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO123CSAZ24341985GR
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO123CSAZ24341985GR

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO123CSAZ24341985grCodePage : public CodePage< char8_t, Mib::ISO123CSAZ24341985gr >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO123CSAZ24341985grCodePage();
		ISO123CSAZ24341985grCodePage& operator = (const ISO123CSAZ24341985grCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO123CSAZ24341985grCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO123CSAZ24341985gr>
	{
		typedef ISO123CSAZ24341985grCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO123CSAZ24341985GR