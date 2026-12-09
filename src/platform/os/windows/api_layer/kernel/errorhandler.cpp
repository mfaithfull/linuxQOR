// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/kernel/errorhandler.md

#include "src/configuration/configuration.h"

#include <string>
#include <format>

#include "errorhandler.h"
#include "src/qor/flyers/error/error.h"
//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "kernel32.h" //kernel32.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api {

    //Returns the last Win32 error, in string format. Returns an empty string if there is no error.
    std::string GetLastErrorAsString(const DWORD& errorMessageID)
    {
        //Get the error message ID, if any.
        if(errorMessageID == 0) {
            return std::string(); //No error message has been recorded
        }

        LPSTR messageBuffer = nullptr;

        //Ask Win32 to give us the string version of that message ID.
        //The parameters we pass in, tell Win32 to create the buffer that holds the message for us (because we don't yet know how long the message string will be).
        size_t size = FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                                    NULL, errorMessageID, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&messageBuffer, 0, NULL);

        //Copy the error message into a std::string.
        std::string message(messageBuffer, size);

        //Free the Win32's string's buffer.
        LocalFree(messageBuffer);

        //Failure to get the error message will clobber the last error, so restore it.
        if(::GetLastError() != errorMessageID)
        {
            SetLastError(errorMessageID);
        }

        return message;
    }

    bool Win32ErrorHandler::Handle(const qor::ErrorBase& error)
    {
        DWORD errorMessageID = ::GetLastError();
        qor::IssueHandler<qor::ErrorBase>* parent = dynamic_cast<qor::IssueHandler<qor::ErrorBase>*>(m_Previous);
        switch(error.what().GetSeverity())
        {
            case Severity::Note:
                ::OutputDebugStringA(error.what().Content().c_str());
                return true;
            case Severity::Warning:
                ::OutputDebugStringA(error.what().Content().c_str());
                return true;
            case Severity::Continuable_Error:
                {
                    std::string message = GetLastErrorAsString(errorMessageID);
                    ::OutputDebugStringA(std::format("{0}. Windows error: {2} status - {1}",error.what().Content(), message, errorMessageID, errorMessageID).c_str());
                    if(parent)
                    {
                        return parent->Handle(new_ref<qor::Continuable>(std::format("{0}. Windows error: {2} status - {1}",error.what().Content(), message, errorMessageID).c_str()));
                    }
                }
                return false;
            case Severity::Serious_Error:
                {
                    std::string message = GetLastErrorAsString(errorMessageID);
                    ::OutputDebugStringA(std::format("{0}. Windows error: {2} status - {1}",error.what().Content(), message, errorMessageID).c_str());
                    if(parent)
                    {
                        return parent->Handle(new_ref<qor::Serious>(std::format("{0}. Windows error: {2} status - {1}",error.what().Content(), message, errorMessageID).c_str()));
                    }
                }
                return false;
            case Severity::Fatal_Error:
                {
                    std::string message = GetLastErrorAsString(errorMessageID);
                    ::OutputDebugStringA(std::format("{0}. Windows error: {2} status - {1}",error.what().Content(), message, errorMessageID).c_str());
                    if(parent)
                    {
                        return parent->Handle(new_ref<qor::Fatal>(std::format("{0}. Windows error: {2} status - {1}",error.what().Content(), message, errorMessageID).c_str()));
                    }
                }
                return false;
        }
        return false;
    }
}}}//qor::win::api