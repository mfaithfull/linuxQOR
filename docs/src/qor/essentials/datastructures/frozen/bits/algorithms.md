# frozen bits algorithms contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). Constexpr algorithm helpers over fixed-size
containers, in `qor::frozen::bits`.

- `quicksort` sorts an inclusive iterator range `[left, right]` using a
  median-of-ends pivot and partition; the container overload sorts a
  whole container by passing its last element as the right bound. The
  sort is not stable and the comparator must be a strict weak ordering.
- `lower_bound` uses a divide-and-conquer scheme specialised for sizes
  of the form 2^k − 1 and falling back to a rounded-up probe for other
  sizes; `binary_search` is `lower_bound` plus an equality check and
  answers presence.
- `next_highest_power_of_two` rounds a value up to a power of two;
  `log` returns the floor of the base-two logarithm.
- `bit_weight` and `select_uint_least_t` pick the widest unsigned
  intermediate type for the LCG in `random.h`; the `select_uint_least`
  functions are only ever used in unevaluated contexts (decltype), so
  no definition of them is required at link time.
- `equal` and `lexicographical_compare` mirror the `std::` names for
  frozen iterators.

Upstream Frozen semantics apply otherwise.