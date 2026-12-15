// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/abstractstring.md

#ifndef QOR_PP_H_TEXT_ABSTRACTSTRING
#define QOR_PP_H_TEXT_ABSTRACTSTRING

#include <stdexcept>
#include <string>
#include "src/qor/essentials/text/codepage/codepages.h"
#include "src/qor/essentials/iterators/iterators.h"
#include "src/qor/essentials/text/codepage/codepageregistry.h"

namespace qor{

    template< typename C >
    struct std_string_char_for
    {
        typedef C type;
    };

    template<>
    struct std_string_char_for< char8_t >
    {
        typedef char type;
    };

    template<>
    struct std_string_char_for< std::enable_if<sizeof(wchar_t)==2, char16_t > >
    {
        typedef wchar_t type;
    };

    template<>
    struct std_string_char_for< std::enable_if<sizeof(wchar_t)==4, char32_t > >
    {
        typedef wchar_t type;
    };


    template< typename C >
    struct encoding_of
    {
        typedef ASCIICodePage CodePageT;
    };

    template<>
    struct encoding_of< char8_t >
    {
        typedef UTF8CodePage CodePageT;
    };

    template<>
    struct encoding_of< char16_t >
    {
        typedef UTF16CodePage CodePageT;
    };

    template<>
    struct encoding_of< char32_t >
    {
        typedef UTF32CodePage CodePageT;
    };    

    template<typename IteratorT, typename CharT>
    bool WhileBlank(IteratorT& it, const std::locale& locale)
    {
        CharT c = *it;        
        if(std::isblank<CharT>(c, locale))
        {
            return true;
        }
        return false;
    }

    template<typename ImplT, typename BufferT, 
    typename iterator = ImplT::iterator, 
    typename const_iterator = ImplT::const_iterator,
    typename reverse_iterator = ImplT::reverse_iterator,
    typename const_reverse_iterator = ImplT::const_reverse_iterator>
    class AbstractString
    {
    public:
        
        typedef typename BufferT::iterator::value_type CharT;

        //All string classes must implement and expose

        virtual size_t Length() const = 0;
        virtual bool IsEmpty() const = 0;
        virtual void Reset() = 0;
        virtual typename BufferT::View view() const = 0;
        virtual CharT At(size_t index) const = 0;
        virtual ImplT Clone() const = 0;
        virtual BufferT CloneBuffer() const = 0;        
        virtual const std::basic_string< typename std_string_char_for< std::remove_cv_t<CharT> >::type > ToStdString() const = 0;
        virtual Mib GetEncoding() const = 0;
        virtual size_t size() const = 0;
        virtual iterator begin() const = 0;
        virtual const_iterator cbegin() const = 0;
        virtual iterator end() const = 0;
        virtual const_iterator cend() const = 0;
        virtual reverse_iterator rbegin() const = 0;
        virtual const_reverse_iterator crbegin() const = 0;
        virtual reverse_iterator rend() const = 0;
        virtual const_reverse_iterator crend() const = 0;

        operator std::basic_string<typename std::remove_cv<CharT>::type>() const
        {
            return ToStdString();
        }

        bool operator == (const AbstractString& cmp) const
        {
            return this->view() == cmp.view();
        }

        ImplT operator + (const AbstractString& appended) const
        {
            BufferT output;            
            const_iterator it = cbegin();
            WriteRemaining(it, output);
            if(appended.size() > 0)
            {
                const_iterator append_it = appended.cbegin();            
                appended.WriteRemaining(append_it, output);
            }
            return ImplT(output);
        }

        //All string classes inherit and expose
        template<class Target>
        Target Transcode()
        {
            if(IsEmpty())
            {
                return Target();
            }

            typename Target::BufferT output{};
            Target temp;
            AbstractCharacterCodec< typename Target::BufferT::iterator::value_type >* targetCodec = temp.GetCodec();
            const_iterator it = cbegin();
            TranscodeCount(it, Length(), output, targetCodec);
            return Target(output);
        }

