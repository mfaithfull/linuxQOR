# block_scalar_content_frame_base

Cross-folder base owning the machinery shared by `l-literal-content`
and `l-folded-content` (SplitBlockScalarStates): the content-start
probe, the chomp-mode read, and string-node finalization.

## Contract

- `ScanContentStart` scans the leading blank lines and, when the header
  recorded no explicit indentation digit, auto-detects the content
  indent from the first line holding a non-white code point deeper than
  the parent indent; it returns that line's offset and updates the
  content indent. A negative result distinguishes more-data from an
  absent text group (only blank/white lines to end-of-stream, or no
  line deeper than the parent).
- A tab-indented line is never block-scalar content: auto-detect
  leaves it for the parent frame to reject.
- `ChompMode` returns the chomp mode the block header recorded on the
  env.
- `FinalizeStringNode` builds the string node with the style the
  caller supplies (`literal` or `folded`) and attaches it through the
  env's pending property (anchor/tag, D8) onto the innermost open
  container; the container is not popped (D4).
- Block scalars are always strings: the finished text is never
  resolved to another type.

## Decisions

- The probe, the chomp read, and the finalization are identical
  between the literal and folded content frames; only the text-group
  line chains differ, so those stay in the leaves.
