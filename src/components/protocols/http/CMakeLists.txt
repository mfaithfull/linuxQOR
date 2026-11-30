set(target qor_http)

add_library(${target} SHARED
qor_http.cpp
protocol.cpp
server/httpservicefilter.cpp
server/handler/handlerregistry.cpp
client/requestsource/source.cpp
client/responsesink/sink.cpp
client/requestgenerator/requestgenerator.cpp
request/request.cpp
response/bodysource.cpp
client/requestgenerator/context.cpp
client/requestgenerator/state.cpp
server/requestparser/requestparser.cpp
server/requestparser/uri/authoritytoken.cpp
server/requestparser/dec_octettoken.cpp
server/requestparser/field/field_contenttoken.cpp
server/requestparser/field/field_linetoken.cpp
server/requestparser/field/field_valuetoken.cpp
server/requestparser/field/field_vchartoken.cpp
server/requestparser/uri/heir_parttoken.cpp
server/requestparser/hosttoken.cpp
server/requestparser/ipv4addresstoken.cpp
server/requestparser/uri/path_abemptytoken.cpp
server/requestparser/uri/path_rootlesstoken.cpp
server/requestparser/pchartoken.cpp
server/requestparser/pct_encodedtoken.cpp
server/requestparser/uri/porttoken.cpp
server/requestparser/protocol/protocolnametoken.cpp
server/requestparser/protocol/protocoltoken.cpp
server/requestparser/uri/querytoken.cpp
server/requestparser/reg_nametoken.cpp
server/requestparser/request_linetoken.cpp
server/requestparser/request_bodytoken.cpp
server/requestparser/requesttoken.cpp
server/requestparser/uri/schemetoken.cpp
server/requestparser/uri/segment_nztoken.cpp
server/requestparser/uri/segmenttoken.cpp
server/requestparser/sub_delimstoken.cpp
server/requestparser/targettoken.cpp
server/requestparser/nodes/tokennode.cpp
server/requestparser/tokentoken.cpp
server/requestparser/unreservedtoken.cpp
server/requestparser/uri/uri_absolute_formtoken.cpp
server/requestparser/uri/uri_absolute_pathtoken.cpp
server/requestparser/uri/uri_asterisk_formtoken.cpp
server/requestparser/uri/uri_authority_formtoken.cpp
server/requestparser/uri/uri_origin_formtoken.cpp
server/requestparser/userinfotoken.cpp
client/responseparser/versiontoken.cpp
client/responseparser/status_codetoken.cpp
client/responseparser/reason_phrasetoken.cpp
client/responseparser/status_linetoken.cpp
client/responseparser/bodytoken.cpp
client/responseparser/responsetoken.cpp
server/responsegenerator/responsegenerator.cpp
)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_HTTP
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_current qor_sync qor_injection
qor_parser qor_uri)
