# detail/reverse.h contract

`reverse_order(container)` is a range adapter that makes a range-for iterate a container
backwards, so the repository can search its registrations newest-first.

- Expectation matching is last-registered-first: when several registered calls could answer a
  dispatch, the most recently registered matching one wins. The adapter exists so the search
  loops read as ordinary range-for without copying the container.
- The wrapper holds a reference; the container must outlive the loop.