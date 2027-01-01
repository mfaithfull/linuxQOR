# smallobjectbucket.h contract

One fixed unit-size class of `SmallObjectHeap`: a set of bitmap-managed pages that hands
out identical units and recycles emptied pages.

## Design

- A bucket is configured with a unit size. Every unit it manages is that size plus a
  pointer-sized header, and the header carries a back-pointer to the unit's owning page.
- Pages are created from `FastHeap` memory and hold the bitmap map and the unit pool in
  one block. The bucket's own object storage also comes from `FastHeap` through its
  `operator new` and `operator delete`, so the bucket does not depend on the heap it
  belongs to.
- Allocation takes a unit from the most recent page, falling back to a cached page and
  then to a newly created page. A successful allocation stamps the page back-pointer in
  front of the unit and counts it.
- Releasing a unit goes through its page's back-pointer. When a page empties it is either
  cached for reuse or released, subject to the cache limit; flushing the cache releases
  page objects back to `FastHeap`. Releasing a unit the bucket cannot free raises
  `memoryexception`.
- The cache limit is set from the heap and bounds how many emptied pages are retained;
  accounting reports units in flight, cached pages and the limit.

## Guarantees and assumptions

- The bucket assumes units are released through the same bucket that served them, because
  the back-pointer scheme and the unit size tie a unit to its class.
- The bucket assumes single-thread use within the owning heap's thread.