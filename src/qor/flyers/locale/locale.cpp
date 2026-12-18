// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/locale/locale.md

#include "src/configuration/configuration.h"

#include "locale.h"

namespace qor {

    Locale::Locale() : Flyer<Locale, BaseLocale>()
    {
        Push();
    }

    Locale::Locale(const char* name) : Flyer<Locale, BaseLocale>(), m_locale(name)
    {
        Push();
    }

    Locale::Locale(const std::string& name) : Flyer<Locale, BaseLocale>(), m_locale(name)
    {
        Push();
    }

    Locale::~Locale()
    {
        Pop();
    }

    std::string Locale::name() const
    {
        return m_locale.name();
    }

    bool Locale::operator==(const Locale& other) const
    {
        return m_locale == other.m_locale;
    }

    bool Locale::operator!=(const Locale& other) const
    {
        return m_locale != other.m_locale;
    }

    Locale::operator const std::locale&() const
    {
        return m_locale;
    }

}//qor