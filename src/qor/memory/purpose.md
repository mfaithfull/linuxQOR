Intends to provide integrated memory management, smart pointer and injection facilities for the QOR

memory is acquired and release using a layered approach

memory sources /sources acquire raw memory from the OS, standard library, new & delete or a per thread special heap (see /thread)

allocators /allocators acquire memory from sources and own the layout of those memory chunks

instancers /instance decide whether to allocate fresh, recycle or hand out an existing instance.

factories /factory decide which concrete object type to make when an object instance is requested.
They use the registered types in the typeregistry from /injection to decide

All of the above is layered behind references (see /reference) which provide smart pointers that integrate the memory allocation scheme. newref.h is the key header used by clients for the new_ref<T,...>(...) and new_array_ref<T,...> functions
Several underlying reference types are supported all of which use RAII to ensure memory safety. The default Ref<T> is a two layer smart pointer, the inner SharedRef<T> maintains the count and the real object pointer. The outer Ref<T> is a pointer to the inner SharedRef<T>. This keeps Ref<T> pointer sized and allows SharedRef<T> to own a full (configurable) synchronization object for safe multithreaded access. A different design to std smart pointers.
std smart pointer integration is however provided by the factory layer so you can declare your type to be referenced by std::unique_ptr<T> and that's what you'll get back from new_ref<T>. The fudging in of std deleters is managed so you don't have to worry about it but this excludes the use of std custom allocators, standard and pmr alike, with the QOR memory system.
