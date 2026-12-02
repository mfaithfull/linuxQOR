---
Type: Plan
Title: "Adopt the JSON model in the jip objects"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Rewrite jiprequest.h around the JSON model
    Status: Atomic
    Content:
  - Title: Rewrite jipresponse.h around the JSON model
    Status: Atomic
    Content:
  - Title: Link qor_jsondata from qor_jip
    Status: Atomic
    Content:
  - Title: Build gate for the model swap
    Status: Atomic
    Content:
---

## Goal

`JipRequest` and `JipResponse` carry `ref_of<qor::data::model::json::Value>::type` instead of `std::string`, closing both `//TODO: replaced with the proper JSON Object` notes, and `qor_jip` links `qor_jsondata`.

## Resume

Execute from item 0. Items 1-2 rewrite the objects, 3 links the library, 4 is the gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D90. Sibling items: Make qor_jip buildable (done first — filters are byte passthrough); Server request parser; Server response generator; Registry and RPC dispatch; Client response filter; Example and integration gate.

Evidence: `jiprequest.h:21-33` / `jipresponse.h:21-33` are `std::string` `SetValue`/`GetValue` with the TODOs at `:9` each. The model: `src/components/data/formats/json/model/value.h` — `qor::data::model::json::Value` wraps `polymorphic<ValueModel>`, `GetType()`, `FromProperty`/`ToProperty`; concrete models `object.h` (`Object::m_members` of `ref_of<Member>`), `array.h`, `string.h`, `number.h`, etc. `qor_jsondata` is SHARED (`formats/json/CMakeLists.txt:1-3`). The filters do not construct these objects yet (byte passthrough since MakeQorJipBuildable), so this swap compiles without touching filter logic.

## Decisions

Inherited: D88 (keep names), D90 (full 2.0 — the object must hold any JSON value: object, array for batch, so `Value` not `Object`), D69, D78.

Local: the payload type is `ref_of<qor::data::model::json::Value>::type` (a `Value`, not a node adapter) so batch arrays ride through the same object; `SetValue`/`GetValue` keep their names with the new type.

## Rewrite jiprequest.h around the JSON model

Edit `src/components/protocols/jip/jiprequest.h` (1 unit): replace the `std::string` member and accessors with `ref_of<qor::data::model::json::Value>::type` (`SetValue(ref_of<...>::type`, `GetValue() const` returning the ref), include `src/components/data/formats/json/model/value.h` instead of `<string>`, delete the `//TODO` line at `:9`, keep the class comment "Server side request object". Add the `// doc: docs/src/components/protocols/jip/jiprequest.md` line after the license header.

Stop: re-read shows no `std::string` and no `TODO` in the file; the payload type is `ref_of<qor::data::model::json::Value>::type`.

## Rewrite jipresponse.h around the JSON model

Edit `src/components/protocols/jip/jipresponse.h` (1 unit): same swap as jiprequest.h — model `Value` ref payload, include the model header, delete the `//TODO` at `:9`, keep "Response parsed from data returned to client". Add the `// doc: docs/src/components/protocols/jip/jipresponse.md` line after the license header.

Stop: re-read shows no `std::string` and no `TODO` in the file.

## Link qor_jsondata from qor_jip

Edit `src/components/protocols/jip/CMakeLists.txt` (1 unit): append `qor_jsondata` to `target_link_libraries` (line 15-16 list).

Stop: re-read shows `qor_jsondata` in the link list.

## Build gate for the model swap

`cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_jip` (D78).

Stop: build exits 0, no `error C`/`LNK`; `qor_jip.dll` regenerated.
