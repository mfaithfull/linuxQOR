# make_function

## Contract

`make_function()` and the `qor_pp_make_function` macro provide automatic type deduction for creating `Function` and `MemberFunction` objects from function addresses, member function addresses, and callables.

## Macro: qor_pp_make_function

```cpp
#define qor_pp_make_function(x, ...) \
    qor::tef::make_function<decltype((x)), (x)>(__VA_ARGS__)
```

**Purpose**: Simplifies passing function addresses as template arguments

**Usage**:
```cpp
void Foo(int x);
auto func = qor_pp_make_function(&Foo);  // Function<void(int)>

struct Object { void Bar(int); };
Object obj;
auto func = qor_pp_make_function(&Object::Bar, &obj);  // Function<void(int)>
```

## Function Overloads

### From Function Pointer (Free/Static Function)

```cpp
template <typename FuncPtr, FuncPtr func_ptr>
std::enable_if_t<IsFunctionPointer<FuncPtr>::value, 
    Function<typename FunctionTraits<FuncPtr>::FunctionType>>
make_function();
```

**Usage**:
```cpp
void Foo(int x);
auto func = make_function<decltype(&Foo), &Foo>();
// or: auto func = qor_pp_make_function(&Foo);
```

**Limitation**: Cannot deduce type for overloaded functions

### From Member Function Pointer (No Object)

```cpp
template <typename FuncPtr, FuncPtr func_ptr>
std::enable_if_t<std::is_member_function_pointer<FuncPtr>::value, 
    MemberFunction<FuncPtr>>
make_function();
```

**Usage**:
```cpp
struct Object { void Bar(int); };
auto mf = make_function<decltype(&Object::Bar), &Object::Bar>();
// or: auto mf = qor_pp_make_function(&Object::Bar);
```

**Result**: `MemberFunction<void (Object::*)(int)>`

**Limitation**: Cannot deduce type for overloaded functions

### From Member Function + Object Pointer

```cpp
template <typename FuncPtr, FuncPtr func_ptr>
typename std::enable_if<std::is_member_function_pointer<FuncPtr>::value, 
    Function<typename FunctionTraits<FuncPtr>::FunctionType>>::type
make_function(typename FunctionTraits<FuncPtr>::Class* object);
```

**Usage**:
```cpp
Object obj;
auto func = make_function<decltype(&Object::Bar), &Object::Bar>(&obj);
// or: auto func = qor_pp_make_function(&Object::Bar, &obj);
```

**Result**: `Function<void(int)>` with object bound

**Guarantees**: Raises `Error::kInvalidObject` if object pointer is null

### From Member Function + Shared Pointer

```cpp
template <typename FuncPtr, FuncPtr func_ptr>
typename std::enable_if<std::is_member_function_pointer<FuncPtr>::value, 
    Function<typename FunctionTraits<FuncPtr>::FunctionType>>::type
make_function(const std::shared_ptr<typename FunctionTraits<FuncPtr>::Class>& object);
```

**Usage**:
```cpp
auto obj = std::make_shared<Object>();
auto func = make_function<decltype(&Object::Bar), &Object::Bar>(obj);
// or: auto func = qor_pp_make_function(&Object::Bar, obj);
```

**Result**: `Function<void(int)>` with shared pointer keeping object alive

### From MemberFunction + Object

```cpp
template <typename MemberFunctionType, typename ObjectType>
std::enable_if_t<IsMemberFunction<MemberFunctionType>::value, 
    Function<typename FunctionTraits<typename MemberFunctionType::FunctionPointerType>::FunctionType>>
make_function(const MemberFunctionType& obj_function, const ObjectType& object);
```

**Usage**:
```cpp
auto mf = qor_pp_make_function(&Object::Bar);
auto func1 = make_function(mf, &obj);      // Raw pointer
auto func2 = make_function(mf, shared_obj); // Shared pointer
```

**Result**: `Function<void(int)>` with member function bound to object

### From Callable/Lambda

```cpp
template <typename Callable>
Function<typename FunctionTraits<CallableType<Callable>>::FunctionType>
make_function(Callable&& callable);
```

**Usage**:
```cpp
auto func = make_function([](int x) { std::cout << x; });
auto func = make_function(my_functor);
```

**Result**: Function type deduced from callable's `operator()`

**Limitation**: Cannot deduce type if callable's `operator()` is overloaded

**Guarantees**:
- Callable is copied or moved into heap storage
- Must be copy-constructible

## Type Deduction Rules

1. **Free/Static Function**: Deduces `Function<Return(Args...)>`
2. **Member Function (no object)**: Deduces `MemberFunction<ReturnType (Class::*)(Args...)>`
3. **Member Function + Object**: Deduces `Function<Return(Args...)>`
4. **Callable**: Deduces from `FunctionTraits<CallableType>::FunctionType`

## Overloaded Functions

When functions are overloaded, `make_function` cannot deduce which version to use. Must use explicit template syntax:

```cpp
struct Object {
    int Foo() { return 1; }
    int Foo(int) { return 2; }
};

// Cannot deduce:
auto func = qor_pp_make_function(&Object::Foo);  // Error!

// Must specify:
auto func1 = Function<int()>::FromMemberFunction<Object, &Object::Foo>(&obj);
auto func2 = Function<int(int)>::FromMemberFunction<Object, &Object::Foo>(&obj);
```

## Const/Volatile Qualifications

For const member functions, the object must respect constness:

```cpp
struct Object {
    void Bar() const;
};

const Object const_obj;
auto func1 = qor_pp_make_function(&Object::Bar, &obj);      // Works (non-const obj)
auto func2 = qor_pp_make_function(&Object::Bar, &const_obj); // Works (const obj)
```

Both deduce as `Function<void()>`, but the member function's const qualification is matched.

## Performance

- Function addresses: No heap allocation
- Member functions with raw pointers: No heap allocation
- Member functions with shared pointers: Shared pointer copied (no heap for the function itself)
- Lambdas/callables: Heap allocation required

## Error Handling

- `Error::kInvalidObject`: Object pointer is null
- `Error::kInvalidFunction`: Function is null (at call time)