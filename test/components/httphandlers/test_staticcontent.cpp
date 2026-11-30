// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "sdk/app.h"

#include "src/components/protocols/uri/uribuilder.h"
#include "src/components/protocols/http/request/request.h"
#include "src/components/protocols/http/response/response.h"
#include "src/components/httphandlers/staticcontent.h"

#include <filesystem>
#include <fstream>
#include <string>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols;
using namespace qor::components::protocols::http;
using namespace qor::components::httphandlers;

struct StaticContentSuite{};

static ref_of<HTTPRequest>::type MakeRequest(const std::string& path)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    URIBuilder builder;
    builder.SetHost("www.example.com");
    builder.SetPath(path);
    request->SetURI(builder.Build());
    return request;
}

static std::string TestTag()
{
    static int seq = 0;
    return "qor_staticcontent_" + std::to_string(++seq);
}

static std::filesystem::path MakeWebRoot()
{
    std::filesystem::path root = std::filesystem::temp_directory_path() / TestTag();
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root / "sub");
    std::filesystem::create_directories(root / "css");
    std::ofstream(root / "hello.html") << "<html>hi</html>";
    std::ofstream(root / "css" / "site.css") << "body{}";
    std::ofstream(root / "sub" / "index.html") << "<html>index</html>";
    std::ofstream(root / "secret.txt") << "nope";
    return root;
}

qor_pp_test_suite_case(StaticContentSuite, knownExtensionServes200WithContentType)
{
    std::filesystem::path root = MakeWebRoot();
    StaticContentHandler handler("/static", root.string());
    auto request = MakeRequest("/static/hello.html");
    auto response = new_ref<HTTPResponse>();

    handler.Handle(request, response);

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Type") == "text/html").isTrue();
    qor_pp_assert_that(response->HasBodySource()).isTrue();
    qor_pp_assert_that(response->GetBodySource()->GetSize()
        == std::filesystem::file_size(root / "hello.html")).isTrue();

    std::filesystem::remove_all(root);
}

qor_pp_test_suite_case(StaticContentSuite, missingFileIs404)
{
    std::filesystem::path root = MakeWebRoot();
    StaticContentHandler handler("/static", root.string());
    auto request = MakeRequest("/static/nothere.html");
    auto response = new_ref<HTTPResponse>();

    handler.Handle(request, response);

    qor_pp_assert_that(response->GetStatus() == 404).isTrue();
    qor_pp_assert_that(response->HasBodySource()).isFalse();

    std::filesystem::remove_all(root);
}

qor_pp_test_suite_case(StaticContentSuite, traversalAttemptIs404)
{
    std::filesystem::path root = MakeWebRoot();
    std::string tag = TestTag();
    std::filesystem::path outside = root.parent_path() / tag;
    std::ofstream(outside) << "outside";

    StaticContentHandler handler("/static", (root / "sub").string());
    auto request = MakeRequest("/static/../../" + tag);
    auto response = new_ref<HTTPResponse>();

    handler.Handle(request, response);

    qor_pp_assert_that(response->GetStatus() == 404).isTrue();

    auto encoded = MakeRequest("/static/%2e%2e/%2e%2e/" + tag);
    auto encodedResponse = new_ref<HTTPResponse>();
    handler.Handle(encoded, encodedResponse);
    qor_pp_assert_that(encodedResponse->GetStatus() == 404).isTrue();

    std::filesystem::remove(outside);
    std::filesystem::remove_all(root);
}

qor_pp_test_suite_case(StaticContentSuite, directoryResolvesToIndexHtml)
{
    std::filesystem::path root = MakeWebRoot();
    StaticContentHandler handler("/static", root.string());
    auto request = MakeRequest("/static/sub/");
    auto response = new_ref<HTTPResponse>();

    handler.Handle(request, response);

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Type") == "text/html").isTrue();
    qor_pp_assert_that(response->GetBodySource()->GetSize()
        == std::filesystem::file_size(root / "sub" / "index.html")).isTrue();

    std::filesystem::remove_all(root);
}

qor_pp_test_suite_case(StaticContentSuite, mountPrefixIsStrippedBeforeJoining)
{
    std::filesystem::path root = MakeWebRoot();
    StaticContentHandler handler("/assets", root.string());
    auto request = MakeRequest("/assets/css/site.css");
    auto response = new_ref<HTTPResponse>();

    handler.Handle(request, response);

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Type") == "text/css").isTrue();

    std::filesystem::remove_all(root);
}

qor_pp_test_suite_case(StaticContentSuite, rootMountServesFileDirectly)
{
    std::filesystem::path root = MakeWebRoot();
    StaticContentHandler handler("/", root.string());
    auto request = MakeRequest("/css/site.css");
    auto response = new_ref<HTTPResponse>();

    handler.Handle(request, response);

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Type") == "text/css").isTrue();

    std::filesystem::remove_all(root);
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test Static Content")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test Static Content Module", qor_pp_module_ver_string );
	return QORModule;
}
