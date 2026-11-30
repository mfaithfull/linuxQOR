Status: Interim
Not ready for the overall 0.5 interim release

qor_property is a prototype.
it is header-only and covered by test/property/test_property.cpp.

ToStruct and FromStruct are now recursive: a nested struct becomes a nested
Property and round-trips back, binding from a nested Property, a
PropertyVector of fields or a PropertyMap keyed by field name. See
review301126.md 1.2 and 5.5.

The JSON conversion promised in purpose.md is now implemented in both
directions in qor_jsondata (`Value::FromProperty` and `Value::ToProperty`).
See review301126.md 6.
