# library contract

The aggregate header of the QOR preprocessor library: including it brings every ported macro family into scope — cat, control, facilities, logical, pathify, punctuation, stringize and unref.

It defines no macros of its own; its guarantee is purely that one include provides the whole library. Consumers that need a single family may include that family's header instead.