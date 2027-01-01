# basemock.h contract

`base_mock` is the non-template base of every mock and the home of the virtual-table surgery
the mock library performs. It knows nothing about the mocked type.

## Guarantees

- `rewriteVft(newVf)` swaps the object's virtual-table pointer for `newVf` and returns the
  previous one, so a caller can redirect dispatch and later restore it.
- `unwriteVft()` restores the object's original virtual-table pointer, reading it from the
  metadata slot the mock's synthetic table keeps for that purpose (see mock.md).
- `destroy()` unwrites the virtual table and then deletes the object. The repository
  destroys mocks exclusively through `destroy()`; deleting a mock through a base pointer
  without unwriting first would run the wrong destructor.

## Assumptions

- `unwriteVft` assumes the synthetic-table layout established by `mock<T>`'s constructor:
  the original virtual-table pointer sits at the fixed metadata offset reserved behind the
  virtual-function limit.
- The class is virtual only so mocks can be held and destroyed through `base_mock*`; it
  carries no state.