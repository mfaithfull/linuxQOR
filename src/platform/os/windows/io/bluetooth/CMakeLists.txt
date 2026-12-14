project(QOR VERSION 0.5.0 DESCRIPTION "QOR Windows Bluetooth Module" LANGUAGES CXX)
set(target winqor_bluetooth)

add_library(${target} SHARED winqor_bluetooth.cpp radiolist.cpp radiocontrol.cpp radioenumerator.cpp winqor_deviceservice.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINDOWSBLUETOOTH PUBLIC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_error winqor_common winqor_devices winqor_api_bthprops winqor_gui winqor_widgets winqor_api_user winqor_api_kernel winqor_api_adv winqor_sharedbootstrap)