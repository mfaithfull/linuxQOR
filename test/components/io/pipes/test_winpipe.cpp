// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/framework/io/filesystem/ifilesystem.h"
#include "src/platform/os/windows/io/filesystem/pipe.h"

#include <cstring>
#include <chrono>

using namespace qor;
using namespace qor::io;

namespace {

    filesystem::PipeIndex PipeIndex(const std::string& leaf)
    {
        return filesystem::PipeIndex(filesystem::Path("\\\\.\\pipe"), leaf);
    }

}

struct WinPipeSuite{};

//Server create + client open through the factory, a byte exchange in both
//directions, and EOF (Read -> 0) once the client end is closed. The server
//Connect() after the client has already opened exercises the
//ERROR_PIPE_CONNECTED race.
qor_pp_test_suite_case(WinPipeSuite, createConnectExchangeAndEof)
{
    auto index = PipeIndex("qortest\\exchange");

    auto server = io::Pipe::Open(index, OpenFor::ReadWrite, 0);
    qor_pp_assert_that(server.IsNotNull()).isTrue();
    if(server.IsNull()) return;

    auto client = io::Pipe::Open(index, OpenFor::ReadWrite, io::Pipe::cClientOpen);
    qor_pp_assert_that(client.IsNotNull()).isTrue();
    if(client.IsNull()) return;

    qor_pp_assert_that(server->Connect()).isTrue();

    qor_pp_assert_that(client->Write((byte*)"hello", 5) == 5).isTrue();
    char buf[16] = {};
    qor_pp_assert_that(server->Read((byte*)buf, sizeof(buf)) == 5).isTrue();
    qor_pp_assert_that(std::memcmp(buf, "hello", 5) == 0).isTrue();

    qor_pp_assert_that(server->Write((byte*)"world", 5) == 5).isTrue();
    std::memset(buf, 0, sizeof(buf));
    qor_pp_assert_that(client->Read((byte*)buf, sizeof(buf)) == 5).isTrue();
    qor_pp_assert_that(std::memcmp(buf, "world", 5) == 0).isTrue();

    //Closing the client end breaks the pipe: the next server read is EOF (0).
    client.Dispose();
    qor_pp_assert_that(server->Read((byte*)buf, sizeof(buf)) == 0).isTrue();
}

//A maxInstances = 1 server whose single instance is taken: a second client
//open must retry WaitNamedPipe (3 x 500 ms) and then fail. The factory cannot
//return a null Ref, so failure surfaces as an escalated continuable error.
qor_pp_test_suite_case(WinPipeSuite, waitNamedPipeRetryAgainstFullServer)
{
    const string_t full = L"\\\\.\\pipe\\qortest\\full";
    auto index = PipeIndex("qortest\\full");
    win::Pipe server(full, OpenFor::ReadWrite, 0, 65536, 65536, 1);

    auto first = io::Pipe::Open(index, OpenFor::ReadWrite, io::Pipe::cClientOpen);
    qor_pp_assert_that(first.IsNotNull()).isTrue();
    if(first.IsNull()) return;
    qor_pp_assert_that(server.Connect()).isTrue();

    auto start = std::chrono::steady_clock::now();
    bool failed = false;
    long long elapsed = 0;
    try {
        auto second = io::Pipe::Open(index, OpenFor::ReadWrite, io::Pipe::cClientOpen);
        elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start).count();
        failed = second.IsNull();
    }
    catch (...) {
        elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start).count();
        failed = true;
    }
    qor_pp_assert_that(failed).isTrue();
    qor_pp_assert_that(elapsed >= 1500).isTrue();
}
