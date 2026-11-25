# document_marker_probe_base

Cross-folder base owning the c-document-end ('...') marker probe shared
by the document chrome and stream classes.

## Contract

- `DotsMarkerAt` answers whether the view front is a c-document-end
  marker: '...' not followed by a non-ws character ('....' and '...x'
  are plain content). 1 = marker, 0 = not a marker, -1 = more data
  needed. Nothing is consumed.
- '...' at end-of-stream is a legal marker: EOS is a legal follower.

## Decisions

- The probe delegates to `YamlEnv::PeekMarkerAt`, the one "marker at n
  plus follower check" scan; the env's doc-marker and dash-space probes
  and this dots probe were the same algorithm written three times
  (ImplementYamlReviewFixes, review 2.5 factor).
