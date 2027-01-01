// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/log/impactful.md

#ifndef QOR_PP_H_LOG_IMPACTFUL
#define QOR_PP_H_LOG_IMPACTFUL

#include "log.h"

namespace qor{ namespace log {

    class qor_pp_module_interface(QOR_LOG) Impactful : public Log
    {
    public:
        Impactful(const std::string& message);
        Impactful(const Impactful&);
        virtual ~Impactful() noexcept;
        Impactful& operator = (const Impactful& src);
        virtual void Handle();
    };

    template< typename... _p >
    void impact(const std::string& message, _p&&... p1)
    {
        issue<Impactful, const std::string&>(std::vformat(std::string_view(message), std::make_format_args(p1...)));
    }

    qor_pp_module_interface(QOR_LOG) void impact(const std::string& message);

}}//qor::log

#endif//QOR_PP_H_LOG_IMPACTFUL
