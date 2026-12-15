# tflink contract

`tflink<T>` is an intrusive singly-linked list node that carries a value
of type `T`. It is the hand-rolled chaining primitive for structures that
need their own links rather than a standard container.

## Guarantees

- `T` must be default-constructible; the default constructor value-
  initialises the item, and the converting constructor copies or moves
  the item in.
- `Item()` gives mutable access to the carried value.
- `Append(next)` chains `next` onto the list, but always at the end: it
  walks from this node to the current tail and links there, regardless
  of where in a larger list this node sits. The comment in the source
  states this explicitly — appending through a middle node still appends
  at the true end.
- The link pointer `m_Next` is protected, so only the node itself or a
  derived type can maintain the chain; `tflink` does not own or free
  anything it links to.

## What it assumes of callers

- The caller maintains the chain: `tflink` provides no traversal, no
  iteration and no deletion.
- Appending a node that is already part of the same chain creates a
  cycle; nothing detects this, so the caller must keep chains acyclic.
- The implicit copy constructor copies both the item and the link
  pointer, so a copied node aliases the tail of the original's chain.
  Copies of chained nodes are therefore unsafe unless the caller
  reconstructs the chain.