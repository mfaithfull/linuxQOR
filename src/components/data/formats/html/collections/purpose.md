# HTML Collections

Live DOM view handles (D135): `NodeList` (`collections/nodelist.h`),
`HTMLCollection` (`collections/htmlcollection.h`), `NamedNodeMap`
(`collections/namednodemap.h`), `DOMTokenList` (`collections/domtokenlist.h`)
and `DOMStringMap` (`collections/domstringmap.h`). Each is a small non-owning
copyable handle storing `(Document*, anchor)` plus a query kind; liveness comes
from re-deriving the match list on every `length()`/`item()` call against the
current sgml tree and the `Document` identity cache, never from a cached
vector. They replace the D100 snapshot-vector seams: `Node::childNodes()`
returns `NodeList`, `Element::attributes()` returns `NamedNodeMap`, and
`getElementsByTagName`/`getElementsByClassName` on `Document` and `Element`
return live `HTMLCollection`s. `classList()` and `dataset()` on `HTMLElement`
return `DOMTokenList`/`DOMStringMap` views over the `class` and `data-*`
attributes. Index-only API (D97): `length()` + `item()` + `operator[]`;
out-of-range `item` returns null, misuse throws `qor::Serious` (D102).
`Node::childNodesSnapshot()` remains as the snapshot escape hatch for
library-internal mutation loops.
