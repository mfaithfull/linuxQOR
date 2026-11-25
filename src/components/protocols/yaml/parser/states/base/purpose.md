Holds the intermediate base classes that carry the probe, stash, accumulator,
and slot-plumbing machinery shared by two or more YAML grammar state folders
(docs/future/SplitStatesOneClassPer decision 2). A base lives here only when
its users land in more than one grammar folder; folder-local bases live in
their own folder. Bases are landed in place before the state classes move, so
every moved class already derives from the base that provides its shared
behaviour.

Current bases: CharRunProbeBase (greedy character-run and white-run scanning
through the YamlEnv lookahead view); TagHandleProbeBase (c-tag-handle shape
match, derived from CharRunProbeBase); TextAccumulatorBase (scalar text
accumulator pointer, blank-line count, and fold-text append shared by the
flow-quoted and block-scalar chains); IndentShapeProbeBase (s-indent scan,
block map-entry shape, and properties-only-line peek shared by the document
and block-collection frames); PropertyStashBase (pending tag/anchor captured
at collection-frame open and restored before the finish attach);
MapPairFrameBase (pair/capture refs, key-text extraction, and the capture and
own MapPair slot push shared by the flow and block map-entry classes);
BlockNodeChainBase (the absorbed s-l+block-indented / s-l+block-node node
chain - same-line and following-line dispatch, block-scalar header handoff,
flow-node tail, and properties branches - shared by the four block entry
states).
