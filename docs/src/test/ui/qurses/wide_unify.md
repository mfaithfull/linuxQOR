# wide_unify

Wide/UTF-8 unification checks: layout pins for chtype and mmask_t, the version flags (always wide, always UTF-8, csize 4), and the custom UTF-8 decoder (mbtowc/mbstowcs/wcstombs) covering ASCII, two- and three-byte sequences, NUL, and truncated input.

The decoder is BMP-only with minimal validation: a four-byte lead matches the three-byte branch and mis-decodes, so astral narrow input is deliberately not asserted.