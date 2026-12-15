# essentials.h contract

An aggregation header for the essential runtime facilities. Including it pulls
in the commonly needed headers from the essentials subtree in one step: the
module declaration, GUID and polymorphic helpers from datastructures, the
objectcontext type-erasure wrappers, the current thread/process context
accessors, the reporting interfaces, the iterator base and the text string
headers.

## Guarantees and assumptions

- It is a convenience umbrella, not a module boundary: it declares nothing and
  owns no state, so it can be included freely from any QOR consumer.
- The test-driven-development header is included first so that the
  configuration and assertion machinery it depends on is established before
  the essentials headers that build on it are parsed. Consumers therefore get
  the QOR assertion macros and configuration macros for free.
- It assumes include paths resolve from the source root, so QOR headers are
  named by their source-root-relative path. The tdd header is reached by a
  relative path that steps out of the essentials folder; this is a legacy
  arrangement, not a pattern to copy.
- The iterator header it includes is the low-level `Iterator` template only;
  the ready-made linear and circular iterator aliases live in
  `iterators/iterators.h`, which this umbrella does not include. Consumers who
  want those aliases must include that header themselves.