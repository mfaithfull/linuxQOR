set(target QORTest)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

add_executable(QORTest test_main.cpp test_test.cpp test_compiler.cpp
mock/test_mock.cpp mock/test_isvirtual.cpp mock/test_args.cpp
mock/test_array.cpp mock/test_cfuncs.cpp mock/test_classargs.cpp
mock/test_transaction.cpp mock/test_retval.cpp mock/test_regression_arg_count.cpp
mock/test_ref_args.cpp mock/test_overload.cpp mock/test_outparam.cpp
mock/test_optional.cpp mock/test_objectreturn.cpp mock/test_nevercall.cpp
mock/test_mi.cpp mock/test_membermock.cpp mock/test_inparam.cpp
mock/test_filter.cpp mock/test_exception_quality.cpp mock/test_except.cpp
mock/test_dynamic_cast.cpp mock/test_dontcare.cpp mock/test_do.cpp
mock/test_cv_funcs.cpp mock/test_constref_params.cpp
mock/test_com_support_stdcall.cpp mock/test_zombie.cpp
assert/bool.cpp assert/complex.cpp assert/double.cpp assert/float.cpp
assert/int.cpp assert/iterators.cpp assert/map.cpp assert/multimap.cpp
assert/optional.cpp assert/pointers.cpp assert/priority_queue.cpp
assert/set.cpp assert/shared_ptr.cpp assert/span.cpp
assert/stack.cpp assert/string.cpp assert/string_view.cpp
assert/unique_ptr.cpp assert/unordered_map.cpp assert/unordered_multimap.cpp
assert/unordered_set.cpp assert/user_class.cpp assert/user_subject.cpp
assert/weak_ptr.cpp
datastructures/guid.cpp
datastructures/polymorphic.cpp
datastructures/test_fifomap.cpp
framework/host.cpp
factory/test_factory.cpp reference/test_ref.cpp
objectcontext/test_objectcontext.cpp
observer/test_chainlink.cpp observer/test_observer.cpp
delegate/test_delegate.cpp delegate/test_multicastdelegate.cpp framework/test_thread.cpp
interception/test_functioncontext.cpp interception/test_callinterceptor.cpp
interception/test_functioncontextlock.cpp interception/test_parameters.cpp
injection/test_injection.cpp singleton/test_singleton.cpp singleton/test_threadsingleton.cpp
issue/test_issue.cpp error/test_error.cpp framework/test_signals.cpp
reflection/test_reflection.cpp framework/test_pipeline.cpp
framework/test_workflow.cpp application/test_application.cpp
platform/test_filesystem.cpp
framework/task/asyncautoresetevent_tests.cpp
framework/task/asyncgenerator_tests.cpp
framework/task/asynclatch_tests.cpp
framework/task/asyncmanualresetevent_tests.cpp
framework/task/asyncmutex_tests.cpp
framework/task/cancellationtoken_tests.cpp
framework/task/counted.cpp
framework/task/generator_tests.cpp
framework/task/multiproducersequencer_tests.cpp
framework/task/recursivegenerator_tests.cpp
framework/task/sequencebarrier_tests.cpp
framework/task/sharedtask_tests.cpp
framework/task/singleconsumerasyncautoresetevent_tests.cpp
framework/task/singleproducersequencer_tests.cpp
framework/task/syncwait_tests.cpp
framework/task/task_tests.cpp
framework/task/whenallready_tests.cpp
framework/task/whenalltests.cpp
components/threadmemory/test_threadheap.cpp
components/threadmemory/test_stackpage.cpp
components/threadmemory/test_fastbucket.cpp
components/threadmemory/test_fastheap.cpp
components/threadmemory/test_smallobjectpage.cpp
components/threadmemory/test_smallobjectbucket.cpp
components/threadmemory/test_smallobjectheap.cpp
components/pipeline/test_stdinsource.cpp
components/pipeline/test_stdoutsink.cpp
property/test_property.cpp
components/pipeline/test_ifstreamsource.cpp
components/pipeline/test_ofstreamsink.cpp
##components/protocols/http/test_httpfilter.cpp
platform/test_network.cpp
text/test_constbuffer.cpp
text/test_mutablebuffer.cpp
text/test_localstring.cpp
text/test_codestring.cpp
iterators/test_iterators.cpp
text/test_ucs4string.cpp
text/test_ucs2string.cpp
text/test_utf8string.cpp
text/test_utf16string.cpp
text/codec/test_utf16codepage.cpp
text/codec/test_utf8codepage.cpp
text/codec/test_codecvalues.cpp
text/codec/test_codepageregistry.cpp
text/codec/test_utf8codec.cpp
text/codec/test_utf16codec.cpp
text/codec/test_iso_roundtrip.cpp
text/codec/test_isolatin15codepage.cpp
text/codec/test_isolatincyrilliccodepage.cpp
text/codec/test_isolatinarabiccodepage.cpp
text/codec/test_isolatingreekcodepage.cpp
text/codec/test_isolatinhebrewcodepage.cpp
text/codec/test_isolatin5codepage.cpp
text/codec/test_isolatin6codepage.cpp
text/codec/test_isolatin13codepage.cpp
text/codec/test_isolatin14codepage.cpp
text/codec/test_isolatin16codepage.cpp
text/codec/test_windows1250codepage.cpp
text/codec/test_windows1251codepage.cpp
text/codec/test_windows1252codepage.cpp
text/codec/test_windows1253codepage.cpp
text/codec/test_windows1254codepage.cpp
text/codec/test_windows1255codepage.cpp
text/codec/test_windows1256codepage.cpp
text/codec/test_windows1257codepage.cpp
text/codec/test_windows1258codepage.cpp
text/codec/test_windows874codepage.cpp
text/codec/test_koi8rcodepage.cpp
text/codec/test_koi8ucodepage.cpp
text/codec/test_macintoshcodepage.cpp
text/codec/test_tis620codepage.cpp
text/codec/test_ptcp154codepage.cpp
text/codec/test_visciicodepage.cpp
text/codec/test_decmcscodepage.cpp
text/codec/test_utf16codecpage.cpp
text/codec/test_euckrcodepage.cpp
text/codec/test_utf7codecpage.cpp
text/codec/test_utf16becodepage.cpp
text/codec/test_utf32becodepage.cpp
text/codec/test_utf32lecodepage.cpp
text/codec/test_ucs2codepage.cpp
text/codec/test_unicode11codepage.cpp
text/codec/test_unicodeasciicodepage.cpp
text/codec/test_unicodelatin1codepage.cpp
text/codec/test_unicodejapanesocodepage.cpp
text/codec/test_ucs4codepage.cpp
text/codec/test_cesu8codepage.cpp
text/codec/test_unicode11utf7codepage.cpp
text/codec/test_utf7imapcodepage.cpp
text/codec/test_shiftjiscodepage.cpp
text/codec/test_windows31jcodepage.cpp
text/codec/test_eucjpcodepage.cpp
text/codec/test_eucfixwidjapanesecodepage.cpp
text/codec/test_ksc56011987codepage.cpp
text/codec/test_big5codepage.cpp
text/codec/test_gb231280codepage.cpp
text/codec/test_gb2312codepage.cpp
text/codec/test_gbkcodepage.cpp
text/codec/test_gb18030codepage.cpp
text/codec/test_viqrcodepage.cpp
text/codec/test_codepoint.cpp
text/codec/test_charsetof.cpp
text/extracodecs/test_ibm437codepage.cpp
text/extracodecs/test_ibm850codepage.cpp
text/extracodecs/test_ibm852codepage.cpp
text/extracodecs/test_ibm855codepage.cpp
text/extracodecs/test_ibm857codepage.cpp
text/extracodecs/test_ibm860codepage.cpp
text/extracodecs/test_ibm861codepage.cpp
text/extracodecs/test_ibm862codepage.cpp
text/extracodecs/test_ibm863codepage.cpp
text/extracodecs/test_ibm866codepage.cpp
text/extracodecs/test_pc8turkishcodepage.cpp
text/extracodecs/test_ibm864codepage.cpp
text/extracodecs/test_ibm865codepage.cpp
text/extracodecs/test_pc8danishnorwegiancodepage.cpp
text/extracodecs/test_ibm869codepage.cpp
text/extracodecs/test_ibm775codepage.cpp
text/extracodecs/test_ibm037codepage.cpp
text/extracodecs/test_ibm424codepage.cpp
text/extracodecs/test_ibm500codepage.cpp
text/extracodecs/test_ibm1026codepage.cpp
text/extracodecs/test_adobestandardencodingcodepage.cpp
text/extracodecs/test_adobesymbolencodingcodepage.cpp
text/extracodecs/test_ibm038codepage.cpp
text/extracodecs/test_ibm273codepage.cpp
text/extracodecs/test_ibm274codepage.cpp
text/extracodecs/test_ibm275codepage.cpp
text/extracodecs/test_ibm277codepage.cpp
text/extracodecs/test_ibm278codepage.cpp
text/extracodecs/test_ibm280codepage.cpp
text/extracodecs/test_ibm281codepage.cpp
text/extracodecs/test_ibm284codepage.cpp
text/extracodecs/test_ibm285codepage.cpp
text/extracodecs/test_ibm290codepage.cpp
text/extracodecs/test_ibm297codepage.cpp
text/extracodecs/test_ibm420codepage.cpp
text/extracodecs/test_ibm423codepage.cpp
text/extracodecs/test_ibm851codepage.cpp
text/extracodecs/test_ibm868codepage.cpp
text/extracodecs/test_ibm870codepage.cpp
text/extracodecs/test_ibm871codepage.cpp
text/extracodecs/test_ibm880codepage.cpp
text/extracodecs/test_ibm891codepage.cpp
text/extracodecs/test_ibm903codepage.cpp
text/extracodecs/test_ibm904codepage.cpp
text/extracodecs/test_ibm905codepage.cpp
text/extracodecs/test_ibm918codepage.cpp
text/extracodecs/test_ebcdicatdecodepage.cpp
text/extracodecs/test_ebcdicatdeacodepage.cpp
text/extracodecs/test_ebcdiccafrcodepage.cpp
text/extracodecs/test_ebcdicdknopage.cpp
text/extracodecs/test_ebcdicdknoacodepage.cpp
text/extracodecs/test_ebcdicfisepage.cpp
text/extracodecs/test_ebcdicfiseacodepage.cpp
text/extracodecs/test_ebcdicfrpage.cpp
text/extracodecs/test_ebcdicitpage.cpp
text/extracodecs/test_ebcdicptpage.cpp
text/extracodecs/test_ebcdicespage.cpp
text/extracodecs/test_ebcdicesacodepage.cpp
text/extracodecs/test_ebcdicesscodepage.cpp
text/extracodecs/test_ebcdicukcodepage.cpp
text/extracodecs/test_ebcdicuscodepage.cpp
text/extracodecs/test_ibm00924codepage.cpp
text/extracodecs/test_ibm01140codepage.cpp
text/extracodecs/test_ibm01141codepage.cpp
text/extracodecs/test_ibm01142codepage.cpp
text/extracodecs/test_ibm01143codepage.cpp
text/extracodecs/test_ibm01144codepage.cpp
text/extracodecs/test_ibm01145codepage.cpp
text/extracodecs/test_ibm01146codepage.cpp
text/extracodecs/test_ibm01147codepage.cpp
text/extracodecs/test_ibm01148codepage.cpp
text/extracodecs/test_ibm01149codepage.cpp
text/extracodecs/test_ibm1047codepage.cpp
text/extracodecs/test_ibm00858codepage.cpp
text/extracodecs/test_hproroman8codepage.cpp
text/extracodecs/test_isotextcommcodepage.cpp
text/extracodecs/test_iso4unitedkingdomcodepage.cpp
text/extracodecs/test_iso11swedishfonamescodepage.cpp
text/extracodecs/test_iso15italiancodepage.cpp
text/extracodecs/test_iso17spanishcodepage.cpp
text/extracodecs/test_iso21germancodepage.cpp
text/extracodecs/test_iso60norwegian1codepage.cpp
text/extracodecs/test_iso69frenchcodepage.cpp
text/extracodecs/test_iso646basic1983codepage.cpp
text/extracodecs/test_iso2intlrefversioncodepage.cpp
text/extracodecs/test_natsseficodepage.cpp
text/extracodecs/test_natsdanocodepage.cpp
text/extracodecs/test_iso10swedishcodepage.cpp
text/extracodecs/test_iso14jisc6220rocodepage.cpp
text/extracodecs/test_iso16portuguesecodepage.cpp
text/extracodecs/test_iso18greek7oldcodepage.cpp
text/extracodecs/test_iso19latingreekcodepage.cpp
text/extracodecs/test_iso25frenchcodepage.cpp
text/extracodecs/test_iso27latingreek1codepage.cpp
text/extracodecs/test_iso5427cyrilliccodepage.cpp
text/extracodecs/test_iso49iniscodepage.cpp
text/extracodecs/test_iso50inis8codepage.cpp
text/extracodecs/test_iso51iniscyrilliccodepage.cpp
text/extracodecs/test_iso54271981codepage.cpp
text/extracodecs/test_iso5428greekcodepage.cpp
text/extracodecs/test_iso57gb1988codepage.cpp
text/extracodecs/test_iso61norwegian2codepage.cpp
text/extracodecs/test_iso84portuguese2codepage.cpp
text/extracodecs/test_iso85spanish2codepage.cpp
text/extracodecs/test_iso86hungariancodepage.cpp
text/extracodecs/test_iso88greek7codepage.cpp
text/extracodecs/test_iso89asmo449codepage.cpp
text/extracodecs/test_iso90codepage.cpp
text/extracodecs/test_iso111ecmacyrilliccodepage.cpp
text/extracodecs/test_iso121canadian1codepage.cpp
text/extracodecs/test_iso122canadian2codepage.cpp
text/extracodecs/test_iso123csaz24341985grcodepage.cpp
text/extracodecs/test_iso128t101g2codepage.cpp
text/extracodecs/test_iso139csn369103codepage.cpp
text/extracodecs/test_iso141jusib1002codepage.cpp
text/extracodecs/test_iso143iecp271codepage.cpp
text/extracodecs/test_iso146serbiancodepage.cpp
text/extracodecs/test_iso147macedoniancodepage.cpp
text/extracodecs/test_iso150greekccittcodepage.cpp
text/extracodecs/test_iso151cubacodepage.cpp
text/extracodecs/test_iso6937addcodepage.cpp
text/extracodecs/test_iso153gost1976874codepage.cpp
text/extracodecs/test_iso8859suppcodepage.cpp
text/extracodecs/test_iso158lapcodepage.cpp
text/extracodecs/test_iso646danishcodepage.cpp
text/extracodecs/test_usdkcodepage.cpp
text/extracodecs/test_dkuscodepage.cpp
text/extracodecs/test_ksc5636codepage.cpp
text/test_unicode_functions.cpp text/test_fullcase.cpp text/test_collation.cpp text/test_bidi.cpp
text/test_normalize_conformance.cpp text/test_collation_conformance.cpp text/test_collation_contraction.cpp
text/test_sentence_conformance.cpp
text/test_shape_context.cpp text/test_shape_config.cpp text/test_shape_font.cpp
text/test_shape_glyphs.cpp text/test_shape_direct.cpp text/test_shape_breaking.cpp
text/test_shape_other.cpp text/test_shape_goldens.cpp
locale/test_locale.cpp)

