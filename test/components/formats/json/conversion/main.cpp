// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"

int main(int argc, const char** argv, char** /*env*/)
{
    return qor::test::Factory::Instance().main(argc, argv);
}

qor::Module& ThisModule(void)
{
    static qor::Module QORModule("Querysoft Open Runtime: Test JSON Conversion Module", qor_pp_module_ver_string);
    return QORModule;
}
