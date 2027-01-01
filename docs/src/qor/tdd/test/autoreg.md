# AutoReg contract

`AutoReg` is the stateless registration token: constructing one registers a test case with
the factory singleton. It has no members and no methods beyond its constructor.

## Contract

- The constructor takes the case name, its source location and the test function, builds a
  `TestCase`, and hands it to `Factory::Instance().Register`. The object itself is never
  referenced again; its only purpose is that construction happens at static
  initialisation, which is when cases enter the registry.
- The registration macros create these objects as static locals of the translation unit,
  one per case. Because the factory is a Meyers singleton, construction order between
  translation units does not matter — the first construction creates the factory on
  demand.
- A case is discoverable exactly when its `AutoReg` has been constructed, i.e. when its
  translation unit is linked into the executable and static initialisation has run. An
  object file dropped from the link simply never appears in the registry; there is no
  error, so registration coverage is a link-time property.