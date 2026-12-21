// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <type_traits>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(charsetOfResolvesEachImplementedPage)
{
    qor_pp_assert_that((std::is_same< charset_of< Mib::C >::type, CCodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::ASCII >::type, ASCIICodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::UTF16 >::type, UTF16CodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::UTF32 >::type, UTF32CodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::ISOLatin1 >::type, ISOLatin1CodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::UTF8 >::type, UTF8CodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::ISOLatin2 >::type, ISOLatin2CodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::ISOLatin3 >::type, ISO8859_3CodePage >::value)).isTrue();
    qor_pp_assert_that((std::is_same< charset_of< Mib::ISOLatin4 >::type, ISO8859_4CodePage >::value)).isTrue();
}