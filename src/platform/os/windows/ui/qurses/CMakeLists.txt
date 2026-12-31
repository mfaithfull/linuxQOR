set(target winqor_qurses)

add_library(${target} SHARED
winq_qurses.cpp
qurseswin.cpp
wincon_platform.cpp
pdcdisp.cpp
pdckbd.cpp
pdcscrn.cpp
pdcclip.cpp
pdcsetsc.cpp
pdcgetsc.cpp
pdcutil.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINQURSES
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_current qor_injection qor_error qor_issue qor_qurses
winqor_common winqor_sharedbootstrap winqor_console user32 advapi32)