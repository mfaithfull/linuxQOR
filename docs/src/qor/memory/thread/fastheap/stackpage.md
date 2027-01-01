# stackpage.h contract

A bump-allocated chunk of thread-heap memory carved into variable-sized blocks; the working
surface inside a fast heap bucket.

## Design

- The page is sized in page units times its block-size constant. The backing store is
  allocated from the thread heap on initialisation, once; an uninitialised page holds
  nothing and allocates nothing.
- Allocation carves a block plus a pointer-sized header from the top of the page. The
  header carries the page's own pointer, which is how release finds the owning page from a
  bare block address. A request that does not fit the remaining page returns null.
- Reclamation is stack-like: only the most recently carved block can be popped back.
  Releasing a block that is not at the top leaves its space recorded as spent until the
  page's item count reaches zero, at which point the top of the page resets to the start
  and the whole page becomes reusable again.
- Release validates that the block lies within the page and returns false otherwise; the
  owning bucket turns that refusal into an error.
- The page object's own storage comes from the thread heap through its `operator new` and
  `operator delete`.
- The next and previous links expose the page's place in its owner's chain; the page does
  not manage the chain itself.

## Guarantees and assumptions

- The page assumes blocks are released with the same size they were allocated with and
  that the back-pointer header in front of each block is intact, because release derives
  the block's extent from the size argument.
- The page assumes single-thread use; the bucket that owns it is thread-local state.