// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/reporting/iassertionfailurereporting.md

#ifndef QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_IASSERTIONFAILUREREPORTING
#define QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_IASSERTIONFAILUREREPORTING

namespace qor{

    struct qor_pp_module_interface(QOR_REPORTING) IAssertionFailureReporting
    {
        virtual void AssertionFailure(const std::string& message);
    };

    qor_pp_module_interface(QOR_REPORTING) IAssertionFailureReporting*& AssertionFailureImpl();
}//qor

#endif//QOR_PP_H_SRC_QOR_ESSENTIALS_REPORTING_IASSERTIONFAILUREREPORTING
