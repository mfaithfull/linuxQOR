---
Type: WikiPage
PageType: module
Title: "qor_image"
Target: qor_image
Status: current
LastVerified: 2026-11-26
Claims: 13
Summary: "In-memory image object and its pipeline sink; it builds green, sizes nothing, and its one consumer is commented out of the build."
Sources:
  - hook-07a6485b94-qor_image
  - hook-f80b0c56a2-qor_image
Anchors:
  - { kind: in-tree, path: src/framework/data/resources/image, symbol: qor_image, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/resources/image/CMakeLists.txt, symbol: qor_image, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/resources/image/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/resources/image/CMakeLists.txt, anchor: commit:f80b0c56a2664c7a38e9eee27a3676d3918752aa, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/image/image.h, symbol: Image, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/data/resources/image/image.h, symbol: Free, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/image/imagesink.h, symbol: ImageSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/resources/image/purpose.md, symbol: Intends, verified: 2026-11-16 }
Judges:
  - cmake --build cmakebuild --target qor_image --parallel 8
---

# qor_image

"Standard in-memory, device-independent image (pixmap/bitmap, multiple pixel formats, many formats
R/W)." (`docs/agent/purposes.md`). Built SHARED from `qor_image.cpp imagesink.cpp image.cpp` at
version 0.0.1 (`src/framework/data/resources/image/CMakeLists.txt`).

- It sits inside another target's folder: `src/framework/data/resources/CMakeLists.txt:26` is the one
  `add_subdirectory(image)` in the tree, so [[qor_resources]] (version 0.0.2) is this target's parent
  twice over - as a directory and as the file that configures it.
- Link line names eight: `qor_module qor_thread qor_sync qor_platform qor_error qor_filesystem
  qor_pipeline qor_fileconnector` (`src/framework/data/resources/image/CMakeLists.txt`). The judge is
  green and no configured target links it: of the 281 `CMakeLists.txt` under `src`, `test` and
  `examples`, 2 name `qor_image` - its own, and `examples/experimental/images/CMakeLists.txt` (lines 16
  and 24), whose directory is commented out at `examples/experimental/CMakeLists.txt:9`
  (`#add_subdirectory(images)`).
- `QOR_IMAGE` has 1 hit in `src`: the marker on `ImageSink` (`src/framework/data/resources/image/imagesink.h`).
  `Image` - the class the target is named for, and the only thing `ImageSink` stores - carries no token
  (`src/framework/data/resources/image/image.h`), so the exported class exports a reference to an
  unexported one.
- Seven files, 27.7 KB. `image.cpp` is now a 12-line empty-namespace TU - its `Free`, `SetSize`,
  `operator[]` and `At` bodies moved into `image.h` at `commit:f80b0c56a2` - and `imagesink.cpp` is 12
  lines: two `#include` lines, an empty `namespace qor{ namespace framework{ }}`, and the closing
  comment `//qor::components` (`src/framework/data/resources/image/imagesink.cpp`) - the namespace it
  closes is not the one it opens, and neither TU compiles anything `image.h` or `imagesink.h` does not
  already define inline.
- The pixel formats are bit-packed `PackedPixel` aliases, and `RGB888` is now the `Image` default
  template argument. `RGB888` has 24 case-sensitive hits in `src`, `test` and `examples`: 4 are this
  folder's own `image.h` (the `using RGB888 = PackedPixel<8, 8, 8>` alias, the `Image` default argument,
  and the `XRGB8888`/`ARGB8888` aliases), the rest are longer identifiers elsewhere
  (`src/components/ui/renderer/render.h:645` is `case ColorSpace::ARGB8888:`) in files that do not
  include `image.h`. `RGBA8888` has 2: the `using RGBA8888 = PackedPixel<8, 8, 8, 8>` alias and
  `WL_SHM_FORMAT_RGBA8888` in `src/platform/os/linux/ui/wayland/client/shm.h`.
- `purpose.md` is three lines of aspiration - "Intends to provide a standard image object ...
  preferably readable/writable from numerous formats"
  (`src/framework/data/resources/image/purpose.md`) - and the `docs/agent/purposes.md` row upgrades
  that to "many formats R/W". Format code in the folder: 0 hits for
  `png|jpeg|jpg|bmp|gif|tiff|decode|encode|stb_`. The only route bytes have in is `memcpy`, and the
  decoder its one consumer wants is another library (`qor_jpegdecodefilter`,
  `examples/experimental/images/CMakeLists.txt:16`).
