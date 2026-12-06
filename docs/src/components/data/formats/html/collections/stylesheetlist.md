# StyleSheetList

StyleSheetList is a live collection over the `<style>` elements in document order, following the HTMLCollection traversal precedent. Each element is mapped to the Document's per-element cached CSSStyleSheet wrapper (identity-cache precedent), so repeated `item()` calls for the same element return the same wrapper.

`<link>` sheets are out of scope: the model performs no fetching.

The collection reflects the document at access time; it is not a snapshot.
