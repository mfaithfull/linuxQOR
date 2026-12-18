qor_textshaping UCD subsystem.

The Unicode Character Database tables extracted from qor_textshaping.h: the
paged property tables (decomposition, word/line/grapheme break classes, syllabic
info, flags, bidi class, joining type, combining class, parent info, USE class,
script extension, mirroring) and the qor_pp_forceinline accessors that read
them. qor_unicode ships parallel data; plan Step E decides how far to
deduplicate. Internal to the module, not part of the exported interface.