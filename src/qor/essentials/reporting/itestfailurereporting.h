// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/reporting/itestfailurereporting.md

#ifndef QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_ITESTFAILUREREPORTING
#define QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_ITESTFAILUREREPORTING

namespace qor{

    struct qor_pp_module_interface(QOR_REPORTING) ITestFailureReporting
    {
        virtual void TestFailure(const std::string& message);
    };

    qor_pp_module_interface(QOR_REPORTING) ITestFailureReporting*& TestFailureImpl();
}//qor

#endif//QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_ITESTFAILUREREPORTING
