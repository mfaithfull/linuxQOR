# JSON Conversion

Feasibility checks between the decoded JSON model (`qor::data::model::json`)
and the `qor::Property` tree. The checkers report whether a converter can carry
a value across without changing the shape or losing a scalar type; they do not
perform the conversion.

The JSON model is the parser/generator representation: null, true, false,
number, string, array and object. The Property tree is the reflection-oriented
representation: null, scalar `std::any`, vector, map and nested Property.
