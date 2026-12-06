# CSSStyleSheet

CSSStyleSheet is a live handle over a `<style>` element's rules, following the CSSStyleDeclaration invalidation precedent: the cached model re-parses when the element's text changes.

`insertRule` and `deleteRule` mutate the model and write back through the css serializer into the element text, so the document stays the source of truth.

`<link>` sheets are out of scope: the model performs no fetching.