- `docs/agent/repo_map.md` lists this target with six dependencies (line 57) where its
  `CMakeLists.txt` names eight; the two it drops, `qor_pipeline` and `qor_fileconnector`, are what
  `ImageSink`'s base class rests on (`src/framework/data/pipeline/source.h` is reached from
  `src/framework/data/resources/image/imagesink.h`). It is also the only one of the index's 86
  dependency rows whose path column runs into the arrow - `src/framework/data/resources/image-> ` - so
  a column-splitting read of the index loses the dependency list for this target twice over.

## Failure modes

- Sizing now works. `Image(size_t width, size_t height)` stores `m_width`/`m_height` and allocates
  `new TPixel[width * height]` (`src/framework/data/resources/image/image.h`); `SetSize(width, height)`
  delegates to `SetSize(width, height, width)`, which frees, stores `m_width`/`m_height`/`m_stride` and
  allocates `new byte[m_stride * m_height]` (`image.h`). The `m_width`/`m_height`-pinned-at-0 defect this
  page carried before `commit:f80b0c56a2` is gone: the members are assigned, `SetSize` keeps its own
  arguments, and `At`/`VisitPixels`/`VisitLines` guard on `m_bytes` and walk `m_height` rows by
  `Stride()`.
- The default pixel type is now real. `Image` is `template< class TPixel = RGB888 >`
  (`src/framework/data/resources/image/image.h`), and `RGB888` is the `PackedPixel<8, 8, 8>` alias in the
  same header - the `rgb8` default this page carried before `commit:f80b0c56a2` is gone (`rgb8` and
  `RGBPixel` now have 0 occurrences in `src`, `test` and `examples`). `Image output;` at
  `examples/experimental/images/images.cpp:112` is the default constructor and now instantiates; the
  example stays out of the build only because its directory is commented out
  (`examples/experimental/CMakeLists.txt:9`), and the target still builds green because no configured TU
  instantiates `Image`.
- `ImageSink::WriteBytes` counts in one unit and advances in another:
  `m_index += result;` where `result` is a byte count (`src/framework/data/resources/image/imagesink.h`),
  but `Image::operator[]` scales its index by `m_pixelSize`
  (`src/framework/data/resources/image/image.h`). The sink is now pinned to `Image<PackedPixel<8, 8, 8>>`
  (3-byte pixels), so a 64-byte write leaves the cursor 64 pixel-slots - 192 bytes - ahead of where it
  wrote, every subsequent write lands `m_pixelSize` times too far into the buffer, and nothing bounds
  `m_index` against the image at all. `operator[]` returns `nullptr` when `m_bytes` is null, and the very
  next use is `memcpy(m_image[m_index], data, bytesToWrite)` - a null destination.
- `ImageSink::Write` now answers the flow vocabulary: `Empty` when `unitsToWrite == 0`, and
  `Push` runs only when `Pull` returned `Ok`, receiving the caller's `unitsToWrite`
  (`src/framework/data/resources/image/imagesink.h:26-38`); `Push` answers `Ok` and fires
  `OnWriteSuccess` when bytes landed (`:57-63`), `EndOfStream` or `Stalled` on the zero-byte
  branch (`:66`), and `Error` with no buffer (`:71`). The `false`-returning
  `Push(unitsWritten, unitsWritten)` shape is gone since `commit:07a6485b`.
- `Image`'s destructor calls `Free()`, which owns `delete [] m_bytes`
  (`src/framework/data/resources/image/image.h`), and the class declares no copy constructor or
  assignment operator, only a copy that nobody wrote. The implicit copy is a shallow pointer copy and
  both destructors free it.
- The channel order is now explicit, not backwards. `RGB888` is `PackedPixel<8, 8, 8>` and `RGBA8888` is
  `PackedPixel<8, 8, 8, 8>`, both with the default `ChannelOrder::RGB`, so their channels sit R, G, B, A
  in memory; the BGR layouts are separate aliases (`BGR888`, `BGRA8888`)
  (`src/framework/data/resources/image/image.h`). The `RGBPixel`/`base::g` accessors this page carried
  before `commit:f80b0c56a2` are gone; the only writer, `ImageSink::WriteBytes`, still copies bytes
  rather than pixels.

## See also

[[qor_resources]] [[qor_pipeline]] [[qor_optionparser]] [[qor_module]]

