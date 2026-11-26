// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <stdexcept>
#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/components/protocols/uri/uri.h"
#include "src/components/protocols/uri/uribuilder.h"
#include "src/components/protocols/uri/uriescape.h"
#include "src/components/protocols/uri/urischeme.h"
#include "src/components/protocols/uri/urihost.h"

using namespace qor::components::protocols;

qor_pp_test_case(canBuildAbsoluteHttpUri)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("www.example.com").SetPath("/index.html");
    qor_pp_assert_that(builder.Build().ToString()).isEqualTo("http://www.example.com/index.html");
}

qor_pp_test_case(schemeIsNormalizedToLowercase)
{
    URIBuilder builder;
    builder.SetScheme("HTTP").SetHost("example.com");
    qor_pp_assert_that(builder.Build().ToString()).isEqualTo("http://example.com");
}

qor_pp_test_case(defaultPortIsOmittedFromToString)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPort(80).SetPath("/x");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.ToString()).isEqualTo("http://example.com/x");
    qor_pp_assert_that(uri.IsDefaultPort()).isTrue();
}

qor_pp_test_case(nonDefaultPortIsIncluded)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPort(8080).SetPath("/x");
    qor_pp_assert_that(builder.Build().ToString()).isEqualTo("http://example.com:8080/x");
}

qor_pp_test_case(userInfoAndFragmentRoundTrip)
{
    URIBuilder builder;
    builder.SetScheme("https").SetUserInfo("user", "p@ss").SetHost("example.com").SetPath("/a").SetFragment("sec tion");
    qor_pp_assert_that(builder.Build().ToString()).isEqualTo("https://user:p%40ss@example.com/a#sec%20tion");
}

qor_pp_test_case(ipv6HostIsBracketedInToString)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("2001:db8::1").SetPath("/x");
    qor_pp_assert_that(builder.Build().ToString()).isEqualTo("http://[2001:db8::1]/x");
}

qor_pp_test_case(hostTypeDetection)
{
    qor_pp_assert_that(static_cast<int>(URIHost::CheckHostName("192.168.0.1"))).isEqualTo(static_cast<int>(URIHostNameType::IPV4));
    qor_pp_assert_that(static_cast<int>(URIHost::CheckHostName("example.com"))).isEqualTo(static_cast<int>(URIHostNameType::Dns));
    qor_pp_assert_that(static_cast<int>(URIHost::CheckHostName("host"))).isEqualTo(static_cast<int>(URIHostNameType::Basic));
    qor_pp_assert_that(static_cast<int>(URIHost::CheckHostName("2001:db8::1"))).isEqualTo(static_cast<int>(URIHostNameType::IPv6));
    qor_pp_assert_that(static_cast<int>(URIHost::CheckHostName("[v1.abc]"))).isEqualTo(static_cast<int>(URIHostNameType::IPvFuture));
    qor_pp_assert_that(static_cast<int>(URIHost::CheckHostName("bad host!"))).isEqualTo(static_cast<int>(URIHostNameType::Unknown));
}

qor_pp_test_case(invalidSchemeThrows)
{
    URIBuilder builder;
    builder.SetScheme("1http").SetHost("example.com");
    bool thrown = false;
    try { builder.Build(); } catch(const std::invalid_argument&) { thrown = true; }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(invalidPortThrows)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPort(70000);
    bool thrown = false;
    try { builder.Build(); } catch(const std::invalid_argument&) { thrown = true; }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(invalidHostThrows)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("2001:db8:::1");
    bool thrown = false;
    try { builder.Build(); } catch(const std::invalid_argument&) { thrown = true; }
    qor_pp_assert_that(thrown).isTrue();
}

qor_pp_test_case(dotSegmentsAreRemovedFromPath)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPath("/a/b/../c/./d");
    qor_pp_assert_that(builder.Build().GetPath()).isEqualTo("/a/c/d");
}

qor_pp_test_case(pathSpacesArePercentEscaped)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPath("/my file");
    qor_pp_assert_that(builder.Build().GetPath()).isEqualTo("/my%20file");
}

qor_pp_test_case(existingPercentEncodingsArePreserved)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPath("/a%20b");
    qor_pp_assert_that(builder.Build().GetPath()).isEqualTo("/a%20b");
}

qor_pp_test_case(getComponentsReturnsRequestedParts)
{
    URIBuilder builder;
    builder.SetScheme("http").SetUserInfo("user", "pw").SetHost("example.com").SetPort(8080)
           .SetPath("/a/b").SetQuery("q=1").SetFragment("f");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.GetComponents(URIComponents::Scheme)).isEqualTo("http");
    qor_pp_assert_that(uri.GetComponents(URIComponents::Scheme | URIComponents::KeepDelimiter)).isEqualTo("http:");
    qor_pp_assert_that(uri.GetComponents(URIComponents::PathAndQuery)).isEqualTo("/a/b?q=1");
    qor_pp_assert_that(uri.GetComponents(URIComponents::HttpRequestUrl)).isEqualTo("http://example.com:8080/a/b?q=1");
    qor_pp_assert_that(uri.GetComponents(URIComponents::HostAndPort)).isEqualTo("example.com:8080");
    qor_pp_assert_that(uri.GetComponents(URIComponents::AbsoluteUri)).isEqualTo("http://user:pw@example.com:8080/a/b?q=1#f");
}

qor_pp_test_case(unescapedFormatDecodesEscapes)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPath("/my file");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.ToString(URIFormat::Unescaped)).isEqualTo("http://example.com/my file");
}

