# HTML Events

`EventTarget` (`events/eventtarget.h`) is the `qor::SignalBase` root of the DOM
class hierarchy: `Node` derives from it, so `Document`, `Attr`, and every element
inherit the signal machinery transitively. Each DOM event is a named zero-argument
signal member on the class that receives it (`click`/`focus`/`blur` on `HTMLElement`,
`input`/`change` on form controls, `load` on loadable elements); firing is calling
the member, and the target is identified in a slot through `SlotBase::sender()`
(D99/D109-D111). Slots connect with `qor::connect` and die with the `Document`
identity cache that owns the wrappers.

Alongside the signals, `EventTarget` implements the standard DOM event surface:
`Event` (`events/event.h`) carries type, target, and capture/bubble state;
`EventListener` (`events/eventlistener.h`) is the callback interface a client
implements; `addEventListener`/`removeEventListener` register and deregister a
listener for a type, and `dispatchEvent` invokes the registered listeners.
Registration is backed by an internal `EventSignal` (`events/eventsignal.h`) keyed
by event type, so signal slots and `EventListener` registrations share one
dispatch path.
