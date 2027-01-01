# smallobjectpage.h contract

A bitmap-managed pool of fixed-size units: the working surface inside a small-object
bucket. One bit per unit records whether that unit is in use.

## Design

- The page carries its map and its unit pool in one allocation drawn from `FastHeap`. The
  map is sized so the pool holds a word-multiple of units, and the owner grows the map as
  the bucket's handed-out unit count grows, so pages widen as the class gets used. The
  page object itself is not separately allocated: its owner constructs it in place over
  `FastHeap` memory.
- Allocation scans the map for the first clear bit, marks it and returns the unit that bit
  names; a full page yields null.
- Release derives the unit index from the block's address — stepping back over the
  pointer-sized header the owner stamps in front of every unit — and clears the bit. A
  block that does not lie within the page is refused with false, which the owner turns
  into an error.
- Full and empty queries scan the map; the page keeps no counters of its own beyond the
  bits.
- The public `m_prev` link is the chaining hook the owning bucket uses to walk and cache
  pages; the page does not manage the chain.
- The page is neither copyable nor assignable.

## Guarantees and assumptions

- The page assumes units are released at the unit size it was constructed with and that
  the header in front of each unit is intact, because release derives the index from the
  address.
- The page assumes single-thread use; the bucket that owns it is thread-local state.