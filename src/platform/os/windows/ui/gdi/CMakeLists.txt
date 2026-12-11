set(target winqor_gdi)

add_library(${target} SHARED winqor_gdi.cpp
displaydevices.cpp
gdiobjects/bitmap.cpp
gdiobjects/brush.cpp
gdiobjects/colourspace.cpp
gdiobjects/cursor.cpp
gdiobjects/devicecontext.cpp
gdiobjects/enhmetadc.cpp
gdiobjects/enhmetafile.cpp
gdiobjects/font.cpp
gdiobjects/gdiobject.cpp
gdiobjects/icon.cpp
gdiobjects/memdevicecontext.cpp
gdiobjects/metadc.cpp
gdiobjects/metafile.cpp
gdiobjects/palette.cpp
gdiobjects/pen.cpp
gdiobjects/region.cpp
)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINGDI
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_error qor_issue qor_thread qor_current
qor_interception winqor_api_kernel winqor_api_user winqor_api_gdi winqor_api_opengl winqor_common winqor_sharedbootstrap)
