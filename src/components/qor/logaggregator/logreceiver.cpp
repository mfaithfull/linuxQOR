// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// doc: docs/src/components/qor/logaggregator/logreceiver.md

#include "src/configuration/configuration.h"

#include <cassert>
#include <iostream>

#include "logreceiver.h"
#include "src/platform/platform.h"

using namespace qor::platform;
using namespace qor::io;

namespace qor { namespace components{

    LogReceiver::LogReceiver() :
        m_running(true),
        m_writeToStandardOutput(true),
        m_writeToFileSystem(false),
        m_logRollLimit(100),
        m_logRollNumber(0),
        m_totalSizeLimit(100 * 1024 * 1024),
        m_fileSizeLimit(10 * 1024 * 1024)
    { }

    LogReceiver::~LogReceiver() noexcept = default;

    void LogReceiver::WriteToStandardOutput(bool write)
    {
        std::scoped_lock<std::mutex> lock(m_mutex);
        m_writeToStandardOutput = write;
    }

    void LogReceiver::WriteToFileSystem(filesystem::Path path, const std::string& fileNamePrefix)
    {
        auto filesystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();

        filesystem::Index pathIndex(path,"");
        if(!pathIndex.Exists())
        {
            filesystem->MakeDir(path);
        }
        std::string strFileName;
        filesystem::Index index;
        size_t fileSize = 0;
        std::scoped_lock<std::mutex> lock(m_mutex);
        m_path = path;
        m_fileNamePrefix = fileNamePrefix;
        do
        {
            strFileName = std::format("{0}{1}.log",fileNamePrefix, m_logRollNumber);
            index.Set(path, strFileName);
        }while(index.Exists() && (++m_logRollNumber < m_logRollLimit) && ((fileSize += index.Size()) < m_totalSizeLimit));

        filesystem::Index logFileIndex(path, strFileName);

        m_refLogFile = filesystem->Open(logFileIndex,
            OpenFor::ReadWrite, logFileIndex.Exists() ? WithFlags::Append :
            WithFlags::CreateNew | WithFlags::Exclusive
        );
        if(m_refLogFile.IsNotNull())
        {
            m_writeToFileSystem = true;
        }
    }

    void LogReceiver::RollOver()
    {
        std::scoped_lock<std::mutex> lock(m_mutex);

        auto filesystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();

        size_t totalSize = 0;
        filesystem::Index index;
        for(unsigned int i = 0; i <= m_logRollNumber; ++i)
        {
            index.Set(m_path, std::format("{0}{1}.log", m_fileNamePrefix, i));
            if(index.Exists())
            {
                totalSize += index.Size();
            }
        }

        if(totalSize >= m_totalSizeLimit)
        {
            m_logRollNumber = 0;
        }
        else
        {
            ++m_logRollNumber;
        }

        std::string strFileName = std::format("{0}{1}.log", m_fileNamePrefix, m_logRollNumber);
        filesystem::Index logFileIndex(m_path, strFileName);

        m_refLogFile = filesystem->Open(logFileIndex, OpenFor::ReadWrite,
            logFileIndex.Exists() ? WithFlags::Truncate : WithFlags::CreateNew | WithFlags::Exclusive
        );
        if(m_refLogFile.IsNotNull())
        {
            m_writeToFileSystem = true;
        }
    }

    void LogReceiver::Stop()
    {
        m_running = false;
        m_alarm.notify_one();
    }

    void LogReceiver::queueSlot(PendingSlot data, ConnectionKind /*type*/)
    {
        std::scoped_lock<std::mutex> lock(m_mutex);
        m_array.push_back(std::move(data));
        m_alarm.notify_one();
    }

    bool LogReceiver::compareThreads() const
    {
        return false; // always queue the slot to the receiver thread
    }

    void LogReceiver::Listen()
    {
        constexpr std::chrono::milliseconds long_sleep_time(250);
        while (m_running)
        {
            std::unique_lock<std::mutex> lock(m_mutex);

            if (!m_array.empty())
            {
                auto data = std::move(m_array.front());
                m_array.pop_front();
                lock.unlock();
                data(); // call the slot
                continue;

            }

            m_alarm.wait_for(lock, long_sleep_time);
        }
    }

    void LogReceiver::ReceiveLog(std::string logEntry)
    {
        bool rollOver = false;
        {
            std::scoped_lock<std::mutex> lock(m_mutex);

            if(m_writeToStandardOutput)
            {
                std::cout << logEntry;
                std::flush(std::cout);
            }

            if(m_writeToFileSystem)
            {
                m_refLogFile->Write((unsigned char*)(logEntry.data()), logEntry.size());
                rollOver = m_refLogFile->GetSize() >= m_fileSizeLimit;
            }
        }

        if(rollOver)
        {
            RollOver();
        }
    }

}}//qor::components
