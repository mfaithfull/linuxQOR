# qor_bidi contract

The module-registration TU for qor_bidi (ThisModule). It registers the module with the host
framework and carries no bidirectional-resolution behaviour.

The module exports its resolution API through the marked BidiResolver class in api.h; the
engine — the UAX #9 passes and the UCD adapter — is internal to resolver.h/resolver.cpp and is
not exported.

The topology (decision D-2, question Q-6, docs/qor_text_opportunities.md): qor_bidi sits above
qor_unicode and beside qor_textsegment, not below it. It links qor_module, qor_host,
qor_reporting and qor_unicode only, and nothing links back into it except the test executable.
It reads qor_unicode's BIDI_CLASS property and Bidi_Mirroring_Glyph, and never links
qor_textsegment, qor_textshaping or qor_text. UAX #9 resolution is a pure transform over code
points, so no code was relocated out of segment or shaping to build it.