// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/strings/codestring.md

#ifndef QOR_PP_H_TEXT_CODESTRING
#define QOR_PP_H_TEXT_CODESTRING

#include <stdexcept>
#include <string>
#include "src/qor/essentials/text/abstractstring.h"
#include "src/qor/essentials/text/buffers/mutablebuffer.h"
#include "src/qor/essentials/text/strings/localstring.h"

namespace qor{

    //CodeStrings wrap text embedded in the code and therefore have immutable contents and fixed character size and encoding
    template< typename C >
    class CodeString : public AbstractString< 
        CodeString< C >, 
        ConstBuffer< C >,
        rawiterator< const C >,
        rawiterator< const C >,
        rawreverseiterator< const C >,
        rawreverseiterator< const C > >
    {
    public:

        typedef AbstractString< 
            CodeString< C >, 
            ConstBuffer< C >,
            rawiterator< const C >,
            rawiterator< const C >,
            rawreverseiterator< const C >,
            rawreverseiterator< const C > > base;

        typedef ConstBuffer<C> BufferT;
        typedef typename encoding_of<C>::CodePageT defaultEncodingT;
        typedef typename BufferT::View viewT;
        typedef rawiterator<const C> iterator;
        typedef rawiterator<const C> const_iterator;
        typedef rawreverseiterator<const C> reverse_iterator;
        typedef rawreverseiterator<const C> const_reverse_iterator;

        template<size_t N>
        CodeString(const C(&str)[N]) noexcept : m_buffer(str){ }

        CodeString(const BufferT& buffer) : m_buffer(buffer){ }

        CodeString(const CodeString& src) : m_buffer(src.m_buffer){ }

        CodeString(CodeString&& src) noexcept : m_buffer(std::move(src.m_buffer)){ }

        CodeString( const C* pBuffer, size_t stCount ) : m_buffer( pBuffer, stCount ){ }

        virtual ~CodeString() = default;

        CodeString& operator = (const CodeString& src)
        {
            if (this != &src)
            {
                m_buffer = src.m_buffer;
            }
            return *this;
        }

        inline size_t Length() const override
        {
            return m_buffer.Length();
        }

        inline bool IsEmpty() const override
        {
            return m_buffer.IsEmpty();
        }

        inline void Reset(void) override
        {
            //Embedded strings are immutable so Reset does nothing
        }

        virtual inline viewT view() const override
        {
            return m_buffer.view();
        }

        inline C operator[](size_t index) const
        {
            return m_buffer[index];
        }

        inline const C At(size_t index) const override
        {
            return m_buffer.At(index);
        }

        inline CodeString< C > Clone() const override
        {
            return CodeString< C >(m_buffer);
        }

        inline const std::basic_string< typename std_string_char_for< C >::type > ToStdString() const override
        {
            return m_buffer.template ToStdString< typename std_string_char_for< C >::type >();
        }

        inline size_t size() const override
        {
            return m_buffer.size();
        }
        
        inline iterator begin() const override
        {
            return iterator(m_buffer.begin());
        }

        inline const_iterator cbegin() const override
        {
            return const_iterator(m_buffer.cbegin());
        }

        inline iterator end() const override
        {
            return iterator(m_buffer.end());
        }

        inline const_iterator cend() const override
        {
            return const_iterator(m_buffer.cend());
        }

        inline reverse_iterator rbegin() const override
        {
            return reverse_iterator(m_buffer.rbegin());
        }

        inline const_reverse_iterator crbegin() const override
        {
            return const_reverse_iterator(m_buffer.crbegin());
        }

        inline reverse_iterator rend() const override
        {
            return reverse_iterator(m_buffer.rend());
        }

        inline const_reverse_iterator crend() const override
        {
            return const_reverse_iterator(m_buffer.crend());
        }

        virtual inline Mib GetEncoding() const override
        {
            return defaultEncodingT::GetMib();
        }

    protected:

        virtual inline BufferT CloneBuffer() const override
        {
            return BufferT(m_buffer);
        }
        
        BufferT m_buffer;
    };

    typedef CodeString<char> CodeStringA;
    typedef CodeString<wchar_t> CodeStringW;

}//qor

#endif//QOR_PP_H_TEXT_CODESTRING
