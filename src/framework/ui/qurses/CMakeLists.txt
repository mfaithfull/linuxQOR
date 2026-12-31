project(QOR VERSION 0.0.1 DESCRIPTION "QOR UI Qurses" LANGUAGES CXX)
set(target qor_qurses)

add_library(${target} SHARED
qor_qurses.cpp
qursesfeature.cpp
core/addch.cpp
core/addchstr.cpp
core/addstr.cpp
core/attr.cpp
core/beep.cpp
core/bkgd.cpp
core/border.cpp
core/clear.cpp
core/color.cpp
core/debug.cpp
core/delch.cpp
core/deleteln.cpp
core/getch.cpp
core/getstr.cpp
core/getyx.cpp
core/inch.cpp
core/inchstr.cpp
core/initscr.cpp
core/inopts.cpp
core/insch.cpp
core/insstr.cpp
core/instr.cpp
core/kernel.cpp
core/keyname.cpp
core/mouse.cpp
core/move.cpp
core/outopts.cpp
core/overlay.cpp
core/pad.cpp
core/panel.cpp
core/printw.cpp
core/refresh.cpp
core/scanw.cpp
core/scr_dump.cpp
core/screen.cpp
core/scroll.cpp
core/slk.cpp
core/termattr.cpp
core/touch.cpp
core/util.cpp
core/window.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_QURSES
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_error qor_injection)