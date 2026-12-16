// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/strings/simplestring.md

#ifndef QOR_PP_H_TEXT_SIMPLESTRING
#define QOR_PP_H_TEXT_SIMPLESTRING

#include <stdexcept>
#include <string>
#include "src/qor/essentials/text/abstractstring.h"
#include "src/qor/essentials/text/buffers/mutablebuffer.h"
#include "src/qor/essentials/iterators/iterators.h"

namespace qor{

    //Simple strings have fixed width characters and fixed encoding
    template< typename charT >
    class SimpleString : public AbstractString< 
        SimpleString< charT >, 
        MutableBuffer< charT >,
        rawiterator< charT >,
        rawiterator< const charT >,
        rawreverseiterator< charT >,
        rawreverseiterator< const charT> >
    {
    public:

        typedef AbstractString< 
            SimpleString< charT >, 
            MutableBuffer< charT >,
            rawiterator< charT >,
            rawiterator< const charT >,
            rawreverseiterator< charT >,
            rawreverseiterator< const charT > > base;
            
        typedef MutableBuffer< charT > BufferT;
        typedef typename encoding_of< charT >::CodePageT defaultEncodingT;
        typedef typename BufferT::View viewT;
        typedef rawiterator< charT > iterator;
        typedef rawiterator< const charT > const_iterator;
        typedef rawreverseiterator< charT > reverse_iterator;
        typedef rawreverseiterator< const charT > const_reverse_iterator;

        SimpleString() noexcept : m_buffer(){ }

        template<size_t N>
        SimpleString(const charT(&str)[N]) : m_buffer(str){ }

        SimpleString(const BufferT& buffer) : m_buffer(buffer){ }

        SimpleString(const std::basic_string< charT >& src)
        {
            m_buffer.Write(src.data(), src.size());
        }

        SimpleString(const SimpleString& src) : m_buffer(src.m_buffer){ }

        SimpleString(SimpleString&& src) noexcept : m_buffer(std::move(src.m_buffer)){ }

        //These assume that the source data/iterators are valid
        //Garbage in will beget garbage out at best
        SimpleString( const charT* pBuffer, size_t stCount ) : m_buffer( pBuffer, stCount ){ }

        SimpleString(iterator from, iterator to) : m_buffer(from, to - from){ }

        virtual ~SimpleString() = default;

        SimpleString& operator = (const SimpleString& src)
        {
            if (this != &src)
            {
                m_buffer = src.m_buffer;
            }
            return *this;
        }

        size_t Length() const override
        {
            return m_buffer.Length();
        }

        bool IsEmpty() const override
        {
            return m_buffer.IsEmpty();
        }

        void Reset(void) override
        {
            m_buffer.Reset();
        }

        virtual viewT view() const override
        {
            return m_buffer.view();
        }

        charT operator[](size_t index) const
        {
            return m_buffer[index];
        }

        charT At(size_t index) const override
        {
            return m_buffer.At(index);
        }

        SimpleString< charT > virtual Clone() const override
        {
            return SimpleString< charT >(m_buffer);
        }

        static SimpleString EmptyString()
        {
            return SimpleString< charT >();
        }

        const std::basic_string< typename std_string_char_for< charT >::type > ToStdString() const override
        {
            return m_buffer.template ToStdString< typename std_string_char_for< charT >::type >();
        }

        size_t size() const override
        {
            return Length();
        }

        iterator begin() const override
        {
            return iterator(m_buffer.begin());
        }

        const_iterator cbegin() const override
        {
            return const_iterator(m_buffer.cbegin());
        }

        iterator end() const override
        {
            return iterator(m_buffer.end());
        }

        const_iterator cend() const override
        {
            return const_iterator(m_buffer.cend());
        }

        reverse_iterator rbegin() const override
        {
            return reverse_iterator(m_buffer.rbegin());
        }

        const_reverse_iterator crbegin() const override
        {
            return const_reverse_iterator(m_buffer.crbegin());
        }

        reverse_iterator rend() const override
        {
            return reverse_iterator(m_buffer.rend());
        }

        const_reverse_iterator crend() const override
        {
            return const_reverse_iterator(m_buffer.crend());
        }

        virtual Mib GetEncoding() const override
        {
            return defaultEncodingT::GetMib();
        }

    protected:

        virtual BufferT CloneBuffer() const override
        {
            return BufferT(m_buffer);
        }

        virtual BufferT* GetModifiableBufferObject() override
        {
            return &m_buffer;
        }

        BufferT m_buffer;
    };

}//qor

#endif//QOR_PP_H_TEXT_SIMPLESTRING
