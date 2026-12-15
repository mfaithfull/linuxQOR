# isinstance contract

`eager::is_instance<Type, T>` is true exactly when `T` is an instantiation of
the template template parameter `Type` with any arguments; every other type
yields `false_`. The match is by partial specialisation on the template's
identity, so argument count and kinds are irrelevant.

It lives in the eager namespace and resolves directly — there is no continuation
form. The result is a `bool_`, so callers read it with `::value`.