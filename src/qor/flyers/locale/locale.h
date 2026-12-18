// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/locale/locale.md

#ifndef QOR_PP_H_SRC_QOR_FLYERS_LOCALE_LOCALE
#define QOR_PP_H_SRC_QOR_FLYERS_LOCALE_LOCALE

#include "src/configuration/configuration.h"

#include <locale>
#include <string>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/reference.h"
#include "src/qor/memory/reference/newref.h"
#include "src/qor/flyers/interception/flyer.h"

namespace qor {

    class BaseLocale
    {
    public:
        BaseLocale() = default;
        virtual ~BaseLocale() = default;
    };

    class qor_pp_module_interface(QOR_LOCALE) Locale;

    constexpr GUID LocaleGUID = {0xcd596fb5, 0x989d, 0x4b2c, {0xa1, 0x43, 0x0f, 0x7f, 0x29, 0xc8, 0xb9, 0x32}};
    qor_pp_declare_guid_of(Locale, LocaleGUID);
    qor_pp_declare_ref_of(Locale, FlyerRef);

    class qor_pp_module_interface(QOR_LOCALE) Locale : public Flyer<Locale, BaseLocale>
    {
    public:
        Locale();
        Locale(const char* name);
        Locale(const std::string& name);
        virtual ~Locale();

        std::string name() const;

        bool operator==(const Locale& other) const;
        bool operator!=(const Locale& other) const;

        operator const std::locale&() const;

    private:
        std::locale m_locale;
    };

}//qor

#endif//QOR_PP_H_SRC_QOR_FLYERS_LOCALE_LOCALE