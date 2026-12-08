project(QOR VERSION 0.5.0 DESCRIPTION "QOR Win32 Setup API Module" LANGUAGES CXX)
set(target winqor_api_setup)

add_library(${target} SHARED winqor_api_setup.cpp
apilog.cpp
backuprestore.cpp
classdriver.cpp
devinfo.cpp
devinterface.cpp
devprop.cpp
diskspace.cpp
errdialogs.cpp
filelog.cpp
filequeue.cpp
infinfo.cpp
infparse.cpp
infsection.cpp
infsource.cpp
infutils.cpp
oemcabinet.cpp
sourcelist.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINAPISETUP PUBLIC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_error qor_issue winqor_api_kernel winqor_sharedbootstrap setupapi)