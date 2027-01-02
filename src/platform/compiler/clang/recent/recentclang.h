// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/compiler/clang/recent/recentclang.md

#ifndef QOR_PP_H_RECENTCLANG
#define QOR_PP_H_RECENTCLANG

#include <cstdlib>
#include <string>
#include <typeinfo>

#include <cxxabi.h>

namespace qor { namespace compiler {

    class RecentClangCompiler
    {
    private:

        std::string static inline interpret_demangle_result(int status, std::string& result)
        {
            switch (status)
            {
            case 0:
                return result;
            break;
            case 1:
                result = "No result from demangler";
            break;
            case -1:
                result = "memory allocation failure in demangler";
            break;
            case -2:
                result = "MANGLED_NAME is not a valid name under the C++ ABI mangling rules";
            break;
            case -3:
                result = "One of the arguments is invalid";
            break;
            default:
                result = "Incomprehensible demangler status";
            break;
            }
            return result;
        }

    public:

        RecentClangCompiler() = default;
        virtual ~RecentClangCompiler() = default;

        template< typename T>
        static std::string demangle()
        {
            int status = 1;
            char* demangled = abi::__cxa_demangle(typeid(T).name(), nullptr, nullptr, &status);
            std::string result(demangled != nullptr ? demangled : "");
            free(demangled);
            return interpret_demangle_result(status, result);
        }
    };

    typedef RecentClangCompiler CompilerBase;

}}//qor::compiler

#endif//QOR_PP_H_RECENTCLANG
