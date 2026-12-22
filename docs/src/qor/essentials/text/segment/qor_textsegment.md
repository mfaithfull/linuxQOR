# qor_textsegment contract

The module-registration TU for qor_textsegment (ThisModule). It registers the module with
the host framework and carries no segmentation behaviour.

The module exports its segmentation API through the marked functions in api.h and the
marked table accessors in tables.h; its internal surface (the break-engine helpers, the
syllabic transition tables and the grapheme transition table) is not exported. The
topology (decision D-1, docs/qor_text_opportunities.md): qor_unicode <- qor_textsegment
<- qor_textshaping, and qor_text <- qor_textsegment. qor_textshaping links this module
because its engine calls the break engine; qor_text links it as the String-level
segmentation seam the Group A features land on.