qor_pp_test_case(safeUnescapedKeepsReservedEscaped)
{
    URIBuilder builder;
    builder.SetScheme("http").SetHost("example.com").SetPath("/a%2Fb");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.ToString(URIFormat::SafeUnescaped)).isEqualTo("http://example.com/a%2Fb");
    qor_pp_assert_that(uri.ToString(URIFormat::Unescaped)).isEqualTo("http://example.com/a/b");
}

qor_pp_test_case(resolveRelativeAgainstBase)
{
    URIBuilder baseBuilder;
    baseBuilder.SetScheme("http").SetHost("a.example.com").SetPath("/b/c/d");
    URI base = baseBuilder.Build();

    URIBuilder refBuilder;
    refBuilder.SetPath("../e");
    qor_pp_assert_that(URI(base, refBuilder.Build()).ToString()).isEqualTo("http://a.example.com/b/e");

    URIBuilder queryBuilder;
    queryBuilder.SetQuery("q=1");
    qor_pp_assert_that(URI(base, queryBuilder.Build()).ToString()).isEqualTo("http://a.example.com/b/c/d?q=1");

    URIBuilder authorityBuilder;
    authorityBuilder.SetHost("other.example.com").SetPath("/x");
    qor_pp_assert_that(URI(base, authorityBuilder.Build()).ToString()).isEqualTo("http://other.example.com/x");
}

qor_pp_test_case(makeRelativeUriProducesRelative)
{
    URIBuilder baseBuilder;
    baseBuilder.SetScheme("http").SetHost("a.example.com").SetPath("/b/");
    URI base = baseBuilder.Build();
    URIBuilder targetBuilder;
    targetBuilder.SetScheme("http").SetHost("a.example.com").SetPath("/b/c/d");
    qor_pp_assert_that(targetBuilder.Build().MakeRelative(base)).isEqualTo("c/d");
}

qor_pp_test_case(isBaseOfChecksSegmentBoundary)
{
    URIBuilder baseBuilder;
    baseBuilder.SetScheme("http").SetHost("a.example.com").SetPath("/b");
    URI base = baseBuilder.Build();
    URIBuilder childBuilder;
    childBuilder.SetScheme("http").SetHost("a.example.com").SetPath("/b/c");
    URIBuilder siblingBuilder;
    siblingBuilder.SetScheme("http").SetHost("a.example.com").SetPath("/bc");
    qor_pp_assert_that(base.IsBaseOf(childBuilder.Build())).isTrue();
    qor_pp_assert_that(base.IsBaseOf(siblingBuilder.Build())).isFalse();
}

qor_pp_test_case(equalityIgnoresCaseAndDefaultPort)
{
    URIBuilder leftBuilder;
    leftBuilder.SetScheme("HTTP").SetHost("EXAMPLE.com");
    URIBuilder rightBuilder;
    rightBuilder.SetScheme("http").SetHost("example.com").SetPort(80);
    qor_pp_assert_that(leftBuilder.Build() == rightBuilder.Build()).isTrue();
}

qor_pp_test_case(relativeUriToStringIsOriginForm)
{
    URIBuilder builder;
    builder.SetPath("/x/y").SetQuery("q=1");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.ToString()).isEqualTo("/x/y?q=1");
    qor_pp_assert_that(static_cast<int>(uri.GetKind())).isEqualTo(static_cast<int>(URIKind::Relative));
}

qor_pp_test_case(fileUriWithEmptyHost)
{
    URIBuilder builder;
    builder.SetScheme("file").SetHost("").SetPath("/c:/temp/x.txt");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.ToString()).isEqualTo("file:///c:/temp/x.txt");
    qor_pp_assert_that(uri.IsFile()).isTrue();
}

qor_pp_test_case(authorityFormWithoutScheme)
{
    URIBuilder builder;
    builder.SetHost("example.com").SetPath("/x");
    URI uri = builder.Build();
    qor_pp_assert_that(uri.ToString()).isEqualTo("//example.com/x");
    qor_pp_assert_that(static_cast<int>(uri.GetKind())).isEqualTo(static_cast<int>(URIKind::Relative));
}

qor_pp_test_case(escapeAndUnescapeRoundTrip)
{
    qor_pp_assert_that(URIEscaper::Escape("a b&c")).isEqualTo("a%20b%26c");
    qor_pp_assert_that(URIEscaper::Unescape("a%20b%26c")).isEqualTo("a b&c");
    qor_pp_assert_that(URIEscaper::HexEscape(' ')).isEqualTo("%20");
    qor_pp_assert_that(URIEscaper::IsHexEncoding("x%41y", 1)).isTrue();
    qor_pp_assert_that(URIEscaper::IsHexEncoding("x%41y", 0)).isFalse();
}

qor_pp_test_case(loopbackDetection)
{
    URIBuilder v4Builder;
    v4Builder.SetScheme("http").SetHost("127.0.0.1");
    URIBuilder nameBuilder;
    nameBuilder.SetScheme("http").SetHost("localhost");
    URIBuilder remoteBuilder;
    remoteBuilder.SetScheme("http").SetHost("example.com");
    qor_pp_assert_that(v4Builder.Build().IsLoopback()).isTrue();
    qor_pp_assert_that(nameBuilder.Build().IsLoopback()).isTrue();
    qor_pp_assert_that(remoteBuilder.Build().IsLoopback()).isFalse();
}

qor_pp_test_case(schemeDefaultPorts)
{
    qor_pp_assert_that(URIScheme::DefaultPort("http")).isEqualTo(80);
    qor_pp_assert_that(URIScheme::DefaultPort("HTTPS")).isEqualTo(443);
    qor_pp_assert_that(URIScheme::DefaultPort("unknown")).isEqualTo(-1);
    qor_pp_assert_that(URIScheme::IsValid("a+-.1")).isTrue();
    qor_pp_assert_that(URIScheme::IsValid("-bad")).isFalse();
}