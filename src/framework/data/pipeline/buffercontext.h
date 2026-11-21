// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PIPELINE_BUFFER_CONTEXT
#define QOR_PP_H_PIPELINE_BUFFER_CONTEXT

#include "buffer.h"
#include "../detail/abstractdatacontext.h"

namespace qor{ namespace pipeline{

    //Adapts a pipeline buffer
    template< typename pod_t >
    class BufferContext : public data::AbstractDataContext
    {
    public:

        BufferContext(const Buffer* buffer) : m_buffer(const_cast<Buffer*>(buffer)){ }

        bool GetItem(pod_t*& data)
        {
            if(HasData())
            {
                size_t itemCount = 1;
                data = reinterpret_cast<pod_t*>(m_buffer->ReadRequest(itemCount));
                return itemCount == 1;
            }
            else
            {
                data = nullptr;
                return false;
            }
        }

        //Peek up to count unread items and hand back a contiguous pointer to them.
        //The contiguous run is cut short at the ring wrap, so count may be less than
        //the requested count even when UnreadCount() is larger. The reservation is
        //released to ConsumeItems() (or to the next GetItem()/GetItems()).
        bool GetItems(pod_t*& data, size_t& count)
        {
            if(count == 0 || !HasData())
            {
                data = nullptr;
                count = 0;
                return false;
            }
            data = reinterpret_cast<pod_t*>(m_buffer->GetItems(count));
            return data != nullptr && count > 0;
        }

        inline size_t UnreadCount() const
        {
            return m_buffer->UnreadCount();
        }

        //Take ownership of count of the most recently GetItems() reserved items
        //(clamped to the reservation); anything reserved but not consumed is
        //released back so the next GetItem()/GetItems() sees it again.
        size_t ConsumeItems(size_t count)
        {
            size_t itemCount = count;
            m_buffer->ReadAcknowledge(itemCount);
            m_position += itemCount;
            return itemCount;
        }

        inline bool RejectItem()
        {
            size_t itemCount = 1;
            m_buffer->ReadReject(itemCount);
            return itemCount == 1;
        }

        inline bool ConsumeItem()
        {
            size_t itemCount = 1;
            m_buffer->ReadAcknowledge(itemCount);
            m_position += 1;
            return itemCount == 1;
        }

        inline size_t GetPosition()
        {
            return m_position;
        }

        inline bool HasData()
        {
            return m_buffer->HasData();
        }

        inline bool HasSpace()
        {
            return m_buffer->WriteCapacity() > 0;
        }

        inline void Reset()
        {
            m_buffer->Reset();
            m_position = 0;
        }

        inline bool GetEOS()
        {
            return m_buffer->GetEOS();
        }

    private:

        Buffer* m_buffer;
        size_t m_position{0};

    };

}}//qor::pipeline

#endif//QOR_PP_H_PIPELINE_BUFFER_CONTEXT
