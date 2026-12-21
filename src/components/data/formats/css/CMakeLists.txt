set(target qor_css)

add_library(${target} SHARED css.cpp parser/tokenizerfilter.cpp
    parser/selectorparser.cpp
    parser/componentvalueparser.cpp
    parser/atrulespecialize.cpp
    model/componentvalue.cpp
    model/stylesheet.cpp
    parser/states/_3/declaration.cpp
    parser/states/_2/declarationlist.cpp
    parser/states/_2/qualifiedrule.cpp
    parser/states/_2/atrule.cpp
    parser/states/_1/stylesheet.cpp
    parser/states/_1/declarationlist.cpp
    generator/states/_text.cpp
    generator/states/_declaration.cpp
    generator/states/_qualifiedrule.cpp
    generator/states/_atrule.cpp
    generator/states/_stylesheet.cpp
    generator/states/_declarationlist.cpp
    generator/states/_componentvalue.cpp
    cssparse.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_CSS
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_current qor_sync qor_injection 
qor_workflow qor_pipeline qor_parser qor_issue qor_error qor_log qor_generator 
qor_unicodetextfilter qor_stringsource qor_parsersink qor_generatorsource qor_stringsink
qor_text qor_codec)
