# pushback contract

The lazy form `push_back<Input, C>` (default `listify`) appends `Input` to the
end of a pack and applies `C` to the result.

The eager form `eager::push_back<Elem, List>` appends `Elem` to an
`mpl::list`. For a non-list input it silently degrades: the result is just
`Elem`, with the original input discarded. This is a deliberate fallback rather
than a compile error, so callers must ensure the input is a list if they need
the sequence preserved. Note that appending to the back of a list is
conventionally the expensive direction; the in-tree convention is to build
sequences by pushing to the front and recursing backwards.