# SGML Format

The `qor_sgml` component: a configurable SGML (ISO 8879:1986) markup kernel. XML
and HTML are fixed profiles of the same engine, not separate parsers - one
concrete-syntax config drives every layer.

Build order: concrete-syntax config, mode-driven scanner, XML profile milestone,
entity resolver, DTD parser, structure builder + validator, emitter. Entity
expansion is lexical and splices back into the scanner; the prolog/DTD phase
completes before content is parsed.

Grammar source of truth: `test/data/sgml_grammar.md`. Family context:
`docs/sgml_languages.md`.
