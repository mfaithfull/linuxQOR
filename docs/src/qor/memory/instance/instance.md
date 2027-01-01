# instance.h contract

The instancer trait: the point at which a type states how its instances are handed out.
`instancer_of<T>::type` names the instancer used by the creation entry points, and the
instancer decides whether to allocate fresh, recycle, hand out an existing instance, or refuse
the request.

## What it guarantees

- With no specialisation the trait names `DefaultInstancer`, which is unconstrained and hands
  out freshly constructed instances through the type's factory. An ordinary type therefore gets
  ordinary creation, with no policy attached.
- Specialising the trait is how a type acquires instance limits, pooling, or a shared
  instance. The choice is recorded beside the type and every caller of the creation entry
  points routes through it, so callers get correct behaviour without knowing which policy
  serves them.
- The declaration macro writes the specialisation in one line, keeping the instance policy next
  to the class it constrains.

## Design decisions

- Instance policy is a separate concern from reference policy. `instancer_of` decides how many
  instances of a type exist and who may have them; `ref_of` decides what a caller is handed.
  A type may combine them independently, and neither trait knows about the other.
- The trait is decoupled from the policies themselves: naming the default needs nothing beyond
  this header, while selecting a policy pulls in that policy's own header at the point of
  specialisation.

## Assumptions

- An instancer must offer what the layer expects of it — handing out an instance, and taking
  one back for release — in the reference type the class declares. The layer does not check.
- Whatever instancer is selected must be able to reach the type's factory, since construction
  and disposal ultimately belong to the factory layer.