cmake_minimum_required(VERSION 3.20.0)
project(QOR VERSION 0.5.0 DESCRIPTION "Querysoft Open Runtime" LANGUAGES C CXX)
enable_testing()
set(CMAKE_SUPPRESS_REGENERATION true)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_RTTI ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# One build number for the whole build tree, stamped into generated/buildnumber.h
# and stringized into qor_pp_module_ver_string. The cache entry holds the NEXT
# number to use, so the value advances once per configure rather than once per
# build per target; pin it from CI with -DBUILD_NUMBER=<n>.
if(BUILD_NUMBER MATCHES "^[0-9]+$")
    set(_qor_build_number "${BUILD_NUMBER}")
else()
    set(_qor_build_number 1)
endif()
math(EXPR _qor_next_build_number "${_qor_build_number} + 1")
set(BUILD_NUMBER "${_qor_next_build_number}" CACHE STRING "Next build number stamped into buildnumber.h" FORCE)
set(BUILD_NUMBER "${_qor_build_number}")

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

if(WIN32)
    # Windows has no system OpenGL ES; use ANGLE (Chromium's GLES implementation).
    # Its libGLESv2.dll implements the OpenGL ES 3.0 API surface.
    find_path(ANGLE_INCLUDE_DIR
              NAMES GLES3/gl3.h EGL/egl.h
              PATHS ${CMAKE_SOURCE_DIR}/3rdparty/angle/angle-x64/include
                    "C:/Program Files/angle/include")

    find_library(EGL_LIBRARY
                 NAMES libEGL egl
                 PATHS ${CMAKE_SOURCE_DIR}/3rdparty/angle/angle-x64/lib
                       "C:/Program Files/angle/lib")

    find_library(OPENGLES3_LIBRARY
                 NAMES libGLESv2 GLESv2
                 PATHS ${CMAKE_SOURCE_DIR}/3rdparty/angle/angle-x64/lib
                       "C:/Program Files/angle/lib")

    if(NOT (ANGLE_INCLUDE_DIR AND EGL_LIBRARY AND OPENGLES3_LIBRARY))
        message(FATAL_ERROR "OpenGL ES 3.0 (ANGLE) not found. Install ANGLE or point CMake at it, e.g. -DANGLE_ROOT=C:/angle")
    endif()

    # Wrap the results in an INTERFACE target so any subdirectory can link it:
    add_library(OpenGLES3 INTERFACE)
    target_include_directories(OpenGLES3 INTERFACE ${ANGLE_INCLUDE_DIR})
    target_link_libraries(OpenGLES3 INTERFACE ${EGL_LIBRARY} ${OPENGLES3_LIBRARY})
endif()

# OpenSSL 3.x backs the SecureSocket TLS layer. Mirror the ANGLE shape: locate the
# headers and libssl/libcrypto and wrap them in one INTERFACE target (QorOpenSSL)
# that any subdirectory links by name. Windows prefers a DLL package under
# 3rdparty/openssl/openssl-x64 (or Program Files) resolved through the built-in
# FindOpenSSL, so the imported OpenSSL::SSL/OpenSSL::Crypto targets carry the
# runtime DLLs through the existing $<TARGET_RUNTIME_DLLS> POST_BUILD copies (W3);
# fall back to explicit find_path/find_library when FindOpenSSL can't resolve them.
# Linux uses the system OpenSSL (libssl-dev).
if(WIN32)
    set(_openssl_root "${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64")
    if(EXISTS "${_openssl_root}")
        set(OPENSSL_ROOT_DIR "${_openssl_root}")
        # vcpkg-style layout: release libs in lib/, debug libs in debug/lib/.
        # Pre-seed the per-configuration hints so Debug builds link the debug
        # OpenSSL (matching /MDd) and imported targets carry the right DLLs.
        if(EXISTS "${_openssl_root}/debug/lib")
            set(OPENSSL_SSL_LIBRARY_DEBUG "${_openssl_root}/debug/lib/libssl.lib")
            set(OPENSSL_SSL_LIBRARY_RELEASE "${_openssl_root}/lib/libssl.lib")
            set(OPENSSL_CRYPTO_LIBRARY_DEBUG "${_openssl_root}/debug/lib/libcrypto.lib")
            set(OPENSSL_CRYPTO_LIBRARY_RELEASE "${_openssl_root}/lib/libcrypto.lib")
        endif()
    endif()

    find_package(OpenSSL QUIET)

    if(OPENSSL_FOUND)
        add_library(QorOpenSSL INTERFACE)
        target_link_libraries(QorOpenSSL INTERFACE OpenSSL::SSL OpenSSL::Crypto)
        set(QOR_OPENSSL_LINK "imported-targets")
        message(STATUS "OpenSSL found via FindOpenSSL (imported targets): ${OPENSSL_INCLUDE_DIR}")
    else()
        find_path(OPENSSL_INCLUDE_DIR
                  NAMES openssl/ssl.h
                  PATHS ${_openssl_root}/include
                        "C:/Program Files/OpenSSL/include"
                        "C:/Program Files/OpenSSL-Win64/include"
                        "C:/Program Files/OpenSSL-Win32/include")

        find_library(OPENSSL_SSL_LIBRARY
                     NAMES libssl ssl
                     PATHS ${_openssl_root}/lib
                           "C:/Program Files/OpenSSL/lib"
                           "C:/Program Files/OpenSSL-Win64/lib"
                           "C:/Program Files/OpenSSL-Win32/lib")

        find_library(OPENSSL_CRYPTO_LIBRARY
                     NAMES libcrypto crypto
                     PATHS ${_openssl_root}/lib
                           "C:/Program Files/OpenSSL/lib"
                           "C:/Program Files/OpenSSL-Win64/lib"
                           "C:/Program Files/OpenSSL-Win32/lib")

        if(NOT (OPENSSL_INCLUDE_DIR AND OPENSSL_SSL_LIBRARY AND OPENSSL_CRYPTO_LIBRARY))
            message(FATAL_ERROR "OpenSSL 3.x not found. Install an OpenSSL x64 build under 3rdparty/openssl/openssl-x64 (include/, lib/, bin/) or point CMake at it, e.g. -DOPENSSL_ROOT_DIR=C:/OpenSSL-Win64")
        endif()

        add_library(QorOpenSSL INTERFACE)
        target_include_directories(QorOpenSSL INTERFACE ${OPENSSL_INCLUDE_DIR})
        target_link_libraries(QorOpenSSL INTERFACE ${OPENSSL_SSL_LIBRARY} ${OPENSSL_CRYPTO_LIBRARY})
        set(QOR_OPENSSL_LINK "raw-libraries")
        message(STATUS "OpenSSL found via find_path/find_library (raw libraries): ${OPENSSL_SSL_LIBRARY}; ${OPENSSL_CRYPTO_LIBRARY}")
    endif()
else()
    find_package(OpenSSL REQUIRED)
    add_library(QorOpenSSL INTERFACE)
    target_link_libraries(QorOpenSSL INTERFACE OpenSSL::SSL OpenSSL::Crypto)
    set(QOR_OPENSSL_LINK "imported-targets")
    message(STATUS "OpenSSL found via system FindOpenSSL (imported targets): ${OPENSSL_INCLUDE_DIR}")
endif()

if(MSVC)
    add_link_options(
        $<$<CONFIG:RelWithDebInfo>:/INCREMENTAL:NO>
    )
endif()

add_subdirectory(src)
add_subdirectory(test)
add_subdirectory(examples)
