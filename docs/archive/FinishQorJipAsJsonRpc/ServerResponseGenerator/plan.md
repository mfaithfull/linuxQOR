---
Type: Plan
Title: "Server response generator"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Build the response model in HandleRequest
    Status: Atomic
    Content:
  - Title: Generate the response through the JSON generator states
    Status: Atomic
    Content:
  - Title: Write the response-generate test
    Status: Atomic
    Content:
  - Title: Build and run gate for the response generator
    Status: Atomic
    Content:
---

## Goal

`JipServiceFilter` answers a parsed request by building a JSON-RPC response model and serializing it through the qor_jsondata generator states into the sink buffer, resumable across pumps (D76/D77) — replacing the interim byte echo.

## Resume

Execute from item 0. Item 1 builds the model, item 2 wires the generator, 3 the test, 4 the gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D90. Siblings: buildable + model + request parser are done (the filter parses one JSON value per message into a `JipRequest`); registry/dispatch, client filter, example gate follow.

Evidence: the generator entry state is `qor::data::generator::json::_value(Generator*, model::json::Value*)` (`generator/states/_value.h:22`), exported, routing by model type through the verified states (`generator/status.md`: 36/36, roundtrip). The generator and its space window: `qor::components::generator::Generator` + `Context(byte*, size_t)` with `PutOctet`/`GetPosition`/`SetSpace` (`src/components/io/generator/context.h:35-46`). The resumable-output shape to mirror is `HTTPFilter::GenerateResponse`/`HasPendingOutput`/`ProducePendingOutput` (`server/httpservicefilter.cpp:241-291`): persist generator + context when incomplete, continue on the next pump; the session drains via `netsession.h:64-72`. The model is constructible directly: `model/object.h` (`Object::m_members` of `ref_of<Member>`), `model/member.h`, `model/string.h`, `model/number.h`, `model/value.h` (`SetValue(polymorphic<ValueModel>)`); the JSON generator tests construct models the same way. `InlineFilter` already declares the `HasPendingOutput`/`ProducePendingOutput` hooks HTTPFilter overrides.

## Decisions

Inherited: D90 (response object shape `{"jsonrpc":"2.0","result":...,"id":...}`), D76/D77 (resumable generator, multi-pump output), D69, D78.

Local: interim echo semantics until RegistryAndRpcDispatch lands — `result` is the request's `params` value verbatim (or `null` when absent) and `id` is copied from the request; error objects and notification suppression belong to the dispatch sibling. The generator is driven inline in the filter (no `GeneratorSource` pipeline — that shape is for one-shot file writers per `generator/status.md`). Realized deviations (2 Dec 2026): both test files share one `QORTestJip` executable via a new `main.cpp` holding the app/module boilerplate (two `main`s cannot coexist in one exe, and the gate wants `[OK](2/2)` in one run); the response bytes are re-parsed for the assertion with a second `JipServiceFilter` (the same byte→model path the server uses) instead of the `ParserSink` pipeline, which needs code-point plumbing the filter already provides.

## Build the response model in HandleRequest

Edit `jipservicefilter.cpp` (1 unit): in `HandleRequest`, replace the interim byte echo with construction of a response `model::json::Object`: members `jsonrpc` = string `"2.0"`, `result` = the request's `params` value ref (or a null `Value` when `params` is absent), `id` = the request's `id` value ref; wrap in a `JipResponse` and pass to a new `GenerateResponse(ref_of<JipResponse>::type)`. Add a small static helper `FindMember(const model::json::Object&, const char* name)` returning the member's value ref or null (dispatch reuses it).

Stop: re-read shows `GenerateResponse` called from `HandleRequest` and no `memcpy` echo left in the filter.

## Generate the response through the JSON generator states

Edit `jipservicefilter.h` + `jipservicefilter.cpp` (2 units): members `ref_of<qor::components::generator::Generator> m_generator`, `ref_of<qor::components::generator::Context> m_genContext`; `GenerateResponse` mirrors `httpservicefilter.cpp:244-262` — take `m_sinkBuffer.WriteCapacity()`/`WriteRequest`, `new_ref<Context>(space, writeCount)`, start the generator with initial state `new_ref<qor::data::generator::json::_value>(&m_generator, response->GetValue().Get())` (or the Generator's SetInitialStep equivalent), run, `WriteAcknowledge(m_genContext->GetPosition())`, clear both refs when complete else persist; override `HasPendingOutput()` (`m_generator.IsNotNull()`) and `ProducePendingOutput()` (re-`SetSpace` + run + acknowledge, `:269-291`); add the streaming guard to the `WriteAcknowledge` parse loop — `if(m_generator.IsNotNull()) break;` at the loop top (`httpservicefilter.cpp:54-57`) so a pipelined request is not handled while a response is still streaming. Includes: `generator/states/_value.h`, `src/components/io/generator/generator.h`, `context.h`.

Stop: re-read shows both overrides and the persist/clear logic in the two files.

## Write the response-generate test

New `test/components/protocols/jip/test_jipresponsegen.cpp` (1 unit; add to `QORTestJip` sources in the jip test `CMakeLists.txt`): feed the request bytes `{"jsonrpc":"2.0","method":"echo","params":{"a":1},"id":7}` through the filter, capture the sink bytes, re-parse them with the `jsonreader.h`/`ParserSink<json::object>` idiom, and assert with `jsoncompare.h` that the model equals `{"jsonrpc":"2.0","result":{"a":1},"id":7}`. Note: this asserts the interim echo semantics; the RegistryAndRpcDispatch sibling updates it to register an echo handler (its null-registry path answers `-32601`).

Stop: the test file contains the one round-trip assertion set.

## Build and run gate for the response generator

`cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target QORTestJip`, run from its build dir (D78).

Stop: `QORTestJip` prints `[OK](2/2)` with exit code 0.
