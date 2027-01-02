# PropertyValue contract

A `PropertyValue` holds exactly one of: nothing (null), a scalar held in
`std::any`, a `PropertyVector`, a `PropertyMap`, or a nested `Property`.
The recursive alternatives are held through `std::unique_ptr` with
`PropertyTreeDeleter`: `Property` contains a `PropertyValue`, so a
by-value variant alternative would be infinitely sized. The deleter
bodies, the copy and move operations, the container accessors,
`SetNull` and `Set` are defined in `property.h`, where `Property` is
complete. Every one of them touches the variant in a way that
instantiates the container types above, and those need `Property`
complete; defining any of them in this header makes the header
unusable on its own.

## Value model

- `GetType` reports the held alternative as a `PVT` enumerator; the `Is*`
  predicates answer the same question per alternative.
- Copies deep-copy the whole sub-tree. Moves transfer the sub-tree and
  leave the source null, not in a moved-from alternative.
- `GetVector` and `GetMap` return the held container by reference and
  throw `std::bad_variant_access` when the wrong alternative is held.
  `GetProperty` returns the nested `Property` or nullptr.
- `CheckValueType<T>` is false when no value is held or a value of
  another type is held. `Get<T>` throws `std::bad_variant_access` when
  no value is held and `std::bad_any_cast` when the held value is not a
  `T`.

## The single setter: `Set`

`Set` is the only way to replace a value, on `PropertyValue` and, by
forwarding, on `Property`. A `PropertyValue`, `Property`,
`PropertyVector`, `PropertyMap` or `std::any` argument selects its
matching alternative; anything else is stored as a scalar in `std::any`.

The fallback is deliberately unconstrained. The reflection path
(`Property::FromStruct`) holds every field that is not a reflectable
aggregate in `std::any`, including types deliberately specialised out of
`qor::reflection::is_reflectable` — an opted-out `std::array`, for
example. Constraining the fallback to a scalar whitelist would make such
structs fail to compile through `FromStruct`, and splitting the setter
into a constrained `Set` plus an explicit opaque setter would
reintroduce a second setter path.

Type discipline therefore lives at the read and at the boundary, not at
the write: `CheckValueType`/`Get` decide what a held value can be read
as, and the JSON conversion in `qor_jsondata` converts a held value only
when it is `bool`, `double` or `std::string`, rejecting the rest rather
than narrowing, widening or stringifying. A mistyped argument to `Set`
is stored as a scalar rather than failing to compile; that is the
accepted cost of keeping the opaque-scalar escape hatch.
