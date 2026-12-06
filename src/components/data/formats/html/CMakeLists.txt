set(target qor_html)

add_library(${target} SHARED
    collections/domstringmap.cpp
    collections/domtokenlist.cpp
    collections/htmlcollection.cpp
    collections/namednodemap.cpp
    collections/nodelist.cpp
    collections/stylesheetlist.cpp
    css/cssstyledeclaration.cpp
    css/cssstylesheet.cpp
    html.cpp
    elements/anchor.cpp
    elements/elementfactory.cpp
    elements/form.cpp
    elements/htmlelement.cpp
    elements/img.cpp
    elements/input.cpp
    elements/media.cpp
    elements/option.cpp
    elements/script.cpp
    elements/select.cpp
    elements/table.cpp
    elements/textarea.cpp
    events/eventlistener.cpp
    events/eventtarget.cpp
    model/attr.cpp
    model/document.cpp
    model/domparser.cpp
    model/element.cpp
    model/node.cpp
    ranges/range.cpp
    ranges/selection.cpp
    selectors/matcher.cpp
    traversal/nodeiterator.cpp
    traversal/treewalker.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_HTML
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_error qor_sgml qor_signals qor_css qor_text)
