# repository/mockrepositoryimpl.h contract

The out-of-line definitions of `MockRepository`: vtable rewiring, registration, dispatch, and
mock creation. Declarations live in mockrepository.h; the umbrella includes this header after
it.

## BasicRegisterExpect

Installs a registration's stub into the mock's synthetic table: it validates the function
index against the virtual-function limit and the base offset against the mocked type's size
(reporting InvalidFuncIndex/InvalidBaseOffset, which the default reporter terminates on),
creates the per-base-offset table when needed, records the (base offset, slot) to
registration-id mapping, and writes the stub pointer into the slot. Only the first
registration for a given (base offset, slot) rewires the slot; later registrations for the
same function add call records against the existing stub.

## RegisterExpectDestructor

Discovers the mocked type's destructor slot through the probe in detail/func_index.md,
installs `mock<T>::mockedDestructor` in it, registers a destructor call record, and — on
compilers that need an extra destructor slot entry — installs the same stub in the adjacent
slot.

## RegisterExpect_ overloads

- Member functions: decode the member pointer with `virtual_index`, take the matching
  `mockFuncs` stub as the replacement, wire it through `BasicRegisterExpect`, and add the
  call record. Volatile/const/volatile-const overloads cast away the qualifier and delegate.
- Free functions (static-function support only): patch the function through `Replace` and
  record the stub; repeats of the same function reuse the first patch.
- 32-bit Windows `__stdcall` variants exist for COM member functions and static functions.

## DoExpectation

Searches expectations, then never-calls, then optionals (each newest-first) and handles the
first applicable, matching registration; with nothing left it reports NoExpectationMatches and
then terminates if the reporter did not throw. The void path in mockrepository.h is the same
search without the terminate, since a void call has no value to produce.

## Mock

Constructs the mock for `base`, registers it with the repository, and returns it reinterpreted
as `base*`.