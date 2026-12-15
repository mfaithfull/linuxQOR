# fifo_map contract

A `fifo_map` is an associative container that presents its elements in
the order their keys were first inserted, while keeping logarithmic
lookup by key. It is built on a `std::map` whose comparator orders keys
by insertion timestamp rather than by key value: `fifo_map_compare`
maintains an `unordered_map` from key to timestamp and compares two
keys by looking up their timestamps.

## Ordering guarantees

- Iteration order is first-insertion order. A key that is erased and
  later re-inserted gets a fresh timestamp and therefore moves to the
  back of the order.
- Re-inserting a key that is already present does not move it: the
  timestamp map records the first insertion, and later timestamp
  assignments for an existing key are discarded by the underlying
  `unordered_map::insert`.
- Read-only operations (`at`, `find`, `count`, `equal_range`,
  `lower_bound`, `upper_bound`) never disturb the order. Mutating
  operations (`operator[]`, `insert`, `emplace`) register the key's
  timestamp before the element is placed, so the element lands at the
  back of the insertion order.
- `erase` removes both the element and its timestamp, so subsequent
  insertions of that key start a new position at the back.
- The timestamp counter only ever increases, so the order is a strict
  total order over distinct keys; the comparator treats a key with no
  timestamp as larger than any key that has one.

## What it assumes of callers

- `Key` must be hashable, equality-comparable and copyable (it lives in
  both the timestamp map and the ordered map).
- A custom `Compare` must expose the same `add_key`/`remove_key`
  registration interface as `fifo_map_compare`; the container drives
  the comparator through those calls on every mutation.

## Usage notes

- `operator[]` is the registration point for subscript access: it
  stamps the key and then default-constructs the value on first use.
- Copies preserve insertion order because the copy constructor carries
  the timestamp counter and rebuilds the ordered map through the
  comparator.
- `swap` exchanges contents wholesale: timestamp records and comparators
  travel with the elements they describe, and each ordered tree is
  rebuilt against its own records, so both maps keep iterating in their
  own first-insertion order and insertions after a swap still land at the
  back.
- The comparison operators (`==`, `<`, ...) delegate to the internal
  `std::map`. Because the comparator is timestamp-based and timestamps
  are instance-local, equivalence between two different `fifo_map`
  instances is not meaningful; use them only in contexts where the
  comparator's notion of "equal" is the intended one.