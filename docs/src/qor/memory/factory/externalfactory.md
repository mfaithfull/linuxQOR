# externalfactory.h contract

The indirect factory: the route for types whose concrete implementation cannot be named at
the point of construction. `ExternalFactory<T>` resolves the factory registered for the type's
class identifier in the type registry and defers to it, so a type declares an interface while
the object handed out is whatever implementation is currently registered against it.

## Resolution and behaviour

- Resolution happens per request: the registry is queried for the class identifier on each
  construction and each disposal, so replacing the registration changes what subsequent
  requests produce without any caller being rebuilt.
- The reference returned is narrowed to the requested type, so callers of `new_ref<T>` see
  `ref_of<T>::type` even when the registered implementation is derived from `T`.
- Constructing a type that is not registered fails loudly: a logic error is thrown. Choosing
  this factory is a commitment that something will register the type, and a missing
  registration is a programming error rather than a runtime condition to absorb.
- Disposing an unregistered type is deliberately silent. Such a disposal can only arrive after
  the registration is gone, and the registry may itself have been destroyed first, so there is
  nobody left to defer to and no correct action available.

## Assumptions

- Assumes the type registry is reachable and that a registration entry for the type's class
  identifier exists for the whole period any request or disposal can be made. Registration
  entries are lifetime-bound objects, so this is normally satisfied by construction order.
- Parameterised construction assumes the registered entry accepts those parameters. The layer
  gives no guarantee that a mismatch is detected, so callers must not rely on arguments being
  honoured by an implementation that was not written for them.
- This factory is selected per type by specialising `factory_of<T>` with `ExternalFactory`; it
  does not displace the default route for types that name their own implementation, and the
  two are never mixed for one type.