# Two-pass CTest discovery: the POST_BUILD step runs the executable in
# --list-tests mode and saves the case names; the next configure reads that
# file and registers one CTest entry per case. On a fresh tree the file does
# not exist yet, so the whole-binary entry is the fallback until the first
# build produces it (CI re-runs configure after the build to pick it up).
set(qor_test_list "${CMAKE_CURRENT_BINARY_DIR}/${target}_tests.txt")

add_custom_command(TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND}
        -DQOR_TEST_EXE=$<TARGET_FILE:${target}>
        -DQOR_TEST_LIST=${qor_test_list}
        -P "${CMAKE_SOURCE_DIR}/cmake/list_tests.cmake"
    COMMENT "Listing ${target} test cases for CTest"
    VERBATIM
)

if(EXISTS "${qor_test_list}")
    file(STRINGS "${qor_test_list}" qor_test_names)
    foreach(qor_name IN LISTS qor_test_names)
        string(REPLACE "::" "." qor_test_cname "${qor_name}")
        add_test(NAME ${target}.${qor_test_cname} COMMAND ${target} ${qor_name})
    endforeach()
else()
    add_test(NAME ${target} COMMAND ${target})
endif()

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")

target_compile_definitions(QORTest PRIVATE CONSOLE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH}
QOR_TEST_TLS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/tls"
QOR_TEST_SHAPING_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")

