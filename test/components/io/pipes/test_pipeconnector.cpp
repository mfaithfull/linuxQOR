// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/framework/io/filesystem/pipe/pipe.h"
#include "src/framework/io/filesystem/ifilesystem.h"
#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/components/data/pipeline/sources/stringsource/stringsource.h"
#include "src/components/data/pipeline/sinks/stringsink/stringsink.h"
#include "src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h"

using namespace qor;
using namespace qor::io;
using namespace qor::io::components;
using namespace qor::pipeline;
using namespace qor::pipeline::components;

namespace {

    filesystem::PipeIndex PipeIndex(const std::string& leaf)
    {
        return filesystem::PipeIndex(filesystem::Path("\\\\.\\pipe"), leaf);
    }

}

struct PipeConnectorSuite{};

//Two independent Push pipelines joined only by the named pipe: the server side
//is StringSource -> PipeSink (on a PipeConnector holding the factory-created
//server instance), the client side is PipeSource (on a client PipeConnector)
//-> StringSink. Each pipeline has one shared buffer big enough for the whole
//message. Pumping the message out the server pipeline must pump the same bytes
//back in through the client pipeline, and closing the server end must raise
//OnEndOfData (buffer EOS, EndOfStream) on the client source.
qor_pp_test_suite_case(PipeConnectorSuite, loopbackRoundTripThroughPipes)
{
    const std::string testData = "Mary had a little lamb. The lamb was white as snow.";
    const std::string pipeName = "qortest\\loopback";

    auto serverPipe = io::Pipe::Open(PipeIndex(pipeName), OpenFor::ReadWrite, 0);
    qor_pp_assert_that(serverPipe.IsNotNull()).isTrue();
    if(serverPipe.IsNull()) return;

    ref_of<async::Context::Session>::type noSession;
    PipeConnector serverConn(serverPipe, noSession);

    PipeConnector clientConn;
    qor_pp_assert_that(clientConn.ConnectToName(pipeName)).isTrue();
    if(!clientConn.IsConnected()) return;

    //The client open already found the instance: Connect completes the
    //connection through the ERROR_PIPE_CONNECTED race.
    qor_pp_assert_that(serverPipe->Connect()).isTrue();

    //Server side: StringSource -> PipeSink over one shared buffer.
    Pipeline serverPipeline;
    serverPipeline.SetFlowMode(Element::FlowMode::Push);

    ByteBuffer serverBuffer(128);

    //The connector's sink element is the PipeSink; wired through the Element
    //interface so the test does not depend on the connector's internals.
    Element* pipeSink = serverConn.GetSink();
    qor_pp_assert_that(pipeSink != nullptr).isTrue();
    if(pipeSink == nullptr) return;
    pipeSink->SetParent(&serverPipeline);
    pipeSink->SetBuffer(&serverBuffer);

    StringSource source;
    source.SetBuffer(&serverBuffer);
    source.SetData(testData);
    source.SetSink(pipeSink);

    pipeSink->SetSource(&source);

    serverPipeline.SetSource(&source);
    serverPipeline.SetSink(pipeSink);

    size_t unitsOut = 0;
    FlowState outState = serverPipeline.Pump(unitsOut, testData.length());
    qor_pp_assert_that(outState == FlowState::Ok).isTrue();
    qor_pp_assert_that(unitsOut == testData.length()).isTrue();

    //Client side: PipeSource -> StringSink over one shared buffer.
    Pipeline clientPipeline;
    clientPipeline.SetFlowMode(Element::FlowMode::Push);

    ByteBuffer clientBuffer(128);

    //The connector's source element is the PipeSource; wired through the
    //Element interface.
    Element* pipeSource = clientConn.GetSource();
    qor_pp_assert_that(pipeSource != nullptr).isTrue();
    if(pipeSource == nullptr) return;
    pipeSource->SetParent(&clientPipeline);
    pipeSource->SetBuffer(&clientBuffer);

    StringSink sink;
    sink.SetParent(&clientPipeline);
    sink.SetBuffer(&clientBuffer);

    pipeSource->SetSink(&sink);
    sink.SetSource(pipeSource);

    clientPipeline.SetSource(pipeSource);
    clientPipeline.SetSink(&sink);

    size_t unitsIn = 0;
    FlowState inState = clientPipeline.Pump(unitsIn, testData.length());
    qor_pp_assert_that(inState == FlowState::Ok).isTrue();
    qor_pp_assert_that(unitsIn == testData.length()).isTrue();
    qor_pp_assert_that(sink.GetData()).isEqualTo(testData);

    //Close the server end (connector disconnect plus our own reference): the
    //client source read returns 0, firing OnEndOfData and ending the stream.
    serverConn.Disconnect();
    serverPipe.Dispose();

    size_t eofUnits = 0;
    FlowState eofState = clientPipeline.Pump(eofUnits, testData.length());
    qor_pp_assert_that(eofState == FlowState::EndOfStream).isTrue();
    qor_pp_assert_that(clientBuffer.GetEOS()).isTrue();
}
