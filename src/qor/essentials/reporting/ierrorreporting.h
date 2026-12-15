// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/reporting/ierrorreporting.md

#ifndef QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_IERRORREPORTING
#define QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_IERRORREPORTING

namespace qor{

    class qor_pp_module_interface(QOR_REPORTING) IErrorReporting
    {
    public:

        IErrorReporting();
        IErrorReporting(const IErrorReporting&);
        IErrorReporting& operator = (const IErrorReporting&);
        ~IErrorReporting() noexcept;

        virtual void note(const std::string& message);
        virtual void warning(const std::string& message);
        virtual void continuable(const std::string& message);
        virtual void serious(const std::string& message);
        virtual void fatal(const std::string& message);
    };

    qor_pp_module_interface(QOR_REPORTING) IErrorReporting*& ErrorImpl();
}//qor

#endif//QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_IERRORREPORTING
