# ConstBuffer contract

`ConstBuffer<T>` is a non-owning window: a `const T*` plus a unit count. It
never allocates and never modifies; the caller must keep the referenced data
alive for the window's lifetime.

## C-string semantics

A window whose first unit is NUL is treated as empty: the (pointer, count)
constructor forces the count to zero, and `IsEmpty` reports true for a null
pointer, a zero count, or a leading NUL. The array constructor takes N-1
units, assuming a NUL-terminated literal. A buffer that legitimately begins
with a zero unit is therefore indistinguishable from an empty one.

## Access

`At` and `operator[]` report an out-of-range access through
`text::OutOfRangeError` and then read the requested unit anyway; the report
is continuable — it neither throws nor terminates — so bounds checking is the
caller's job. (MutableBuffer's equivalents return a zero unit instead of
reading; the two families differ here.)

`ToStdString` reinterprets the units as another character type via
reinterpret_cast — sound only between same-sized character types — and the
implicit conversion to `std::basic_string<T>` goes through it.

## View

`View` derives from `std::basic_string_view` and carries a reference to the
window it was made from; it does not own the buffer and dangles if the window
does. `operator->` and the conversion to `const T*` expose the raw pointer;
`IsNotNull` reports whether the pointer is set.

## Iterators

`begin`/`cbegin`/`end`/`cend` span the window with raw iterators. Reverse
iteration is defined only for a non-empty window: `rbegin` and `rend` are
formed by pointer arithmetic that leaves the window when the count is zero.

## OutOfRangeError

Implemented in constbuffer.cpp: it formats the index, count, element size and
buffer address and hands them to the reporting proxy as a continuable issue.
It returns; nothing about the call stops the offending access.