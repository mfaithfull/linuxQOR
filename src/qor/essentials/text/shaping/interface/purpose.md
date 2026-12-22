qor_textshaping interface subsystem.

The exported public API of the module: the six category classes that wrap the
unchanged api.h entry points for consumers — ShapeContext, ShapeDirect, ShapeFont,
ShapeConfig, ShapeGlyphs and ShapeOther — each marked
qor_pp_module_interface(QOR_TEXTSHAPING). ShapeBreaking moved to qor_textsegment
(qor_text_plan_3 D-1, segment/interface/shape_breaking.*). The TS structs and enums stay the data
vocabulary; the classes are the callable surface over the streaming api.h
functions, and each exposes its underlying TS handle through a documented
accessor. These translation units are compiled into qor_textshaping only
(library-only source list), never into the drift driver, which compiles without
QOR_TEXTSHAPING defined. All six classes are present (plan steps F2-F5 are
complete; ShapeBreaking re-homed to qor_textsegment); the folder is the home of the module boundary. Design:
src/qor/essentials/text/Shaping_StepF_design.md.