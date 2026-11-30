# JSON <-> Property conversion contract

This TU records the feasibility contract for moving between the JSON model and
the `qor::Property` tree. The checkers answer whether a converter can represent
one tree as the other without silently dropping structure or changing the type
of a scalar. The converters (`Value::FromProperty` and `Value::ToProperty`) are
also here; they follow the shape the checkers describe.

## JSON model to Property

Every JSON kind has a Property counterpart:

- `null`, `true`, `false`, `number` and `string` become Property scalar values.
- A JSON array becomes a `PropertyVector`.
- A JSON object becomes a `PropertyMap`.

The conversion fails when the JSON model cannot be represented faithfully:

- An object at any depth has duplicate member names. A `PropertyMap` key is
  unique, so two members with the same name cannot both survive.
- An array element or object member reference is null.
- A value's polymorphic model handle is valueless.
- The tree is deeper than `MaxConversionDepth`.

The checker inspects the model as it is stored. It does not repair duplicate
names, insert placeholders for broken references, or flatten a container to fit
the Property shape.

## Property to JSON model

Every Property container has a JSON counterpart:

- `PVT::Null` becomes JSON null.
- `PVT::Vector` becomes a JSON array.
- `PVT::Map` becomes a JSON object.
- `PVT::Property` becomes a single-member JSON object.

A `PVT::Value` is convertible only when its `std::any` holds one of the scalar
types the JSON model can carry: `bool`, `double` or `std::string`. Other scalar
types are rejected rather than narrowed, widened or stringified.

The conversion fails when:

- A `PVT::Value` holds an unsupported `std::any` type.
- A `PVT::Property` has a null nested Property.
- The tree is deeper than `MaxConversionDepth`.

## Depth bound

`MaxConversionDepth` mirrors `Property::MaxStructDepth`. A tree deeper than the
bound is reported not convertible rather than walked. The bound is a guard
against pathological or cyclic-looking hand-built trees; it is not a statement
that JSON or Property cannot represent deeper data.

## The converter: `Value::FromProperty`

`Value::FromProperty(const qor::Property&)` is a static member of `Value`
declared in `model/value.h` and defined here, so the dependency order stays
`qor_property` -> `qor_jsondata`. It returns a `ref_of<Value>::type` to a new
`Value` built from the Property tree, mapping each Property kind to its JSON
counterpart as above (`PVT::Value` scalars to `_True`/`_False`/`Number`/`String`,
`PVT::Vector` to an array, `PVT::Map` to an object, `PVT::Property` to a
single-member object named by the nested property, `PVT::Null` to null).

It reports through the flyer system rather than throwing or returning a status:

- A `continuable` issue when the property has no JSON counterpart at all: the
  root is a `PVT::Value` of an unsupported `std::any` type, or a `PVT::Property`
  with a null nested property. A null `Value` is returned so a resolving handler
  still gets a defined result.
- A `warning` for each part that is only partially convertible: an unsupported
  scalar, a null nested property, or a node below `MaxConversionDepth` found
  inside an otherwise convertible tree. Such a node is replaced by JSON null so
  the surrounding array or object keeps its shape.

A fully convertible tree raises no issue. An unresolved warning escalates to
continuable then serious; an unresolved continuable escalates to serious.

## The converter: `Value::ToProperty`

`Value::ToProperty()` is a non-static member of `Value` declared in
`model/value.h` and defined here, the reverse of `FromProperty`. It returns a
`ref_of<qor::Property>::type` to a new `Property` built from the JSON model
tree, mapping each JSON kind to its Property counterpart as above (`_null` to
`PVT::Null`, `_true`/`_false` to a `bool` value, `number` to a `double` value,
`string` to a `std::string` value, `array` to a `PropertyVector`, `object` to a
`PropertyMap` keyed by member name). A single-member `object` rebuilds a nested
`Property` named by that member, mirroring how `FromProperty` renders
`PVT::Property`; a genuinely single-entry `PropertyMap` is therefore ambiguous
with that shape and comes back as a nested `Property`.

Names: a JSON `Value` carries no name of its own, so the root `Property` and
the `Property` for each array element are unnamed (an empty `PropertyName`);
object members name their `Property`. This is the exact inverse of
`FromProperty`, which drops the root property name and the vector element
names, so a Property -> JSON -> Property round trip preserves the value shape
while the dropped names stay dropped.

It reports through the flyer system rather than throwing or returning a status:

- A `continuable` issue when the Value has no Property counterpart at all: the
  root's polymorphic model handle is valueless, or its model type is one the
  conversion does not cover. A null `Property` is returned so a resolving
  handler still gets a defined result.
- A `warning` for each part that is only partially convertible: a null array
  element or object member reference, a duplicate member name (the first
  member with that name is kept and the duplicate dropped), a valueless model
  below the root, or a node below `MaxConversionDepth` found inside an
  otherwise convertible tree. Such a node is replaced by a null `Property` so
  the surrounding vector or map keeps its shape.

A fully convertible tree raises no issue.