if(CMAKE_SYSTEM_NAME MATCHES Linux)
target_link_libraries(QORTest qor_compiler qor_host
qor_thread qor_interception qor_injection qor_sync qor_text qor_codec qor_extracodecs qor_unicode qor_issue qor_error qor_locale qor_reporting qor_signals
qor_pipeline qor_workflow qor_role qor_application qor_filesystem
qor_task qor_threadmemory qor_platform qor_stdinsource qor_stdoutsink
qor_console linqor_filesystem linqor_thread linqor_process uring linqor_console qor_stdfstreamconnector
qor_stdifstreamsource qor_stdofstreamsink qor_sockets linqor_sockets qor_log qor_loghandler qor_logaggregator
qor_stringsource qor_base64encodefilter qor_stringsink qor_base64decodefilter
qor_textshaping qor_textsegment qor_bidi)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
target_link_libraries(QORTest qor_compiler qor_host
qor_thread qor_interception qor_injection qor_sync qor_reporting qor_text qor_codec qor_extracodecs qor_unicode qor_issue qor_error qor_locale qor_signals
qor_pipeline qor_workflow qor_role qor_application qor_filesystem
qor_task qor_threadmemory qor_platform qor_stdinsource qor_stdoutsink
qor_console winqor_api_kernel winqor_api_winsock2 winqor_filesystem winqor_thread winqor_process winqor_console winqor_common qor_stdfstreamconnector
qor_stdifstreamsource qor_stdofstreamsink qor_sockets qor_log qor_loghandler qor_logaggregator
qor_stringsource qor_base64encodefilter qor_stringsink qor_base64decodefilter winqor_sockets
qor_textshaping qor_textsegment qor_bidi)
endif()

