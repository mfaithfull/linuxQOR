# Iterator contract

A smart iterator that attaches standard-library-style random-access behaviour
to a container from the outside, without the container knowing anything about
it. The iterator is parameterised by the container type, by a functor that
supplies begin and end, and by a functor that decides how advancement and
distance are computed.

## Provenance and standing

Derived from the third-party blIteratorAPI project. The folder purpose records
that these iterators work for the QOR's own custom UTF-8 and UTF-16 string
iterators and "may not for anything else", and that they are published as
"use at your own risk". The circular variants in particular are untested. Treat
the contract below as what the code currently guarantees to its known users,
not as a general-purpose iterator specification.

## The contract

- The iterator holds a pointer to its container and an iterator into it. The
  begin/end functor produces the underlying iterator; the advance functor moves
  it. Because both are functor parameters, the same container template can be
  driven forward, backward, linearly or circularly by choosing different
  functors.
- The iterator claims random-access behaviour: dereference, member access,
  arithmetic, comparison and indexing are all provided. It is not a complete
  standard iterator: it lacks the relational comparisons and some of the
  standard's requirements, and code that needs a fully conforming iterator
  should not assume one.
- Equality compares both the underlying iterator and the container pointer, so
  iterators over different container instances are never equal even at the
  same position.
- The boolean conversion is true when a container is attached, not when the
  iterator is short of its end. Testing for the end is a comparison, not a
  bool test.
- Indexing and the size queries go through the container: `operator[]`
  restarts from the beginning and steps, and size/empty answer from the
  container's own size. They are convenience queries, not iterator-state
  queries.
- The decay conversion to a pointer yields the underlying iterator converted
  to a pointer; it is only meaningful when the underlying iterator converts to
  one, which is true of the QOR string iterators the family was built for.
- Const containers are accepted through the const begin/end functors, but the
  stored container pointer remains non-const: the iterator borrows a
  mutable-looking handle to a container that may be const.

## What it assumes of callers

- The container outlives the iterator. The iterator stores a raw container
  pointer and does not own or extend its lifetime.
- The begin/end functor and the advance functor agree on the iterator type
  they operate on, and the advance functor's distance arithmetic matches the
  begin/end functor's notion of begin and end.
- Member access through `operator->` yields the underlying iterator itself, so
  `it->member` only works when the underlying iterator supports member access.

## Usage notes

- The ready-made linear and circular iterator aliases live in `iterators.h`;
  this header is the machinery they are built from.
- The functor contracts, including the saturating linear advance and the
  wrapping circular advance, are recorded in `iteratorfunctors.md`.
- The low-level pointer iterators this family sits above are recorded in
  `rawiterators.md`.