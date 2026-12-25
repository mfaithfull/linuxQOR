Provides the character codecs and the code page registry: the Mib enum, the
code page classes (C, ASCII, UTF-8, the UTF-16/UTF-16LE/UTF-16BE and
UTF-32/UTF-32BE/UTF-32LE families, the ISO 10646 UCS-2/UCS-4 and profiled
pages, CESU-8, UTF-7 and UTF-7-IMAP, ISO 8859-1 through -4, ISO 8859-15,
and the Class D CJK/multi-byte codecs — EUC-KR, Shift_JIS, Windows-31J,
EUC-JP, Extended_UNIX_Code_Fixed_Width_for_Japanese, KS_C_5601-1987,
GB_2312-80, GB2312, GBK, GB18030, Big5, VIQR), and the process-wide registry
that resolves an encoding to its page.

Consumed by qor_text (string classes resolve codecs through the registry) and,
once the shaping codec convergence lands, by qor_textshaping and qor_textsegment.
62 of the ~250 declared Mib pages are implemented. Task 3 added the Class D
CJK/multi-byte codecs (DBCS and variable-width logic) on top of the single-byte
and Unicode-transform families. Two Class D Mibs remain deferred as known gaps:
JIS_X0212-1990 (no standalone byte encoding) and Big5-HKSCS (no openly-licensed
mapping source).