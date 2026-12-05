# HTML Traversal

`NodeFilter` (`traversal/nodefilter.h`) is the header-only abstract filter:
nested `FilterResult { Accept, Reject, Skip }`, pure virtual `accept(Node*)`,
plus the `nodeFilterShow(NodeType)` bit helper (`1 << nodeType`) and
`nodeFilterShowAll()` for the `whatToShow` mask. `NodeIterator`
(`traversal/nodeiterator.h/.cpp`) and `TreeWalker`
(`traversal/treewalker.h/.cpp`) are caller-owned value handles over a root
subtree: the iterator walks document order with `nextNode()`/`previousNode()`
(spec reference-node pointer semantics; `Reject` behaves as `Skip`), the
walker adds `currentNode()` get/set (setting a node outside the subtree or
rejected by the filter throws `qor::Serious`, D102) and the
`firstChild`/`lastChild`/`nextSibling`/`previousSibling`/`parentNode`/
`nextNode`/`previousNode` moves. A node excluded by the `whatToShow` mask is
skipped without consulting the filter; `Reject` prunes the subtree for the
walker. Shared mask/filter application and raw document-order helpers live
in `traversal/traversaldetail.h`.
