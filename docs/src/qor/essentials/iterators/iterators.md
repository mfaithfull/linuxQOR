# iterators.h contract

The aggregation header for the iterator framework: it pulls in the raw pointer
iterators, the functor parameters and the smart iterator, then defines the
ready-made iterator aliases built from them.

## The contract

- The aliases pair a container type with a begin/end functor and an advance
  functor to produce a named iterator:
  - the linear family traverses forward or backward, saturating at the
    boundaries;
  - the circular family traverses forward or backward, wrapping around the
    range.
  Each family has a plain and a const variant, and each direction has a
  forward and reverse form.
- The aliases inherit the smart iterator's constructors unchanged, so an
  alias is constructed from a container, a container pointer or an
  underlying iterator exactly as the machinery underneath is.
- This is the header consumers include to get usable iterators; the machinery
  headers (`rawiterators.h`, `iteratorfunctors.h`, `iterator.h`) are for
  building custom combinations.

## Provenance and standing

Derived from the third-party blIteratorAPI project and published as "use at
your own risk". The aliases work for the QOR's custom UTF-8 and UTF-16 string
iterators and may not for anything else; the circular aliases are untested.
See `iterator.md` and `iteratorfunctors.md` for the contracts underneath.

## What it assumes

- The container supplies whatever the chosen functor needs: `BeginEnd` and its
  friends need `begin`/`end` (or the const and reverse forms), and the
  iterator's convenience queries need the container to have a size.
- The container outlives any iterator made from it.