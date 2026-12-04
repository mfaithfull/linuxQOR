# HTML Events

`EventTarget` (`events/eventtarget.h`) is the `qor::SignalBase` root of the DOM
class hierarchy: `Node` derives from it, so `Document`, `Attr`, and every element
inherit the signal machinery transitively. Each DOM event is a named zero-argument
signal member on the class that receives it (`click`/`focus`/`blur` on `HTMLElement`,
`input`/`change` on form controls, `load` on loadable elements); firing is calling
the member, and the target is identified in a slot through `SlotBase::sender()`
(D99/D109-D111). Slots connect with `qor::connect` and die with the `Document`
identity cache that owns the wrappers. The Event class hierarchy,
`addEventListener`/`removeEventListener`, and capture/bubble dispatch are deferred
to a later effort (D100).
