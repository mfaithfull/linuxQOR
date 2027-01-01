# reference.h contract

An aggregation header for the smart-reference surface. Including it pulls in the two
reference implementations (`ref.h`, the owning two-layer `Ref<T>`, and `flyerref.h`, the
weak `FlyerRef<T>`) and declares the trait that binds a type to the reference its client
code receives.

It declares no state and owns nothing; it is a convenience umbrella, not a module
boundary.

## The ref_of trait

`ref_of<T>` names the reference type produced for `T` — by default `Ref<T>`. This is the
seam through which the reference layer adapts to a type: `new_ref<T>` returns
`ref_of<T>::type`, so a type can declare that it is referenced some other way (for example
`FlyerRef<T>`, or a standard smart pointer arranged by the factory layer) and all client
creation sites follow the declaration without change.

`qor_pp_declare_ref_of` is the shorthand for declaring such a specialisation.

## Guarantees and assumptions

- The umbrella relies on its includes being folder-relative, resolved from this header's
  own directory, so no include-path arrangement is required beyond the source root.
- Consumers assume that whatever `ref_of<T>` names is constructible and assignable in the
  way the creation functions require. The umbrella itself imposes no further obligation.