set(target winqor_widgets)

add_library(${target} SHARED winqor_widgets.cpp
windows/a_h/animation.cpp
windows/a_h/button.cpp
windows/a_h/combobox.cpp
windows/a_h/comboboxex.cpp
windows/a_h/datetimepicker.cpp
windows/a_h/desktop.cpp
windows/a_h/dialog.cpp
windows/a_h/edit.cpp
windows/a_h/flatscrollbar.cpp
windows/a_h/header.cpp
windows/i_m/listbox.cpp
windows/i_m/messagebox.cpp
windows/i_m/mdiclient.cpp
windows/s_s/scrollbar.cpp
windows/s_s/static.cpp
controllers/a_h/animationcontroller.cpp
controllers/a_h/buttoncontroller.cpp
controllers/a_h/caret.cpp
controllers/a_h/comboboxcontroller.cpp
controllers/a_h/editcontroller.cpp
controllers/i_m/listboxcontroller.cpp
controllers/i_m/mdiclientcontroller.cpp
controllers/s_s/scrollbarcontroller.cpp
controllers/s_s/staticcontroller.cpp
factories/classstyle.cpp
factories/dialogbuilder.cpp
factories/menubuilder.cpp
factories/windowclass.cpp
factories/windowclassregistration.cpp
factories/windowfactory.cpp
factories/windowstyle.cpp
)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WINWIDGETS
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_error qor_issue qor_thread qor_current
qor_interception winqor_api_kernel winqor_api_user winqor_api_gdi winqor_gui winqor_gdi winqor_common winqor_sharedbootstrap)