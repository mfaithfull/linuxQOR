# Range and Selection

DOM range surgery and the document selection holder.

`Range` is a live pair of `(container, offset)` boundary points owned by its `Document` (created via `Document::createRange()`); every accessor re-validates the points and misuse throws `qor::Serious`. Mutations (`deleteContents`, `extractContents`, `cloneContents`, `insertNode`, `surroundContents`) edit the sgml child storage in place through the `Document` surgery and leaf re-key helpers.

`Selection` is the per-document single-range holder behind `Document::getSelection()`; it stores a pointer to a document-owned `Range` and derives anchor/focus from its endpoints. No rendering or user-selection semantics.
