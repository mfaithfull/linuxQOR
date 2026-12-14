# OBEX Protocol Module Design

Adds an OBEX (Object Exchange) protocol module to `src/components/protocols/obex`, modelled on the
JIP module (`src/components/protocols/jip`) and the pipeline architecture. OBEX is a
connection-oriented, length-prefixed protocol carried over a byte-stream transport (RFCOMM, BTH,
pipes, or TCP); this module is **transport-agnostic** — it is a `pipeline::Protocol` plus a
service-side `InlineFilter` that frames, dispatches, and generates OBEX packets. The transport
(the Bluetooth server component) is a separate concern.

## Objective

- Provide an `ObExProtocol : qor::pipeline::Protocol` factory that produces per-connection
  request/response filters, mirroring `JipProtocol`.
- Provide a handler seam (`IOBexHandler`) so application code implements the OBEX operations it
  supports (PUT receive, GET serve) without touching framing.
- Provide a service filter that owns OBEX framing, the connection/operation state machine, body
  reassembly, dispatch, and response generation — including streaming large GET bodies across pumps.
- Be buildable and unit-testable standalone (like `QORTestJip`), independent of the Bluetooth
  server / AF_BTH work.

## Current state / context

- **JIP is the template.** `JipProtocol` (`jipprotocol.h/.cpp`) is a stateless factory:
  `GetAddressFamily()` → `AF_INet`, `GetNewRequestFilter()` → `new_ref<JipServiceFilter>(bufferSize,
  m_handlers)`, `GetNewResponseFilter()` → `new_ref<JipResponseFilter>()`, and `AddMethod(name,
  handler)` feeds a `JipMethodRegistry` (`std::map<std::string, ref_of<IJipHandler>>`) that is
  populated at construction time and read-only on the hot path (decision D71).
- **Handler seam.** `IJipHandler` (`jiphandler.h`) is pure-virtual `Handle(request, response)`;
  handlers fill the response model and the filter owns framing/validation/dispatch/generation (D73).
  Handler errors are signalled by throwing `JipRpcError`; anything else becomes an internal error (D92).
- **Filter contract.** `pipeline::InlineFilter<byte>` (`inlinefilter.h`) gives a source/sink buffer
  pair. A service filter overrides `WriteAcknowledge(size_t&)` to consume source bytes and produce
  sink bytes, reporting the produced size through `itemCount`. `KeepAlive()` is the connection-policy
  hook; `HasPendingOutput()`/`ProducePendingOutput()` stream a response larger than the sink buffer
  across pumps (D76/D77, already exercised by `JipServiceFilter`).
- **Protocol base.** `qor::pipeline::Protocol` (`protocol.h`) declares `GetAddressFamily()`,
  `FramingType()`, `ProtocolType()`, `GetNewRequestFilter()`, `GetNewResponseFilter()`. The server
  uses these to create and bind its listener socket.
- **Bluetooth vocabulary already exists.** `socketdefs.h` defines `AF_Bth = 32` and
  `BTHProto_RFCOMM = 3`; `address.h` has a `BluetoothAddress` (`btAddr`, `serviceClassId`, `port`).
  Nothing exercises AF_BTH yet, so the OBEX module must not depend on it.
- **Advertising is ready.** `DeviceService::RegisterLocalService` is now public and advertises a
  service class via SDP; the well-known-name table already knows `0x1105` "Object Push" and `0x1106`
  "File Transfer". An OBEX server feature will advertise one of these before binding.

## OBEX protocol summary (reference — OBEX 1.5)

### Packet format

Both requests and responses are one or more packets. Each packet:

| Byte 0 | Bytes 1–2 | Bytes 3..n |
|--------|-----------|------------|
| opcode / response code | packet length (network byte order) | headers / data |

- The length field covers the **entire packet including the opcode and length bytes**. Max packet
  length is 64K − 1.
- **Final bit** = bit 7 (high bit) of the opcode (request) or response code (response). On a request
  it marks the last packet of the operation; on a response it marks "it is the client's turn again".
- A request packet is acknowledged by exactly one response packet (PUT does not permit multi-packet
  responses).

### Opcodes (Final bit = 0x80)

| Opcode | Operation | Notes |
|--------|-----------|-------|
| `0x80` | CONNECT | High bit always set. Single packet. Version, flags, max packet length, optional headers. |
| `0x81` | DISCONNECT | High bit always set. Single packet. |
| `0x02` / `0x82` | PUT | Send an object; multi-packet, Final bit on the last packet. |
| `0x03` / `0x83` | GET | Get an object; multi-packet. |
| `0x04` / `0x84` | Reserved | |
| `0x85` | SETPATH | High bit always set. |
| `0x06` / `0x86` | ACTION | |
| `0x87` | SESSION | Reliable-session support. |
| `0xFF` | ABORT | High bit always set. Aborts the current operation. |

