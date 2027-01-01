# detail/func_index.h contract

The virtual-function indexing machinery: how a member-function pointer written by a test is
translated into the (base offset, virtual-table slot) pair the mock library needs to rewire
a vtable slot, plus the probe that discovers destructor slots and the helper that strips a
member pointer down to a raw function pointer.

## virtual_index

Decodes the compiler's member-pointer representation:

- Itanium-ABI compilers (GCC, Clang): the pointer's low bit marks virtual and the base-offset
  word gives the table offset. ARM moves the virtual bit into the base-offset word and shifts
  it, and is handled separately.
- MSVC: the pointer addresses a thunk whose bytes are disassembled to recover the vtable
  offset; relative-jump chains and the `mov ecx, this; jmp [table + offset]` shapes are
  recognised, with a 64-bit adjustment for the REX prefix.
- EDG-family compilers: the pointer carries delta, virtual index and vtable-displacement
  fields directly.
- Any other compiler is a compile-time error: no virtual indexing is available.
- A non-virtual member pointer decodes to an invalid pair; registering one is not supported
  and fails through the repository's validity checks (InvalidFuncIndex / InvalidBaseOffset).

## func_index

The destructor probe: a class whose virtual functions each record the slot number they were
reached through. Registering a destructor expectation performs a destructor dispatch through
this probe so the destructor's slot number is recorded, then converts it with the platform's
`function_base`/`function_stride` (see repository/mockrepositoryimpl.md).

## getNonvirtualMemberFunctionAddress

Strips a member pointer's encoding to the raw function pointer used inside synthetic tables;
the encoding differs for EDG-family compilers.