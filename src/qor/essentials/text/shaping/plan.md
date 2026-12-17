# Implementation plan for qor_textshaping

## 1. Port Jimmy Lefevre's kb_text_shape.h to a QOR conventions compliant, clean code implementation without breaking it

### A. copy the original header kb_text_shape.h to qor_textshaping.h and make sure it compiles

### B. Replace as many of the KBTS_* macros with existing qor_pp_* equivalents as possible. e.g. KBTS_NOINLINE is replaced with `static qor_pp_noinline`. KBTS_EXPORT goes away entirely as not needed in a C++ context. No Compiler, Hardware or platform specific definitions or conditions can remain in qor_textshaping.h Each belongs in qor_compiler, qor_arch or platform/os/xxx headers.

### C. break files out of qor_textshaping.h by extracting a block of lines representing a single type or a single function into a new file with QOR license, attribution and it's own include guard. Then #include the new file at the extraction point in qor_textshaping.h. In the limit this leaves qor_textshaping as a pure aggregate header that includes the set of new headers and encodes the dependency order directly. After each stage of the transformation qor_textshaping.h must still compile.

### D. Every extracted header can now be given a .cpp file which has the QOR boilerplate for a cpp file and all the prerequisite includes for the extracted header as determined by qor_textshaping.h. The new .cpp file can be added to the CMakeLists.txt to make a new TU which must compile. The implementation of the functions in the extracted header can then be moved to the new .cpp file (inside the qor::textshaping namespace) with their declarations in the extracted header within the qor::textshaping namespace. The new TU must still compile.

### E. Deduplicate any code in qor_textshaping which replicates functionality already in qor_unicode. Take a dependency on qor_unicode as nessary.

### F. Examine the potential API exposed by qor_textshaping. Decide what to export, with qor_pp_module_interface(QOR_TEXTSHAPING). Possibly refactor or wrap some functioanlity to get a clean coherent library interface.

### G. Add tests of the qor_textshaping interface to QORTest

## 2. Add as much of the missing functionality as possible