Bits 5–6 are reserved (set zero, ignore) except ABORT. An unrecognized opcode is answered `0xD1`
(Not Implemented, Final set).

### Response codes (HTTP status in low 7 bits, Final bit set)

| Code (Final set) | HTTP | Meaning |
|-----------------|------|---------|
| `0x90` | 100 | Continue (used for non-final request packets) |
| `0xA0` | 200 | Success |
| `0xA1` | 201 | Created |
| `0xA4` | 204 | No Content |
| `0xC0` | 400 | Bad Request |
| `0xC3` | 403 | Forbidden |
| `0xC4` | 404 | Not Found |
| `0xC5` | 405 | Method Not Allowed |
| `0xCF` | 415 | Unsupported Media Type |
| `0xD1` | 501 | Not Implemented |
| `0xD3` | 503 | Service Unavailable |

### Header encoding (HI byte)

A header is `<HI (1 byte)><HV>`. The **high 2 bits of HI select the encoding**; the low 6 bits are the
header meaning. Length-prefixed encodings send a 2-byte length in network byte order **that includes
the 3 bytes of HI + length**.

| HI bits | Encoding |
|---------|----------|
| `00` (`0x00`) | Null-terminated UTF-16BE text, 2-byte length prefix |
| `01` (`0x40`) | Byte sequence, 2-byte length prefix |
| `10` (`0x80`) | 1-byte quantity (no length prefix) |
| `11` (`0xC0`) | 4-byte quantity, big-endian (no length prefix) |

### Key header identifiers (HI)

| HI | Header | Encoding |
|----|--------|----------|
| `0xC0` | Count | 4-byte |
| `0x01` | Name | UTF-16 text |
| `0x42` | Type | byte sequence (MIME) |
| `0xC3` | Length | 4-byte |
| `0x44`/`0xC4` | Time | UTF-16 text / 4-byte |
| `0x05` | Description | UTF-16 text |
| `0x46` | Target | byte sequence |
| `0x48` | Body | byte sequence (object chunk) |
| `0x49` | End-of-Body | byte sequence (final chunk; zero length legal) |
| `0x4A` | Who | byte sequence |
| `0xCB` | Connection Id | 4-byte (multiplexing; must be first header; `0xFFFFFFFF` invalid) |

Unrecognised headers must be skipped cleanly (the HI encoding makes them skippable).

### Operations the server cares about

- **CONNECT** — negotiate version/flags/max-packet-length; optional Target/Who/Count/Length/Description.
  Success response `0xA0` + the same fixed fields.
- **PUT** — client sends one object: object headers (Name/Type/Length) then Body chunks (`0x48`)
  terminated by End-of-Body (`0x49`). Intermediate responses `0x90`, final `0xA0`.
- **GET** — client requests an object (by Name, possibly empty Name); server responds `0x90` Continue
  then the body, and the client continues until complete.
- **DISCONNECT** — end the session; response `0xA0` (or `0xD3` on invalid info).
- **ABORT** — abort the in-flight operation.

## Chosen design

### 1. Module structure and build

```
src/components/protocols/obex/
    qor_obex.cpp              // module bootstrap (ThisModule)
    CMakeLists.txt            // target qor_obex (SHARED)
    obexprotocol.h/.cpp       // ObExProtocol : pipeline::Protocol (factory)
    obexhandler.h             // IOBexHandler seam + ObExError
    obexheaders.h/.cpp        // header model + HI constants + header parse/emit helpers
    obexrequest.h             // ObExRequest (opcode, final, headers, body chunk)
    obexresponse.h            // ObExResponse (response code, headers, body)
    obexservicefilter.h/.cpp  // server-side filter: framing + state machine + dispatch
    obexresponsefilter.h/.cpp // optional response filter (thin; see §6)
```

