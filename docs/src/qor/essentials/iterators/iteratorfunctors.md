# Iterator functors contract

The functor parameters the smart iterator is built from: begin/end functors
that choose which iterator a container yields, and advance functors that
decide how the iterator moves and how distance between two positions is
computed.

## Provenance and standing

Derived from the third-party blIteratorAPI project, published as "use at your
own risk". The circular advance functor in particular is untested and the
folder purpose records suspicion that the original linear-iterator bugs carried
over. The contracts below are what the code currently guarantees to its known
users.

## The begin/end functors

- `BeginEnd` yields a container's forward iterators; `cBeginEnd` its const
  iterators; `rBeginEnd` and `crBeginEnd` its reverse iterators. Each is a
  pair of static functions, begin and end, chosen to match the direction and
  constness the iterator should present.
- The functors are parameter packs, not containers: the same iterator template
  pairs with whichever functor fits the traversal it wants.

## AdvanceLinearly

- Advancement saturates at the boundaries: moving forward past the end lands
  on the end, moving backward past the beginning lands on the beginning, and a
  zero step does nothing. This is a deliberate deviation from standard-library
  iterators, which do not clamp; it trades strict conformance for safety.
- Distance between two positions is the difference of their distances from the
  beginning, so a position before another yields a negative distance.

## AdvanceCircularly

- Advancement wraps: moving forward past the end returns to the beginning and
  continues; moving backward past the beginning returns to the end and
  continues. The wrap arithmetic is computed from the distance from the
  beginning and the distance to the end, so the functor assumes a non-empty
  notion of "around": on an empty range the wrap computation divides by the
  range size and is undefined.
- Distance between two positions walks the circular order: if the second
  position is not ahead of the first, the distance runs forward through the
  end and back around, so the result is always the forward-around distance.
  This makes circular distance asymmetric with linear distance and assumes the
  caller wants the shorter-around-in-the-forward-direction measure.

## What the functors assume

- The iterator type they receive supports the operations the functor applies:
  assignment to the begin or end iterator, and stepping by a signed distance.
- The distance values handed to the advance functor are consistent with the
  begin/end functor's view of the range; the iterator computes them from the
  same functor, so a mismatched pairing would corrupt the arithmetic.