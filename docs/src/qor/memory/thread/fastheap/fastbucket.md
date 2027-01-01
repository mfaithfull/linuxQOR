# fastbucket.h contract

One size class of `FastHeap`: a doubly linked chain of equal-capacity stack pages that
serves variable-sized blocks out of thread-heap memory.

## Design

- A bucket is configured with a page-unit count before use; its page capacity is the unit
  count times the stack page's block size. Pages are created lazily: the first is built on
  initialisation, and further pages are pushed only when the current page cannot serve a
  request.
- A request the current page cannot serve, but that still fits the class capacity, is
  retried against a freshly pushed page. A request that cannot be served from page memory
  at all falls back to direct thread-heap allocation, so the bucket never fails a request
  that fits its class.
- Every block served from a page carries a back-pointer to its owning page in front of the
  block, so release can find the page from a bare block address without the caller naming
  it.
- Releasing a block goes through its owning page. When a page empties while the bucket
  still holds more than one page, the page is unlinked and destroyed; when the last page
  goes, the bucket resets to its empty state. Releasing a block the bucket does not own
  raises `memoryexception`.
- The bucket object itself is allocated from the thread heap through its `operator new`
  and `operator delete`, so the heap's own bookkeeping does not depend on the heap it
  belongs to.
- Accounting counters report items in flight and pages held; `AllocatedSpace` sums the
  capacity of the page chain.

## Guarantees and assumptions

- The bucket assumes blocks are released through the same bucket that served them, with
  the size they were allocated with, because that is what selects the bucket and the
  back-pointer scheme.
- Page chaining is the bucket's responsibility; a page's links are managed only here.