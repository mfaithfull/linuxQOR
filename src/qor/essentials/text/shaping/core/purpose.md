qor_textshaping core subsystem.

The lowest layer of the ported shaping module: foundational utilities extracted
from qor_textshaping.h that everything else depends on. Currently holds the
allocator and arena (memory management); as extraction continues it will also
carry the shared helper macros and byte-swap utilities. These are internal to
the module, not part of the exported interface.