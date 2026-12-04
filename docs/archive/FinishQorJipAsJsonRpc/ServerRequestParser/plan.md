---
Type: Plan
Title: "Server request parser"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Write the jip request node
    Status: Atomic
    Content:
  - Title: Drive the JSON value parser in the service filter
    Status: Atomic
    Content:
  - Title: Create the QORTestJip test target
    Status: Atomic
    Content:
  - Title: Write the request-parse test
    Status: Atomic
    Content:
  - Title: Build and run gate for the request parser
    Status: Atomic
    Content:
---

## Goal

`JipServiceFilter` parses each self-delimiting JSON value off the stream into a `JipRequest` carrying the qor_jsondata model, re-arming for the next message — the D87 framing realized in the server filter, proven by a unit test.

## Resume

Execute from item 0. Item 1 the node, item 2 the filter, 3-4 the test, 5 the gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D90. Siblings: Make qor_jip buildable and Adopt the JSON model are done (filters are byte passthrough; objects hold model `Value` refs); response generator, registry/dispatch, client filter, example gate follow.

Evidence: the parse loop to mirror is `HTTPFilter::WriteAcknowledge` (`server/httpservicefilter.cpp:38-92`) with `FeedParser` byte→`uint32_t` widening (`:96-127`) — the JSON grammar matches code points like HTTP does. The initial step is `qor::data::parser::json::value` (`parser/states/_4/value.h:12`, an exported `AnyOneOf` accepting any JSON value, so batch arrays ride through); its node is `ValueNode : NodeAdapter<model::json::Value>` (`parser/nodes/value.h:15`), `GetObject()` returns the model ref by value. The jip idiom for a protocol-local node: `echo/requestnode.h` (`RequestNode : NodeAdapter<EchoRequest>` + token enum from `echorequestparser.h:19-28`). `JipServiceFilter` currently: ctor `(size_t itemCount)`, passthrough `WriteAcknowledge`, `HandleRequest(ref_of<JipRequest>::type)` private. Test target recipe: `test/components/protocols/http/CMakeLists.txt` (per-exe `add_executable`, `qor_libraries` list, POST_BUILD DLL copy); registration line `test/CMakeLists.txt:144`. `jsoncompare.h` helpers `CompareValue`/`CompareObject`/`CompareArray` for model assertions.

## Decisions

Inherited: D87 (parser completion = message boundary; no framing grammar), D90 (initial state is `json::value`, not `json::object`, so batch arrays parse), D65 (re-arm after each message), D69, D78.

