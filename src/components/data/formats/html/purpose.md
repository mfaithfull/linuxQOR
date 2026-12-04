# HTML Format

The `qor_html` component: the HTML5 DOM API over the `qor_sgml` engine. HTML is
one fixed profile of the same concrete-syntax engine (`HTML_PROFILE`), not a
separate parser - the DOM owns tree structure while all contained data stays in
the sgml model structs, so the SGML emitter round-trips the DOM.

Layout mirrors the DOM interface categories: `model/` for the core node
classes, `elements/` for the HTML*Element family, `events/` for EventTarget
and its signal members. Core structural APIs are real; behavior/presentation
methods are empty first-pass bodies.

Spec sources of truth: MDN HTML DOM API
(`https://developer.mozilla.org/en-US/docs/Web/API/HTML_DOM_API`) and W3C
HTML5 2011-04-05 (`https://www.w3.org/TR/2011/WD-html5-20110405/Overview.html`).