        ImplT Left(size_t charCount) const
        {
            if(charCount == 0)
            {
                return ImplT();
            }
            if(charCount >= Length())
            {
                return ImplT(CloneBuffer());
            }
            BufferT output;            
            const_iterator it = cbegin();
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT Right(size_t charCount) const
        {
            if( charCount == 0)
            {
                return BufferT();
            }
            if (charCount >= Length())
            {
                return CloneBuffer();
            }
            BufferT output;            
            const_iterator it = cbegin();            
            size_t offsetCount = Length() - charCount;
            OffsetIterator(it, offsetCount);
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT Mid(size_t from, size_t charCount) const
        {
            if(from >= Length() || charCount == 0)
            { 
                return BufferT();
            }
            if(from + charCount > Length())
            {
                charCount = Length() - from;
            }
            BufferT output;            
            const_iterator it = cbegin();     
            OffsetIterator(it, from);
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT Erase(size_t from, size_t charCount) const
        {
            if(from >= Length() || charCount == 0)
            {
                return CloneBuffer();
            }
            if(from + charCount > Length())
            {
                charCount = Length() - from;
            }
            BufferT output;
            const_iterator in = cbegin();                        
            WriteUpToCount(in, from, output);
            OffsetIterator(in, charCount);
            WriteRemaining(in, output);
            return ImplT(output);
        }

        ImplT Trim() const
        {
            BufferT output;
            const_iterator start = cbegin();
            OffsetIterator<const_iterator>(start, &WhileBlank<const_iterator, CharT>);
            const_reverse_iterator end = crbegin();
            OffsetIterator<const_reverse_iterator>(end, &WhileBlank<const_reverse_iterator, CharT>);
            if( end.getPtr() - start.getPtr() <= 0 )
            {
                return ImplT();
            }
            WriteUpTo(start, output, end);
            return ImplT(output);
        }

        ImplT TrimLeft() const
        {
            BufferT output;
            const_iterator start = cbegin();
            OffsetIterator<const_iterator>(start, &WhileBlank<const_iterator, CharT>);
            if(start == cend())
            {
                return ImplT();
            }
            WriteRemaining(start, output);
            return ImplT(output);
        }

        ImplT TrimRight() const
        {
            BufferT output;
            const_iterator start = cbegin();
            const_reverse_iterator end = crbegin();
            OffsetIterator<const_reverse_iterator>(end, &WhileBlank<const_reverse_iterator, CharT>);
            if( end.getPtr() - start.getPtr() <= 0 )
            {
                return ImplT();
            }
            WriteUpTo(start, output, end);
            return ImplT(output);
        }

        void Fill(CharT c)
        {            
            FillUpToCount(c, Length());
        }

        void Fill(CharT c, size_t count)
        {
            FillUpToCount(c, count);
        }

        void Fill(const CodePoint& cp)
        {
            FillUpToCount(cp, Length());
        }

        void Fill(const CodePoint& cp, size_t count)
        {
            FillUpToCount(cp, count);
        }

        //Implementation detail used by AbstractString and derived classes
        //has to be public due to use by template members e.g. Transcode.
        AbstractCharacterCodec< CharT >* GetCodec() const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodecCache();
            if(Codec)
            {
                return Codec;
            }
            AnyObject Registration = TheCodePageRegistry()->GetCodePage(GetEncoding());
            Codec = Registration;
            if(Codec == nullptr)
            {
                throw std::logic_error("No CodePage registered for encoding");
            }
            SetCodecCache(Codec);
            return Codec;
        }

    protected:

        //derived classes must override this if they have a modifiable buffer but shouldn't expose it
        virtual BufferT* GetModifiableBufferObject()
        {
            return nullptr;
        }

        //Optionally string classes may override

        virtual void UpdateLength() const{}
        virtual AbstractCharacterCodec< CharT >* GetCodecCache() const{ return nullptr; }
        virtual void SetCodecCache(AbstractCharacterCodec< CharT >* /*codec*/) const{}
        
    private:

        //Implementation details used only by AbstractString

        static constexpr size_t kMaxCodeUnitsPerCodePoint{6};

        inline void OffsetIterator(const_iterator& it, size_t offsetCount) const
        {
            it += offsetCount;
        }

        template<typename iterator_type>
        inline void OffsetIterator(iterator_type& it, bool(*pred)(iterator_type&, const std::locale&)) const
        {
            auto locale = std::locale("");
            while(pred(it, locale))
            {
                ++it;
            }
        }

        inline void ReverseOffsetIterator(const_iterator& it, size_t offsetCount) const
        {
            while(offsetCount > 0)
            {
                --offsetCount;
                --it;
            }
        }

        inline void WriteUpTo(const_iterator& in, BufferT& output, const_reverse_iterator end) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();            
            while(in.getPtr() <= end.getPtr())
            {
                size_t charCount = cend() - in;
                const CharT* input = in++;                
                CodePoint cp = Codec->Decode(input, charCount);
                EncodeIntoOutput(output, Codec, cp);
            }
        }

        inline void WriteRemaining(const_iterator& in, BufferT& output) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            while(in != cend())
            {
                size_t charCount = cend() - in;
                const CharT* input = in++;                
                CodePoint cp = Codec->Decode(input, charCount);
                EncodeIntoOutput(output, Codec, cp);
            }
        }