Local: the filter drives `data::Parser` directly with its own `PODBuffer<uint32_t>` code buffer (the HTTPFilter shape), not `ParserSink` — the sink shape belongs to one-shot readers like `jsonreader.h`, the filter needs the live-stream loop. The interim echo is a byte copy of the source to the sink done in `WriteAcknowledge` before `FeedParser` consumes the bytes (serializing the request model back is the response-generator sibling's job), so behaviour is unchanged until ServerResponseGenerator lands. The test hook is a public `GetLastRequest()` accessor, mirroring the response filter's `GetLastResponse()`. Realized addition (2 Dec 2026): the JSON grammar's `end_object`/`end_array` carry a trailing `ws` that parks in MORE_DATA when a value ends exactly at the last fed code point (`ZeroOrMore::Resume` only unwinds on `HasData() || IsFinal()`), so the loop calls `FinalParse()` when `Parse`/`DrainParse` leave the parser incomplete with the code buffer drained; a genuinely partial document stays parked and the next `Parse()` clears the final flag.

## Write the jip request node

New `src/components/protocols/jip/jiprequestnode.h` (1 unit): `enum class jipRequestToken : uint64_t { request = static_cast<uint64_t>(qor::data::parser::eToken::Max) + 1ull }` + names map (echo idiom, `echorequestparser.h:19-28`); `class RequestNode : public qor::data::parser::NodeAdapter<JipRequest>` with the default and `(ref_of<JipRequest>::type, token)` ctors, exactly mirroring `echo/requestnode.h`. License header + `// doc: docs/src/components/protocols/jip/jiprequestnode.md`.

Stop: re-read shows the token enum, the names map, and `RequestNode` with both ctors.

## Drive the JSON value parser in the service filter

Edit `jipservicefilter.h` + `jipservicefilter.cpp` (2 units): add members `pipeline::PODBuffer<uint32_t> m_codeBuffer`, `pipeline::BufferContext<uint32_t> m_codeContext`, `data::Parser m_requestParser` (ctor init like `httpservicefilter.cpp:24-33`), `ref_of<JipRequest> m_lastRequest`; add `void FeedParser()` copied from `httpservicefilter.cpp:96-127`; `WriteAcknowledge` becomes the HTTPFilter loop — `m_sourceBuffer.WriteAcknowledge(itemCount)`, then the interim byte echo: copy the unread source bytes to `m_sinkBuffer` BEFORE `FeedParser()` consumes them (`FeedParser` read-acknowledges the source, so the echo cannot live in `HandleRequest`, which only sees the parsed model), `FeedParser()`, then `for(;;)`: `m_requestParser.Parse()`, `IsComplete()` else `DrainParse()`/break, `PopNode().AsRef<ValueNode>()->GetObject()` wrapped in a new `JipRequest`, stored in `m_lastRequest` and handed to `HandleRequest`, `m_requestParser.Reset()` + `SetInitialStep(new_ref<qor::data::parser::json::value>(&m_requestParser))`, break when `!m_codeContext.HasData()`; `itemCount = m_sinkBuffer.UnreadCount()`; return `m_sourceBuffer.WriteCapacity()`. Add a public `ref_of<JipRequest>::type GetLastRequest() const` accessor (the test hook — mirrors the `GetLastResponse()` the ClientResponseFilter sibling adds; no other hook mechanism). Includes: `parser/states/_4/value.h`, `parser/nodes/value.h`, `jiprequestnode.h`, `podbuffer.h`, `buffercontext.h`.

Stop: re-read shows `FeedParser`, the `json::value` initial step, the reset/re-arm loop, and `GetLastRequest` in the two files.

## Create the QORTestJip test target

New `test/components/protocols/jip/CMakeLists.txt` + `main.cpp` (2 units), pattern `test/components/protocols/http/CMakeLists.txt`: `add_executable(QORTestJip test_jiprequestparse.cpp)` (source added by the next item — create it empty-with-main or add the source line when written; prefer: create `test_jiprequestparse.cpp` with only the test-module boilerplate now, fill it next item), `qor_libraries` = the http test list plus `qor_jip qor_jsondata qor_pipeline qor_parser qor_text qor_unicodetextfilter`, POST_BUILD DLL copy block; register `add_subdirectory(components/protocols/jip)` in `test/CMakeLists.txt` after line 144.

Stop: re-read of `test/CMakeLists.txt` shows the jip subdirectory line; `cmake -S . -B cmakebuild` configures `QORTestJip`.

## Write the request-parse test

Fill `test/components/protocols/jip/test_jiprequestparse.cpp` (1 unit): construct a `JipServiceFilter`, feed the bytes of `{"jsonrpc":"2.0","method":"echo","params":{"a":1},"id":1}` through `WriteAcknowledge` (source-buffer write then acknowledge, as the pipeline would), assert `GetLastRequest()` is non-null and compare its model members with the `jsoncompare.h` helpers (`method` string, `id` number, `params` object).

Stop: the test file contains one test case named for the request-parse assertion set (method/params/id).

## Build and run gate for the request parser

`cmake --build cmakebuild --target QORTestJip` then run `QORTestJip.exe` from its build dir (D78).

Stop: `QORTestJip` prints `[OK](1/1)` with exit code 0.
