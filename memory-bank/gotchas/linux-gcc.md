---
Type: Context
---

GCC 13 on Linux does not tail-call a coroutine handle returned from `await_suspend` (symmetric transfer) unless `-foptimize-sibling-calls` is enabled. Without it, coroutine ping-pong grows the stack: measured 128 bytes/iteration at -O0, 48 at -O1, 0 at -O2. clang 18 and MSVC tail-call regardless, which is why Windows passed. `cmake/flags.cmake` GNU branches now carry `-foptimize-sibling-calls`; do not remove it.

The intermittent full-suite hang after that fix was a qor_text bug, not a coroutine bug: `AbstractString::Resize` passed `&zero` with a unit count greater than 1 to `MutableBuffer::Append`, so `Write` read past the single `char8_t`; stack garbage could form malformed UTF-8. `AdvanceUTF8ly::advance` skipped malformed bytes without an end clamp and could overshoot `endIter`, after which `Iterator::getDistanceFromIterToEnd` / `std::distance` spun forever. Fixes: `Resize` reserves and appends zero units one at a time; `AdvanceUTF8ly::advance` tracks remaining units and clamps at begin/end. Verified by 8 full QORTest runs: 2138/2138 OK.