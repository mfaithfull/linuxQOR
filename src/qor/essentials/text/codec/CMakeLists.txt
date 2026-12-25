set(target qor_codec)

add_library(${target} SHARED
qor_codec.cpp
codepageregistry.cpp
codepages.cpp
codepages/c.cpp
codepages/ascii.cpp
codepages/utf16.cpp
codepages/utf32.cpp
codepages/isolatin1.cpp
codepages/utf8.cpp
codepages/isolatin2.cpp
codepages/iso8859-3.cpp
codepages/iso8859-4.cpp
codepages/isolatin15.cpp
codepages/utf16le.cpp
codepages/euckr.cpp
codepages/utf7.cpp
codepages/isolatincyrillic.cpp
codepages/isolatinarabic.cpp
codepages/isolatingreek.cpp
codepages/isolatinhebrew.cpp
codepages/isolatin5.cpp
codepages/isolatin6.cpp
codepages/isolatin13.cpp
codepages/isolatin14.cpp
codepages/isolatin16.cpp
codepages/windows1250.cpp
codepages/windows1251.cpp
codepages/windows1252.cpp
codepages/windows1253.cpp
codepages/windows1254.cpp
codepages/windows1255.cpp
codepages/windows1256.cpp
codepages/windows1257.cpp
codepages/windows1258.cpp
codepages/windows874.cpp
codepages/koi8r.cpp
codepages/koi8u.cpp
codepages/macintosh.cpp
codepages/tis620.cpp
codepages/ptcp154.cpp
codepages/viscii.cpp
codepages/decmcs.cpp
codepages/utf16be.cpp
codepages/utf32be.cpp
codepages/utf32le.cpp
codepages/ucs2.cpp
codepages/unicode11.cpp
codepages/unicodeascii.cpp
codepages/unicodelatin1.cpp
codepages/unicodejapanese.cpp
codepages/ucs4.cpp
codepages/cesu8.cpp
codepages/unicode11utf7.cpp
codepages/utf7imap.cpp
codepages/shiftjis.cpp
codepages/windows31j.cpp
codepages/eucjp.cpp
codepages/eucfixwidjapanese.cpp
codepages/ksc56011987.cpp
codepages/big5.cpp
codepages/gb231280.cpp
codepages/gb2312.cpp
	codepages/gbk.cpp
	codepages/gb18030.cpp
	codepages/viqr.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_CODEC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_reporting)