if (WIN32)
  add_custom_command(
    TARGET QORTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:QORTest> $<TARGET_FILE_DIR:QORTest>
    COMMAND_EXPAND_LISTS
  )
  if(EXISTS "${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64")
    add_custom_command(
      TARGET QORTest POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              $<IF:$<CONFIG:Debug>,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/debug/bin/libssl-3-x64.dll,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/bin/libssl-3-x64.dll>
              $<IF:$<CONFIG:Debug>,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/debug/bin/libcrypto-3-x64.dll,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/bin/libcrypto-3-x64.dll>
              $<TARGET_FILE_DIR:QORTest>
      COMMAND_EXPAND_LISTS
    )
  endif()
endif ()

add_subdirectory(operational)
add_subdirectory(filesystem)
add_subdirectory(ui)
add_subdirectory(pipeline)
add_subdirectory(argparse)
add_subdirectory(components/formats)
add_subdirectory(tef)
add_subdirectory(frozen)
add_subdirectory(dio)
add_subdirectory(uri)
add_subdirectory(mpl)
add_subdirectory(framework/parallel/signaltree)
add_subdirectory(framework/parallel/workitem)
add_subdirectory(components/protocols/yaml)
add_subdirectory(components/protocols/yaml/generator)
add_subdirectory(components/protocols/http)
add_subdirectory(components/protocols/jip)
add_subdirectory(components/protocols/obex)
add_subdirectory(components/httphandlers)
add_subdirectory(components/io/network/clients/http)
add_subdirectory(framework/data/mime)
if(WIN32)
add_subdirectory(components/io/pipes)
add_subdirectory(devices)
add_subdirectory(framework/io/bluetooth)
add_subdirectory(platform/os/windows/io/bluetooth)
add_subdirectory(platform/os/windows/io/network)
add_subdirectory(framework/io/network/bth_echo)
endif()
