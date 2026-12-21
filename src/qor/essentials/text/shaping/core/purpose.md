qor_textshaping core subsystem.

The lowest layer of the ported shaping module: foundational utilities that
everything else depends on. Holds the allocator and arena (memory management,
core/allocator), the foundational type system (core/types), the
platform/compiler macro shims (core/macros), the byte-hash and compare helpers
(core/hash) and the language-id metadata (core/language_ids.cpp). Extraction is
complete (plan Step D): every extracted header here has a .cpp beside it. These
are internal to the module, not part of the exported interface.