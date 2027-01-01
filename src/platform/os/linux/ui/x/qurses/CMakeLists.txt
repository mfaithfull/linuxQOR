set(target linqor_qurses)

add_library(${target} SHARED
linqor_qurses.cpp
qursesx11.cpp
x11_platform.cpp
pdcdisp.cpp
pdckbd.cpp
pdcscrn.cpp
pdcclip.cpp
pdcsetsc.cpp
pdcgetsc.cpp
pdcutil.cpp
sb.cpp
scrlbox.c)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_LINQURSES
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

# The X11 backend needs the Xt toolkit, Xmu, Xpm, and the Xaw scrollbar widgets;
# FindX11 supplies X11/Xt/Xmu/Xpm, and Xaw is located directly (the legacy build
# links it for the scrollbar widgets in scrlbox.c).
find_package(X11 REQUIRED)
find_library(LINQOR_QURSES_XAW_LIB Xaw)

foreach(_qurses_x11_lib X11_Xt_LIB X11_Xmu_LIB X11_Xpm_LIB LINQOR_QURSES_XAW_LIB)
    if(NOT ${_qurses_x11_lib})
        message(FATAL_ERROR "linqor_qurses needs ${_qurses_x11_lib}: install libxt-dev libxmu-dev libxpm-dev libxaw7-dev")
    endif()
endforeach()

target_include_directories(${target} PRIVATE /usr/include /usr/include/X11)

target_link_libraries(${target} qor_module qor_host qor_current qor_injection qor_error qor_issue qor_qurses
${X11_X11_LIB} ${X11_Xt_LIB} ${X11_Xmu_LIB} ${X11_Xpm_LIB} ${LINQOR_QURSES_XAW_LIB})