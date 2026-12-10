project(QOR VERSION 0.5.0 DESCRIPTION "QOR Win32 Bluetooth Props API Module" LANGUAGES CXX)
set(target winqor_api_bthprops)

add_library(${target} SHARED winqor_api_bthprops.cpp
radio.cpp
discovery.cpp
management.cpp
authentication.cpp
service.cpp
servicemgmt.cpp
selection.cpp
utility.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINDOWSAPITHPROPS PUBLIC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

# bthprops.cpl is bound at runtime through GetProcAddress (qor_pp_useswinapi in
# radio.cpp), so there is no import library and no build-time dependency on
# Bthprops.lib. The module bootstrap (winqor_api_bthprops.cpp) loads bthprops.cpl
# once so the bindings resolve; listing Bthprops.lib on the link line would be
# stripped by the linker and the DLL would never load. winqor_api_kernel is a link
# dependency because Win32ErrorHandler (the call-site exception filter every wrapper
# runs under) lives there.
target_link_libraries(${target} qor_module qor_error qor_issue winqor_api_kernel winqor_sharedbootstrap)