        inline void FillUpToCount(CharT c, size_t count)
        {   
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                buffer->Reset();
                while(count-- > 0)
                {                
                    buffer->Write(&c, 1);        
                }
            }
        }

        inline void FillUpToCount(CodePoint cp, size_t count)
        {   
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                AbstractCharacterCodec< CharT >* Codec = GetCodec();
                buffer->Reset();
                CharT interBuffer[kMaxCodeUnitsPerCodePoint]{0};
                while(count-- > 0)
                {                          
                    size_t capacity = kMaxCodeUnitsPerCodePoint;
                    CharT* space = interBuffer;
                    Codec->Encode(cp, space, capacity);
                    buffer->Write(interBuffer, space - &interBuffer[0]);
                }
            }
        }

        inline void WriteUpToCount(const_iterator& it, size_t& charCount, BufferT& output) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            while(it != cend() && charCount > 0)
            {
                const CharT* input = it++;
                CodePoint cp = Codec->Decode(input, charCount);                
                EncodeIntoOutput(output, Codec, cp);
            }
        }

        template<typename TargetBufferT = BufferT, typename TargetCodecT = AbstractCharacterCodec< CharT > >
        inline void EncodeIntoOutput(TargetBufferT& output, TargetCodecT* Codec, const CodePoint& cp) const
        {
            typename TargetBufferT::iterator::value_type interBuffer[kMaxCodeUnitsPerCodePoint]{0};
            size_t capacity = kMaxCodeUnitsPerCodePoint;
            typename TargetBufferT::iterator::value_type* space = interBuffer;
            Codec->Encode(cp, space, capacity);
            output.Write(interBuffer, space - &interBuffer[0]);
        }

        template<typename TargetBufferT, typename TargetCodec>
        inline void TranscodeCount(const_iterator& it, size_t charCount, TargetBufferT& output, TargetCodec* targetCodec) const
        {
            AbstractCharacterCodec< CharT >* sourceCodec = GetCodec();
            while(it != cend() && charCount > 0)
            {
                const CharT* input = it++;
                CodePoint cp = sourceCodec->Decode(input, charCount);                
                EncodeIntoOutput<TargetBufferT>(output, targetCodec, cp);
            }
        }
    };
}//qor

#endif//QOR_PP_H_TEXT_ABSTRACTSTRING
