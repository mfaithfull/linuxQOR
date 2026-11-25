# b_chomped_last

One `b-chomped-last` production: the break after the last text line.

## Contract

- Consumes the line break; the end-of-input alternative consumes
  nothing.
- CLIP and KEEP enter the break into the text as one line feed
  (b-as-line-feed); STRIP's b-non-content break is discarded.
- A non-break char at the front is a grammar error.
