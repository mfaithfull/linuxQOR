# frozen bits mpl contract

Derived from the Frozen library (the file carries a 2022 copyright for
Giel van Schijndel; Apache-2.0 attribution kept after the QOR header).
A small meta-programming helper: `remove_cv` strips cv-qualifiers from
a type, with specialisations that recurse into `std::pair` element
types and into `bits::carray` element types.

The container use is in the frozen map constructor, which applies
`remove_cv_t` to the item array before sorting. Note the consequence of
the pair specialisation: it removes cv-qualifiers from the pair's
element types, including a `const` key qualifier, so it must only be
applied where dropping that `const` is intended or already moot.