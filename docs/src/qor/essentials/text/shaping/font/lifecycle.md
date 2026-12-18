# font/lifecycle contract

Font-object lifecycle, extracted verbatim from qor_textshaping.h (plan Step C).
It creates a `kbts_font` from raw bytes — from memory or from a file — and
releases the blob it owns. The load entry points it drives live in font/load.h
and font/blob_place.h; this fragment is the create/release surface on top of
them.

- `kbts_FontFromMemory`: public — build a font from an in-memory file image. Runs
  `kbts_LoadFont` over the data; on NEED_TO_CREATE_BLOB it allocates the load
  state's scratch and output sizes through the given allocator (defaulting to
  `kbts__DefaultAllocator`), calls `kbts_PlaceBlob`, frees the scratch (and the
  output on error), and stamps the allocator onto the returned font so
  `kbts_FreeFont` can release the blob later.
- `kbts_FontFromFile`: public — read a font file through the C runtime's stdio
  (`fopen`/`fseek`/`ftell`/`fread`/`fclose`; D6 keeps the load path stdio-based
  until decomposition), allocate the file image, and delegate to
  `kbts_FontFromMemory`; on success it optionally hands the image and size back
  to the caller, otherwise frees them. Maps open/read/allocate failures to the
  `KBTS_LOAD_FONT_ERROR_*` codes.
- `kbts_FreeFont`: public — free the font's blob through its stored allocator.

The block depends on content above the extraction point: `kbts_LoadFont` and
`kbts_PlaceBlob` (font/load.h and font/blob_place.h, with their public
declarations in the aggregate above); the allocator layer (`kbts__DefaultAllocator`,
`kbts__AllocatorAllocate`/`kbts__AllocatorFree`) from core/allocator.h; the
`kbts_font`, `kbts_load_font_state`, `kbts_load_font_error` types and
`KBTS_LOAD_FONT_ERROR_*` codes from the public declarations; the zero macro from
core/macros.h; and the C runtime's stdio file functions, available transitively
through the module's includes. It is included at its extraction point in
qor_textshaping.h and must keep compiling.