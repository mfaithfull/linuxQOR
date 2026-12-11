project(QOR VERSION 0.5.0 DESCRIPTION "QOR Windows Devices Module" LANGUAGES CXX)
set(target winqor_devices)

add_library(${target} SHARED winqor_devices.cpp regkey.cpp deviceinfolist.cpp deviceinfo.cpp deviceinterface.cpp driverinfo.cpp inffile.cpp filequeue.cpp diskspace.cpp filelog.cpp classimagelist.cpp classinfo.cpp sourcelist.cpp apilog.cpp driverstore.cpp oemmedia.cpp devicemanager.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINDOWSDEVICES PUBLIC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_error winqor_common winqor_api_registry winqor_api_setup winqor_gui winqor_gdi)