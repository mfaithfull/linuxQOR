# codepages contract

codepages.h is the aggregation header for the concrete code page family: it
includes every page implementation header, so one include brings in C, ASCII,
UTF-8, UTF-16, UTF-32 and the ISO 8859-1/-2/-3/-4 pages, each of which
specialises `charset_of` for its Mib.

codepages.cpp is a translation unit with no definitions; its purpose is to
compile the aggregation header as part of the module, keeping the family's
headers honest in the build.