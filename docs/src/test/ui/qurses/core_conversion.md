# core_conversion

Headless conversion tests: the key surface (HasKey bounds, KeyName, Unctrl), the inert pre-init screen state, and QPD v1 window serialization — putwin/getwin round-trip of a top-level window (geometry, cells, attributes, touch state), rejection of old-format ("PDC"-marked) dumps, and subwindow hierarchy with line sharing across a dump/reload.

The subwindow case resolves the reconstructed parent before any teardown so the pointer stays valid across child deletion.