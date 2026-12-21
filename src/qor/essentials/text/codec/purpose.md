Provides the character codecs and the code page registry: the Mib enum, the
code page classes (C, ASCII, UTF-8, UTF-16, UTF-32, ISO 8859-1 through -4),
and the process-wide registry that resolves an encoding to its page.

Consumed by qor_text (string classes resolve codecs through the registry) and,
once the shaping codec convergence lands, by qor_textshaping and qor_textsegment.
About 9 of the ~120 declared Mib pages are implemented; MBCS/DBCS codec logic
does not exist yet.