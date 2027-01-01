# typedestructable.h contract

`TypeDestructable` is the type-erasing base for anything a mock must destroy by its own
type: mocks store such objects (member wrappers, see memberwrapper.md) in a vector of
`unique_ptr<TypeDestructable>` and destroy them through the virtual destructor.

The class carries no state and adds exactly one guarantee: destruction through a base
pointer is well-defined, so the mock can tear down heterogeneous owned objects without
knowing their types.