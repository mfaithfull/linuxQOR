# HTTPHandlerRegistry

`src/components/protocols/http/server/handler/handlerregistry.h`
`src/components/protocols/http/server/handler/handlerregistry.cpp`

## Intent

The path/verb registration table behind the server dispatch seam: an
application registers `IHTTPHandler` instances against path mounts and verb
sets on the `HTTPProtocol` (see `../../protocol.md`), and each per-connection
`HTTPFilter` looks requests up here instead of running hardcoded branches.

## Contract

- `AddHandler(path, verbs, handler)` appends one registration: a mount path, a
  verb set, and the handler. Registering the same mount twice is allowed;
  lookup resolves it by the rules below.
- `SetFallbackHandler` installs the handler answering paths no mount matches;
  `HasFallbackHandler`/`GetFallbackHandler` expose it to the filter.
- `Lookup(path, verb, handler, verbs)` returns one of:
  - `Match::Handler` - a registration matched path and verb; `handler` is set.
  - `Match::VerbMiss` - the path matched a mount but the verb is not in that
    mount's verb set; `verbs` receives the mount's verbs so the filter can
    build the 405 `Allow` header (D72).
  - `Match::NoMatch` - no mount matched; the filter falls back or 404s.
- Match rule: an exact path/mount equality wins outright; otherwise the
  longest registered prefix mount wins. A mount matches when the path equals
  it or begins with it at a `/` boundary (`/static` matches `/static` and
  `/static/a` but not `/staticx`; a mount ending in `/` matches everything
  below it).
- Registration completes before the first `NetworkServer` accept (D71), so the
  table is read-only on the hot path: no mutex, and the same registry ref is
  shared by every filter of the protocol.

## Assumptions of callers

- Callers finish all `AddHandler`/`SetFallbackHandler` calls before the
  protocol is handed to a server; mutating the table while connections run is
  not supported.
- The filter owns the HTTP semantics of a miss (405 + Allow, fallback, 404);
  the registry only reports the match and the verbs.

## Decisions

- Published from `qor_http` next to `IHTTPHandler` (D70) so plugins link the
  protocol, never the reverse.
- Registrations are held in a `std::vector` in registration order and scanned
  linearly: mount counts are small (a handful per server), so a trie would be
  ceremony. Longest-prefix wins by comparing mount lengths during the scan.
