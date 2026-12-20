# qor_textshaping contract

The text shaping module surface: the ported shaping header
(qor_textshaping.h) and its module registration TU (qor_textshaping.cpp).

## Ported header (qor_textshaping.h)

A guarded transformation of Jimmy Lefevre's kb_text_shape.h (zlib). The
original is kept beside it, unmodified, as the source of truth (plan D7);
drift introduced in the transformed copy is caught by differential testing
against the reference's golden outputs.

- The header compiles as C++; per plan Step D it is declarations-only and the
  implementation lives in one .cpp per extracted header. The declare-anywhere
  KB_TEXT_SHAPE_* configuration is gone (plan Step B).
- Platform macros map to qor_pp_* equivalents and standard C++ types; no
  compiler, hardware or platform conditions remain in the header.
- KBTS allocation (KBTS_MALLOC/KBTS_FREE via kbts__DefaultAllocator) and
  kbts_shape_error are kept untouched in the first pass (plan D4); the
  consolidated list of non-QOR allocation sites lives in shaping/status.md.
- The kbts_* symbols stay internal to the module; the exported interface at
  the module boundary is decided in plan Step F.

## Module registration TU (qor_textshaping.cpp)

`ThisModule()` returns a process-wide `qor::Module` describing the shaping
module and its version string, following the same pattern as the text
module's registration TU.

- The module identity is a function-local static: constructed on first
  use, never destroyed, shared by all callers.
- The version string comes from the build-number macros supplied by the
  build; the owning target defines the module token `QOR_TEXTSHAPING`
  privately.
- This TU registers module identity only. The shaping entry points live in the
  per-header converted TUs (plan Step D); the aggregate qor_textshaping.h is
  declarations-only and is exercised by the drift driver, not compiled here.

Provenance: the header is vendored (zlib, Jimmy Lefevre) and transformed;
the registration TU is QOR-authored.