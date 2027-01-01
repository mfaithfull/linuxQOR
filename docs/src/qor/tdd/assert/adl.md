# Adl contract

`Adl` is an empty tag class whose only purpose is to make the assertion overload set
resolvable by argument-dependent lookup.

## Contract

- It carries no state, declares no members and is never used at run time; the assertion
  macros pass a default-constructed instance purely as a lookup anchor.
- The reason it exists: the `assert_that_internal` overloads live in a QOR namespace and
  are selected by the asserted expression's type. Without the anchor parameter, some
  compilers fail to find the overloads — Clang historically rejected the code outright and
  GCC accepted it only through a defect. The empty parameter forces the lookup rules to
  consider the overload set reliably across toolchains.
- The class is part of the assertion machinery's internal surface; authors never write it
  directly — the `qor_pp_assert_that` and `qor_pp_expect_that` macros supply it.

## Guarantees and assumptions

- Removing or changing the parameter would be a compile-compatibility change, not a
  behavioural one: the contract this type protects is "the overload set is found", and it
  must survive any rewrite of the dispatch layer as long as the anchor stays in the
  signatures.