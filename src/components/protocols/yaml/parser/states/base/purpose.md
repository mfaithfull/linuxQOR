Holds the intermediate base classes that carry the probe, stash, accumulator,
and slot-plumbing machinery shared by two or more YAML grammar state folders
(docs/future/SplitStatesOneClassPer decision 2). A base lives here only when
its users land in more than one grammar folder; folder-local bases live in
their own folder. Bases are landed in place before the state classes move, so
every moved class already derives from the base that provides its shared
behaviour.

Current bases: CharRunProbeBase (greedy character-run and white-run scanning
through the YamlEnv lookahead view).
