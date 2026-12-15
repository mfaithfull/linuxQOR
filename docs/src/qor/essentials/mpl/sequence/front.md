# front contract

`front<C>` applies the continuation `C` (default `identity`) to the first type
of the dynamic pack, ignoring the rest. The contract assumes the pack is
non-empty: `front` imposes at least one type and fails to compile on an empty
pack. The `identity` specialization yields the first type directly, without
going through the continuation dispatch.