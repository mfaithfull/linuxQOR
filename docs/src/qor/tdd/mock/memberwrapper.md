# memberwrapper.h contract

`MemberWrap<A>` gives a data member of type `A` inside a mock object a real lifetime: it
default-constructs `A` in place in the mock's storage and destroys it with the mock.

## Guarantees

- Construction is placement-new into the member's address inside the mock object; destruction
  calls the member's destructor explicitly. The mock owns wrappers as `TypeDestructable`s
  (see typedestructable.md), so member lifetimes end when the mock does.
- Registration happens through `MockRepository::Member(mock, &A::member)`, which converts the
  member pointer to the mock's layout and stores the wrapper.

## Assumptions

- The member's address lies within memory owned by the mock, and the mock outlives the
  wrapper; the wrapper knows only the member's address and type, not the mock type.
- `A` must be default-constructible and destructible; nothing else is required of it.