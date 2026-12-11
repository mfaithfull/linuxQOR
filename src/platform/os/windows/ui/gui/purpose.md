winqor_gui provides a Windows native GUI class library

This library implements the portable GUI concepts of the QOR, specifically for the Windows Operating System

It provides the core GUI mechanism, Window object, message filtering view handlers and message loop support
Windows UI message loops are inherently tied to a single thread so while we may have multiple UI threads, every Window is bound to exactly one thread. All its messages must be handled on that thread and all its rendering takes place on that thread using GDI objects bound to that thread.
We use a PerThread object to ecapsulate this per thread state. The PerThread owns a MessageHandler which implements the message loop idiom.

Message handling is filtered through a customizable tree of objects derived from BaseWindowPartHandler. Each BaseWindowPartHandler either handles the message itself, handles it by passing it to its children, or gives up and its parent tries the next sibling.