CMake mirrors `jip`: `add_library(qor_obex SHARED qor_obex.cpp obexprotocol.cpp
obexservicefilter.cpp obexheaders.cpp obexresponsefilter.cpp)`, `target_compile_definitions(... QOR_OBEX
qor_pp_ver_*)`, and `target_link_libraries(qor_obex qor_module qor_host qor_current qor_sync
qor_injection)`. OBEX needs **no JSON parser/generator** (unlike JIP's `qor_parser qor_jsondata`);
it links the pipeline/framework libs only. Add `add_subdirectory(obex)` to
`src/components/protocols/CMakeLists.txt`.

### 2. ObExProtocol (factory)

```cpp
class ObExProtocol : public qor::pipeline::Protocol
{
public:
    virtual io::network::sockets::eAddressFamily GetAddressFamily() const;   // AF_Bth (see §7)
    virtual io::network::sockets::eType FramingType() const;                 // Sock_Stream
    virtual io::network::sockets::eProtocol ProtocolType() const;            // BTHProto_RFCOMM
    virtual ref_of<pipeline::InlineFilter<byte>>::type GetNewRequestFilter() const override;
    virtual ref_of<pipeline::InlineFilter<byte>>::type GetNewResponseFilter() const override;

    void AddHandler(ref_of<IOBexHandler>::type handler);   // construction-time registration
private:
    ref_of<IOBexHandler>::type m_handler;   // single server handler (see §3)
    size_t m_requestBufferSize{16384};
};
```

- `GetNewRequestFilter()` → `new_ref<ObExServiceFilter>(GetRequestBufferSize(), m_handler)`.
- The protocol is a stateless factory; one instance is shared by all sessions, each session gets its
  own filter instance (JIP D71 pattern). Registration completes before the first accept.

**Note on address family:** OBEX is a Bluetooth/IrDA protocol, so the factory declares `AF_Bth` /
`BTHProto_RFCOMM` so a future Bluetooth server can bind directly. This value is only consumed by the
server's socket-creation path; the module itself never touches sockets and is testable standalone by
driving the filter directly. Until the AF_BTH socket layer exists (Piece 3), the declared family is
informational.

### 3. Handler seam (IOBexHandler)

OBEX opcodes are standardised (not user-defined method names), so a single handler interface with
per-operation methods is cleaner than JIP's name-keyed registry. The filter drives the state machine
and calls the handler; unsupported operations get `0xD1`/`0xC5`.

```cpp
class IOBexHandler
{
public:
    virtual ~IOBexHandler() = default;

    // An object was received via PUT. The filter has reassembled the full body and
    // passes the session's current folder, which the object belongs in. Fill the
    // response (code + headers). Default: 0xC5 Method Not Allowed.
    virtual void HandlePut(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response);

    // A client requests an object via GET from the session's current folder. Fill the
    // response body (and headers). For large bodies, provide a streaming source (see
    // §5). Default: 0xC4 Not Found.
    virtual void HandleGet(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response);

    // Optional lifecycle hooks.
    virtual void OnConnect(const ObExRequest& request, ObExResponse& response) {}
    virtual void OnDisconnect(const ObExRequest& request, ObExResponse& response) {}
};

// Handler error signal (mirrors JipRpcError): a handler throws this to answer with a specific
// OBEX response code. Anything else becomes 0xD1.
class ObExError : public qor::ErrorBase
{
public:
    ObExError(unsigned char responseCode, const char* message);
    unsigned char GetResponseCode() const;
};
```

- The handler fills `ObExResponse`; the filter owns framing and generation (JIP D73).
- An optional user-defined-opcode registry (`0x10–0x1F`, `0x30–0x3F`) can be added later; the standard
  operations go through `IOBexHandler`. Not required for the first cut.

### 4. Request / response / header models

```cpp
// A parsed OBEX header. Typed by the HI encoding so unknown headers survive and can be skipped.
struct ObExHeader
{
    unsigned char hi{};                       // full HI byte
    enum class Encoding { Text, Bytes, OneByte, FourByte } encoding;
    std::wstring text;                        // for Text
    std::vector<byte> bytes;                  // for Bytes / one/four-byte payloads
    unsigned long number{0};                  // for OneByte / FourByte
};

struct ObExRequest
{
    unsigned char opcode{};                   // low 6 bits (operation)
    bool final{false};                        // Final bit
    std::vector<ObExHeader> headers;
    std::vector<byte> bodyChunk;              // this packet's Body payload (PUT)
    // Convenience accessors: GetName(), GetType(), GetLength(), GetConnectionId()
};

struct ObExResponse
{
    unsigned char responseCode{0xA0};         // with Final bit set when emitted
    std::vector<ObExHeader> headers;
    std::vector<byte> body;                   // inline body (small responses / PUT acks)
};
```

- `obexheaders.cpp` provides parse (bytes → typed `ObExHeader`, skipping unknown headers) and emit
  (typed header → bytes) helpers implementing the four HI encodings and the length-includes-3-bytes rule.
- These are plain value types; no dependency on the JSON model (unlike JIP).

### 5. ObExServiceFilter (the core)

`ObExServiceFilter : pipeline::InlineFilter<byte>` overrides `WriteAcknowledge(size_t&)`. This is where
OBEX diverges most from JIP: OBEX is **length-prefixed and multi-packet**, not self-delimiting, and is
**connection-oriented**.

**Packet assembly.** Keep a carry buffer of incomplete bytes. On each `WriteAcknowledge`:
1. Ack source bytes into the carry buffer.
2. While the carry buffer holds ≥ 3 bytes and the declared packet length (bytes 1–2, big-endian) is
   satisfied, extract one full packet and process it. Otherwise wait for more source.

**Operation state machine.** The filter tracks connection + operation state:

```
IDLE → (CONNECT) → CONNECTED → [operation: PUT/GET/SETPATH/...] → CONNECTED → (DISCONNECT/ABORT) → IDLE
```

Per packet:
- **CONNECT**: parse version/flags/max-len (+ optional headers); call `OnConnect`; respond `0xA0` with
  the fixed fields; enter CONNECTED. A failure responds with the error code and stays IDLE.
- **PUT (non-final)**: accumulate the Body chunk; respond `0x90` Continue.
- **PUT (final / End-of-Body)**: the operation is complete — hand the **reassembled object** (Name,
  Type, Length headers + full body) to `HandlePut`; respond `0xA0` (or the handler's code).
- **GET**: hand the request (Name) to `HandleGet`; the handler supplies the body. For a body larger
  than the sink buffer, stream it across pumps via `HasPendingOutput()`/`ProducePendingOutput()`
  (the D76/D77 hooks), emitting `0x90` Continue packets then the body chunks, final packet with Final bit.
- **SETPATH / ACTION / SESSION**: dispatch if a handler implements them; otherwise `0xD1`.
- **DISCONNECT**: call `OnDisconnect`; respond `0xA0`; enter IDLE and set `KeepAlive() = false` so the
  session closes the transport.
- **ABORT**: discard the in-flight operation state; respond per spec; connection may close.
- **Unrecognised opcode**: respond `0xD1`.

**Framing helpers.** `EmitPacket(opcodeOrCode, headers, body)` writes a length-prefixed packet into the
sink buffer (length = 3 + payload, big-endian) and reports through `itemCount`. Body chunks are emitted
as Body (`0x48`) / End-of-Body (`0x49`) headers per the HI byte-sequence encoding.

**KeepAlive.** Maps to OBEX connection liveness: true while CONNECTED and no terminal response has been
queued; false after DISCONNECT/ABORT or a fatal framing error (mirrors JIP D91 — a stream with no
discoverable boundary past the error closes the connection).

**Streaming GET.** Reuse the `pipeline::PODBuffer` + generator/streaming approach `JipServiceFilter`
uses for large responses: when the handler's GET body exceeds the sink buffer, retain a generator and
let `ProducePendingOutput()` continue it after the session flushes what was produced.

### 6. Response filter

JIP has a separate `JipResponseFilter`. For OBEX the first cut generates responses inside the service
filter (PUT acks and GET chunks are produced by the same framing path), so a dedicated response filter
is **optional**. If a client-side or symmetric use is wanted later, add `ObExResponseFilter` as a thin
`InlineFilter<byte>` that emits response packets from an `ObExResponse`. Not required initially.

### 7. Transport integration (server component — out of scope here)

The OBEX module is transport-agnostic. The **Bluetooth server component** (Piece 4) will:
1. Obtain `DeviceService` from the Role (`role->GetFeature<DeviceService>()`).
2. Advertise the OBEX service class before binding — `RegisterLocalService({ serviceId =
   BluetoothServiceClassGuid(0x1105 /*Object Push*/) or 0x1106 /*File Transfer*/, name, instance,
   enabled = true })` — via the now-public `DeviceService` API and the existing SDP path.
3. Bind an `AF_Bth`/`BTHProto_RFCOMM` listener (needs the AF_BTH socket layer, Piece 3) on a channel or
   `BT_PORT_ANY`, then read the assigned channel with `GetSockName`. Bind ignores `serviceClassId` (MSDN),
   so SDP port resolution is a **connect** feature: clients resolve the channel from the service class
   advertised in step 2 (`docs/bth_socket_design.md` U6 corrects the earlier bind-`serviceClassId` note).
4. Run per-client sessions whose pipeline uses `ObExProtocol`'s filters.
5. On shutdown, `UnregisterLocalService` before closing the socket.

This module does **not** implement any of that; it only supplies the protocol + filter.

## File changes summary

| File | Change |
|---|---|
| `src/components/protocols/obex/qor_obex.cpp` | Module bootstrap (`ThisModule`). |
| `src/components/protocols/obex/CMakeLists.txt` | Target `qor_obex` (SHARED); links framework libs, no JSON parser. |
| `src/components/protocols/CMakeLists.txt` | `add_subdirectory(obex)`. |
| `src/components/protocols/obex/obexprotocol.h/.cpp` | `ObExProtocol` factory; `AddHandler`. |
| `src/components/protocols/obex/obexhandler.h` | `IOBexHandler` seam + `ObExError`. |
| `src/components/protocols/obex/obexheaders.h/.cpp` | `ObExHeader` + HI constants + parse/emit helpers. |
| `src/components/protocols/obex/obexrequest.h` | `ObExRequest`. |
| `src/components/protocols/obex/obexresponse.h` | `ObExResponse`. |
| `src/components/protocols/obex/obexservicefilter.h/.cpp` | Framing, state machine, dispatch, response generation, streaming GET. |
| `test/components/protocols/obex/` | Unit tests (see §9), target `QORTestObex`. |

## Verification

1. Build `qor_obex` and `QORTestObex` (one target per command).
2. Unit tests (mirror `QORTestJip`'s shape), driving the filter directly over buffers:
   - Header parse/emit for all four HI encodings, including the length-includes-3-bytes rule and
     unknown-header skipping.
   - Packet assembly across fragmented source segments (packet split mid-header / mid-body).
   - CONNECT → success/failure state transitions.
   - PUT: multi-packet object reassembly (Name/Type/Length + Body chunks + End-of-Body) → `HandlePut`
     receives the full object; `0x90`/`0xA0` responses.
   - GET: `HandleGet` body emitted as `0x90` + Body chunks; streaming path for a body larger than the
     sink buffer.
   - DISCONNECT/ABORT close the connection (`KeepAlive() == false`).
   - Unrecognised opcode → `0xD1`; handler throw of `ObExError` → that code; other throw → `0xD1`.
3. Confirm no socket/AF_BTH dependency: the module builds and tests with no Bluetooth stack present.

## Decisions (to resolve)

1. **Handler granularity.** Single `IOBexHandler` with per-operation methods (recommended, since OBEX
   opcodes are standardised) vs. a JIP-style opcode-keyed registry. Recommend single handler; registry
   only if user-defined opcodes are needed later.
2. **Response filter.** Ship `ObExResponseFilter` now, or generate responses in the service filter and
   add the response filter later? Recommend service-filter-only for the first cut.
3. **GET body source.** Inline `std::vector<byte>` for small bodies vs. a generator/streaming source for
   large bodies. Recommend supporting both: inline for small, generator hook for large (reuses D76/D77).
4. **Address family declaration.** Declare `AF_Bth`/`BTHProto_RFCOMM` on the protocol now (informational
   until Piece 3), or leave `AF_Unspecified` until the server component decides? Recommend declaring it,
   documented as informational.
5. **Object storage.** PUT reassembly is bounded by the sink/source buffer sizing; decide whether the
   handler owns persistence or the module exposes a receive callback stream. Recommend the handler owns
   it (the filter only delivers the completed object).
6. **Session multiplexing (Connection Id).** Support `0xCB` connection multiplexing, or serialise one
   operation per connection (simpler)? Recommend serialise-one for the first cut; Connection Id later.

## References

- OBEX 1.5 specification (IrDA) — packet format (§3.1/3.2), opcodes (§3.4), response codes (§3.2.1),
  header encoding and IDs (§2.1), Connect/Disconnect/Put/Get (§3.4.1–3.4.3).
- JIP module (template) — `src/components/protocols/jip/jipprotocol.h/.cpp`, `jipservicefilter.h/.cpp`,
  `jiphandler.h`, `jipmethodregistry.h/.cpp`, `CMakeLists.txt`, `qor_jip.cpp`.
- Pipeline contracts — `src/framework/data/pipeline/protocol.h`, `inlinefilter.h`, `podbuffer.h`,
  `buffercontext.h`.
- Bluetooth vocabulary — `src/framework/io/network/socketdefs.h` (`AF_Bth`, `BTHProto_RFCOMM`),
  `src/framework/io/network/address.h` (`BluetoothAddress`).
- Advertising — `src/framework/io/bluetooth/deviceservice.h` (public `RegisterLocalService`),
  `docs/bthLocalServiceDiscovery.md`, well-known-name table in `winqor_deviceservice.cpp` (`0x1105`, `0x1106`).
- Device service discovery design — `docs/bthDeviceServiceDiscovery.md`.