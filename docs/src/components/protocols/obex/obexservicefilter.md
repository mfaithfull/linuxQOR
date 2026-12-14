# obexservicefilter.h / obexservicefilter.cpp — class ObExServiceFilter

The server side OBEX filter for `qor_obex`. Namespace
`qor::components::protocols::obex`.

## Contract

- Transport agnostic: driven by the pipeline source and sink buffers, never touching
  sockets. It owns packet framing, the connection and operation state machine, PUT
  body reassembly, handler dispatch and response generation.
- Framing is length prefixed: opcode plus two length bytes, the length including
  those three bytes. A packet whose declared length cannot describe a packet is a
  fatal framing error — answered with Bad Request and the session closed, because no
  boundary past it is discoverable. A malformed header inside a well-framed packet is
  answered with Bad Request but the framing survives, so the session stays open.
- Bytes accumulate in a carry buffer that persists across pumps, so a packet split
  mid-header or mid-body reassembles.
- `WriteAcknowledge` reports through its argument how many units the filter placed in
  the sink buffer, so the pipeline pushes the response size rather than the request
  size it read.
- PUT accumulates object headers and body chunks across packets and completes on the
  Final bit or an End-of-Body header; a non-final packet is acknowledged with a bare
  Continue packet. The operation state is reset before the handler runs, so a throw
  cannot leave a half-consumed operation behind. The handler receives the session's
  current folder so the object is placed in the folder the client navigated to.
- GET with an empty body is answered in one packet. A non-empty body streams: the
  first packet carries the object headers and a Body chunk, further Continue packets
  carry Body chunks, and the last carries End-of-Body under Success.
  `HasPendingOutput` and `ProducePendingOutput` drive the remainder across pumps, and
  a pipelined request is not handled while a body is still streaming. The handler
  receives the session's current folder so the object is read from the folder the client
  navigated to.
- SETPATH (opcode 0x85, operation 0x05) moves the session's current folder, tracked per
  session in `m_currentFolder` and relative to the handler root (empty is the root). Like
  CONNECT it carries fixed fields before its headers — here flags and the reserved
  constants byte. Flag bit 0 is backup (go up a level before applying the name), bit 1 is
  don't-create. A non-empty Name descends into that element relative to the current
  folder; an empty or absent Name with no backup resets to the root. The name is reduced
  to a single safe element so the current folder can never escape the handler's root. The
  filter resolves the target and delegates to the handler's `HandleSetPath` with the
  target and a create flag that is false when the don't-create bit is set; the handler may
  create the folder on disk or refuse by throwing ObExError. The session only moves when
  the handler answers successfully, so a refused move leaves the folder unchanged.
- A GET whose Type header asks for the folder-listing object (`x-obex/folder-listing`)
  is the folder browsing request; the filter dispatches it to the handler's
  `HandleFolderListing` with the session's current folder and reuses the GET streaming
  path for the response body.
- DISCONNECT answers and then closes the session. ABORT discards the in-flight
  operation, answers Success and closes the session.
- `KeepAlive` is true while the session is live and false once a DISCONNECT, ABORT or
  fatal framing error has been answered.
- An unrecognised operation, including ACTION and SESSION, is answered with General
  Error. ABORT is the one opcode whose reserved bits are part of its value.

## Members

`m_carry` holds bytes awaiting a complete packet. `m_pendingBody`, `m_pendingOffset`,
`m_pendingHeaders` and `m_pendingHeadersEmitted` drive GET streaming. `m_putActive`,
`m_putHeaders` and `m_putBody` hold the PUT being reassembled. `m_currentFolder` is the
session's current folder for folder browsing. `m_keepAlive` is the session policy and
`m_handler` the dispatch seam.