// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/responsegenerator/context.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATORCONTEXT
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATORCONTEXT

#include "src/platform/compiler/compiler.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/data/pipeline/pipeline.h"

#include <cstring>

namespace qor { namespace components { namespace protocols { namespace http { namespace responsegenerator {

    class qor_pp_module_interface(QOR_HTTP) Context
    {
    public:

        inline Context()
        {}

        inline Context(byte* data, size_t itemCount) : m_space(data), m_position(0), m_size(itemCount)
        {}

        inline bool PutOctet(byte data)
        {
            if(m_position < m_size)
            {
                m_space[m_position++] = data;
                return true;
            }
            return false;
        }

        inline size_t GetPosition()
        {
            return m_position;
        }

        inline void SetSpace(byte* data, size_t itemCount)
        {
            m_space = data;
            m_position = 0;
            m_size = itemCount;
        }

        inline bool HasSpace()
        {
            return m_size - m_position > 0;
        }

        inline size_t GetFreeSpace() const
        {
            return m_size - m_position;
        }

        //Copies up to GetFreeSpace() bytes into the window and advances the
        //write position. Returns the number of bytes copied. Used by the
        //body-source state to stream a file through the window (D76).
        inline size_t WriteSpace(const byte* data, size_t count)
        {
            size_t free = m_size - m_position;
            size_t written = count < free ? count : free;
            if(written > 0)
            {
                std::memcpy(m_space + m_position, data, written);
                m_position += written;
            }
            return written;
        }

    private:

        byte* m_space{nullptr};
        size_t m_position{0};
        size_t m_size{0};

    };

}}}}}//qor::components::protocols::http::responsegenerator

#endif //QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATORCONTEXT
