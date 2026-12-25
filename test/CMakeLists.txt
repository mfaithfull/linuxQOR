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
text/test_unicode_functions.cpp text/test_fullcase.cpp text/test_collation.cpp text/test_bidi.cpp
text/test_normalize_conformance.cpp text/test_collation_conformance.cpp text/test_collation_contraction.cpp
text/test_sentence_conformance.cpp
text/test_shape_context.cpp text/test_shape_config.cpp text/test_shape_font.cpp
text/test_shape_glyphs.cpp text/test_shape_direct.cpp text/test_shape_breaking.cpp
text/test_shape_other.cpp text/test_shape_goldens.cpp
locale/test_locale.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")

target_compile_definitions(QORTest PRIVATE CONSOLE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH}
QOR_TEST_TLS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/tls"
QOR_TEST_SHAPING_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")

if(CMAKE_SYSTEM_NAME MATCHES Linux)
target_link_libraries(QORTest qor_compiler qor_host
qor_thread qor_interception qor_injection qor_sync qor_text qor_codec qor_unicode qor_issue qor_error qor_locale qor_reporting qor_signals
qor_pipeline qor_workflow qor_role qor_application qor_filesystem
qor_task qor_threadmemory qor_platform qor_stdinsource qor_stdoutsink
qor_console linqor_filesystem linqor_thread linqor_process uring linqor_console qor_stdfstreamconnector
qor_stdifstreamsource qor_stdofstreamsink qor_sockets linqor_sockets qor_log qor_loghandler qor_logaggregator
qor_stringsource qor_base64encodefilter qor_stringsink qor_base64decodefilter
qor_textshaping qor_textsegment qor_bidi)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
target_link_libraries(QORTest qor_compiler qor_host
qor_thread qor_interception qor_injection qor_sync qor_reporting qor_text qor_codec qor_unicode qor_issue qor_error qor_locale qor_signals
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
