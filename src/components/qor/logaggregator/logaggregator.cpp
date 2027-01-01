// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// doc: docs/src/components/qor/logaggregator/logaggregator.md

#include "src/configuration/configuration.h"

#include <cassert>
#include <iostream>

#include "logaggregator.h"
#include "src/framework/app/role/role.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/qor/essentials/current/currentthread.h"

qor_pp_module_provide(QOR_LOGAGGREGATOR, LogAggregatorService)

namespace qor { namespace components{

    LogAggregatorService::LogAggregatorService() = default;

    LogAggregatorService::~LogAggregatorService() noexcept
    {
        if(m_thread.has_value() && m_thread->Joinable())
        {
            m_receiver.Stop();
            m_thread->Join();
        }
    }

    void LogAggregatorService::Setup()
    {
        if(!m_thread.has_value())
        {
            m_thread.emplace([this]()->void
            {
                CurrentThread::GetCurrent().SetName("Log Aggregator");
                m_receiver.Listen();
            });
        }
    }

    void LogAggregatorService::Shutdown()
    {
        m_receiver.Stop();
        if(m_thread.has_value() && m_thread->Joinable())
        {
            m_thread->Join();
        }
    }

    LogReceiver& LogAggregatorService::Receiver()
    {
        return m_receiver;
    }

}}//qor::components
