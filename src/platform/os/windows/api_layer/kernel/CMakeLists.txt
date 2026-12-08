project(QOR VERSION 0.5.0 DESCRIPTION "QOR Win32 Kernel Module" LANGUAGES CXX)
set(target winqor_api_kernel)

add_library(${target} SHARED winqor_api_kernel.cpp kconsole.cpp  kerrorhandling.cpp kdll.cpp khandle.cpp kio.cpp sync.cpp kfile.cpp
kpipe.cpp errorhandler.cpp expectederrorhandler.cpp process.cpp strings.cpp
kheap.cpp kenviron.cpp kfileapi.cpp kfind.cpp kfiber.cpp kjob.cpp knuma.cpp kprocess.cpp kthread.cpp kthreadpool.cpp ktls.cpp)


include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINAPI PUBLIC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_error qor_issue winqor_sharedbootstrap)
