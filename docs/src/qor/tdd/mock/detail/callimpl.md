# detail/callimpl.h contract

The tuple-to-argument-list expansion behind `invoke` (see invoke.md).

- `call_impl` recurses, accumulating one tuple index per step, until every index has been
  collected; the terminal specialisation calls the functor with the accumulated indices via
  `std::get`. The empty-tuple case is selected by the caller without recursion.
- It is an implementation detail of the mock namespace: no consumer should call it directly;
  `invoke` is the supported name.