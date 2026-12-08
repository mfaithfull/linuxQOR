// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"
#include "sdk/app.h"

#include <iostream>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;

//An issue with no handler on the stack escalates - Warning to Continuable to
//Serious to a throw (error.h, warning.cpp:36, continuable.cpp:43). A throw raised
//while another exception is already unwinding is std::terminate, so the run dies
//with no report. This handler prints every issue and resolves it, which both keeps
//the run alive and gives one place to see what went wrong before it becomes an
//exception. Modelled on Win32ErrorHandler (api_layer/kernel/errorhandler.h).
class TestIssueHandler : public qor::IssueHandler<qor::ErrorBase>
{
public:

	virtual bool Handle(const qor::ErrorBase& error) override
	{
		std::cerr << "[ISSUE] " << qor::SeverityNames[static_cast<int>(error.GetSeverity())]
		          << ": " << error.what().Content() << std::endl;
		return true;
	}
};

int main(int argc, const char** argv, char** /*env*/)
{
	return AppBuilder().Build<Application>("Test Devices")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                TestIssueHandler issueHandler;
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test Devices Module", qor_pp_module_ver_string );
	return QORModule;
}