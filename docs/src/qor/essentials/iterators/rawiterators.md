# rawiterators.h contract

The low-level iterator layer: the iterator trait base that the smart iterator
inherits, and two raw pointer iterators — a forward one and a reverse one —
that wrap a bare pointer with pointer arithmetic.

## Provenance and standing

Derived from the third-party blIteratorAPI project, published as "use at your
own risk". These are thin pointer wrappers, not standard iterators: they carry
the standard typedefs but make no conformance promises beyond pointer
arithmetic.

## iterator_base

- A trait carrier: it holds the five iterator typedefs (category, value type,
  difference type, pointer, reference) and nothing else. The smart iterator
  inherits it to present itself as a random-access iterator.

## rawiterator

- Wraps a `dataT*` and moves it with pointer arithmetic: increment, decrement,
  addition and subtraction in both directions, plus comparison and dereference.
- Member access and dereference yield the pointed-to object; the decay
  conversion yields the bare pointer, which the comment marks as important for
  code that needs the underlying pointer.
- The pointer is weak: the iterator does not own, extend or free the pointed-to
  object. A default-constructed iterator holds null.
- The class is polymorphic and copyable; copies share the same pointer.

## rawreverseiterator

- Derives from `rawiterator` and inverts the direction: increment moves the
  pointer backward and decrement moves it forward, and the arithmetic
  operators are mirrored, so a reverse iterator traverses a range from its end
  toward its beginning.
- `base` returns the forward iterator one position past the reverse iterator's
  current position, which is the standard relationship between a reverse
  iterator and its underlying forward position.
- Distance is computed in the reverse direction to match the inverted
  traversal.

## What it assumes of callers

- The pointer stays valid for the life of the iterator and points into a range
  the iterator is not moved outside of; the arithmetic is unchecked, exactly
  as with a bare pointer.
- The constness contract is loose: dereferencing a const iterator still yields
  a mutable reference, so a const iterator is not a read-only view. Callers
  that need read-only access must not rely on constness here.

## Relationship to the family

`iterator_base` is what the smart iterator in `iterator.md` inherits; the
functors in `iteratorfunctors.md` move iterators of this kind; `iterators.md`
bundles everything into the ready-made aliases.