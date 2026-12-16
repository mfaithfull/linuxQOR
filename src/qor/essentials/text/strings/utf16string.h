// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/strings/utf16string.md

#ifndef QOR_PP_H_TEXT_UTF16STRING
#define QOR_PP_H_TEXT_UTF16STRING

#include <stdexcept>
#include <string>
#include "src/qor/essentials/text/abstractstring.h"
#include "src/qor/essentials/text/buffers/mutablebuffer.h"
#include "src/qor/essentials/text/iterators/utf16iterator.h"
#include "src/qor/essentials/text/codepage/codepages/utf16.h"

namespace qor{

    //UTF-16 Strings have UTF-16 encoding and variable width (2 or 4 bytes per character)
    //You Shouldn't use these directly with std ranges and algorithms as the 
    //custom iterator for UTF16String is incompatible with their assumption of
    //fixed width encoding.
    class UTF16String : public AbstractString< 
        UTF16String, 
        MutableBuffer16,
        UTF16Iterator< MutableBuffer16 >::Iterator,
        UTF16ConstIterator< MutableBuffer16 >::Iterator,
        UTF16ReverseIterator< MutableBuffer16 >::Iterator,
        UTF16ConstReverseIterator< MutableBuffer16 >::Iterator >
    {
    public:

        typedef AbstractString< 
        UTF16String, 
        MutableBuffer16,
        UTF16Iterator< MutableBuffer16 >::Iterator,
        UTF16ConstIterator< MutableBuffer16 >::Iterator,
        UTF16ReverseIterator< MutableBuffer16 >::Iterator,
        UTF16ConstReverseIterator< MutableBuffer16 >::Iterator > base;

        typedef MutableBuffer16 BufferT;
        typedef UTF16CodePage defaultEncodingT;
        typedef typename BufferT::View viewT;
        typedef typename UTF16Iterator<BufferT>::Iterator iterator;
        typedef typename UTF16ConstIterator<BufferT>::Iterator const_iterator;
        typedef typename UTF16ReverseIterator<BufferT>::Iterator reverse_iterator;
        typedef typename UTF16ConstReverseIterator<BufferT>::Iterator const_reverse_iterator;

        UTF16String() noexcept : m_buffer(), m_cachedLength(0) { }

        template<size_t N>
        UTF16String(const char16_t(&str)[N]) noexcept : m_buffer(str)        
        {
            UpdateLength();
        }

        UTF16String(const BufferT& buffer) : m_buffer(buffer)
        {
            UpdateLength();
        }

        UTF16String(const std::u16string& src) : m_buffer()
        {
            m_buffer.Write(src.data(), src.size());
            UpdateLength();
        }

        UTF16String(const std::wstring& src, std::enable_if_t<sizeof(wchar_t)==2>* = nullptr) : m_buffer()
        {
            m_buffer.Write(reinterpret_cast<const char16_t*>(src.data()), src.size());
            UpdateLength();
        }

        UTF16String(const UTF16String& src) : m_buffer(src.m_buffer)
        {
            m_cachedLength = src.Length();
        }

        UTF16String(UTF16String&& src) noexcept : m_buffer(std::move(src.m_buffer))
        {
            m_cachedLength = src.Length();
        }

        //NOTE: These assume the sources are valid pointers into valid UTF-16 encoded text
        //If not you will get junk and may trigger a buffer overrun error or snakes or
        //zombies or worse.

        UTF16String(const char16_t* pBuffer, size_t stCount ) : m_buffer( pBuffer, stCount )
        {
            UpdateLength();            
        }

        UTF16String(const wchar_t* pBuffer, size_t stCount, std::enable_if_t<sizeof(wchar_t)==2>* = nullptr) : m_buffer( reinterpret_cast<const char16_t*>(pBuffer), stCount )
        {
            UpdateLength();
        }

        template<size_t N>
        UTF16String(const wchar_t(&str)[N], std::enable_if_t<sizeof(wchar_t)==2>* = nullptr) noexcept : m_buffer( reinterpret_cast<const char16_t*>(&str[0]), N - 1 )
        {
            UpdateLength();
        }

        UTF16String(iterator from, iterator to) : m_buffer(from, to - from)
        {
            UpdateLength();
        }

        virtual ~UTF16String() = default;

        UTF16String& operator = (const UTF16String& src)
        {
            if (this != &src)
            {
                m_buffer = src.m_buffer;
                m_cachedLength = src.Length();
            }
            return *this;
        }

        inline size_t Length() const override
        {
            return m_cachedLength;
        }

        inline bool IsEmpty() const override
        {
            return m_buffer.IsEmpty();
        }

        void Reset(void) override
        {
            m_buffer.Reset();
            m_cachedLength = 0;
        }

        virtual inline viewT view() const override
        {
            return m_buffer.view();
        }

        char32_t operator[](size_t index) const
        {
            iterator it = begin();
            while(it != end() && index-- > 0)
            {
                it++;
            }
            if(it != end())
            {
                AbstractCharacterCodec< char16_t >* Codec = GetCodec();
                const char16_t* input = it;
                size_t available = end() - it;
                CodePoint cp = Codec->Decode(input, available);
                return cp.UChar();
            }
            else
            {
                throw std::out_of_range("Index out of range accessing UTF16String At {index}");
            }
        }

        inline char16_t At(size_t index) const override
        {
            return m_buffer.At(index);
        }

        inline UTF16String Clone() const override
        {
            return UTF16String(*this);
        }

        inline static UTF16String EmptyString()
        {
            return UTF16String();
        }

        inline const std::basic_string< typename std_string_char_for< char16_t >::type > ToStdString() const override
        {
            return m_buffer.template ToStdString< typename std_string_char_for< char16_t >::type >();
        }

        inline size_t size() const override
        {
            return Length();
        }

        inline iterator begin() const override
        {
            iterator it(m_buffer);
            return it.begin();
        }

        inline const_iterator cbegin() const override
        {
            const_iterator it(m_buffer);
            return it.begin();
        }

        inline iterator end() const override
        {
            iterator it(m_buffer);
            return it.end();
        }

        inline const_iterator cend() const override
        {
            const_iterator it(m_buffer);
            return it.end();
        }

        inline reverse_iterator rbegin() const override
        {
            reverse_iterator it(m_buffer);
            return it.begin();
        }

        inline const_reverse_iterator crbegin() const override
        {
            const_reverse_iterator it(m_buffer);
            return it.begin();
        }

        inline reverse_iterator rend() const override
        {
            reverse_iterator it(m_buffer);
            return it.end();
        }

        inline const_reverse_iterator crend() const override
        {
            const_reverse_iterator it(m_buffer);
            return it.end();
        }

        virtual inline Mib GetEncoding() const override
        {
            return defaultEncodingT::GetMib();
        }

    protected:
        
        virtual void UpdateLength() const override
        {            
            //Recalculate character count after buffer change
            m_cachedLength = 0;
            auto it = cbegin();
            while(it++ != cend())
            {
                m_cachedLength++;
            }
        }

        virtual inline AbstractCharacterCodec< char16_t >* GetCodecCache() const override
        { 
            return m_cachedCodec; 
        }

        virtual inline void SetCodecCache(AbstractCharacterCodec< char16_t >* codec) const override
        {
            m_cachedCodec = codec;
        }

        virtual BufferT CloneBuffer() const override
        {
            return BufferT(m_buffer);
        }

        virtual BufferT* GetModifiableBufferObject() override
        {
            return &m_buffer;
        }

        BufferT m_buffer;
        mutable size_t m_cachedLength{0};
        mutable AbstractCharacterCodec< char16_t >* m_cachedCodec{nullptr};
    };

}//qor

#endif//QOR_PP_H_TEXT_UTF16STRING
