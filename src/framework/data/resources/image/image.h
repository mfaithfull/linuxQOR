// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/resources/image/image.md

#ifndef QOR_PP_H_FRAMEWORK_RESOURCES_IMAGE
#define QOR_PP_H_FRAMEWORK_RESOURCES_IMAGE

#include "src/platform/compiler/compiler.h"

#include <cmath>
#include <cstring>

namespace qor{ namespace framework{

    enum class ChannelOrder
    {
        RGB,    //channels sit in memory, low byte first, as R, G, B
        BGR     //channels sit in memory, low byte first, as B, G, R
    };

    enum class RowOrder
    {
        TopDown,    //rows sit in memory, low byte first, as top row first
        BottomUp    //rows sit in memory, low byte first, as bottom row first
    };

    template< unsigned int BitsR, unsigned int BitsG, unsigned int BitsB, unsigned int BitsA = 0, ChannelOrder Order = ChannelOrder::RGB >
    struct PackedPixel
    {
        static constexpr unsigned int BitsRed = BitsR;
        static constexpr unsigned int BitsGreen = BitsG;
        static constexpr unsigned int BitsBlue = BitsB;
        static constexpr unsigned int BitsAlpha = BitsA;
        static constexpr bool HasAlpha = BitsA > 0;

        static constexpr unsigned int BitsTotal()
        {
            return BitsR + BitsG + BitsB + BitsA;
        }

        static constexpr unsigned int Bytes()
        {
            return (BitsTotal() + 7) / 8;
        }

        static_assert(BitsTotal() <= 32, "PackedPixel storage is limited to 32 bits");

        unsigned char m_bytes[Bytes()];

        PackedPixel() : m_bytes{}
        {
        }

        PackedPixel(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha = 0) : m_bytes{}
        {
            SetRed(red);
            SetGreen(green);
            SetBlue(blue);
            if constexpr (HasAlpha)
            {
                SetAlpha(alpha);
            }
        }

        unsigned int Value() const
        {
            unsigned int value = 0;
            for(unsigned int index = 0; index < Bytes(); ++index)
            {
                value |= static_cast<unsigned int>(m_bytes[index]) << (index * 8);
            }
            return value;
        }

        void SetValue(unsigned int value)
        {
            for(unsigned int index = 0; index < Bytes(); ++index)
            {
                m_bytes[index] = static_cast<unsigned char>((value >> (index * 8)) & 0xFFu);
            }
        }

        static constexpr unsigned int ShiftRed()
        {
            return Order == ChannelOrder::RGB ? 0 : BitsB + BitsG;
        }

        static constexpr unsigned int ShiftGreen()
        {
            return Order == ChannelOrder::RGB ? BitsR : BitsB;
        }

        static constexpr unsigned int ShiftBlue()
        {
            return Order == ChannelOrder::RGB ? BitsR + BitsG : 0;
        }

        static constexpr unsigned int ShiftAlpha()
        {
            return BitsR + BitsG + BitsB;
        }

        static constexpr unsigned int ChannelMask(unsigned int bits)
        {
            return bits >= 32 ? 0xFFFFFFFFu : ((1u << bits) - 1u);
        }

        unsigned int Red() const
        {
            return (Value() >> ShiftRed()) & ChannelMask(BitsR);
        }

        unsigned int Green() const
        {
            return (Value() >> ShiftGreen()) & ChannelMask(BitsG);
        }

        unsigned int Blue() const
        {
            return (Value() >> ShiftBlue()) & ChannelMask(BitsB);
        }

        unsigned int Alpha() const
        {
            if constexpr (HasAlpha)
            {
                return (Value() >> ShiftAlpha()) & ChannelMask(BitsA);
            }
            else
            {   //no alpha channel means opaque
                return 0xFFu;
            }
        }

        void SetRed(unsigned int red)
        {
            SetChannel(ShiftRed(), BitsR, red);
        }

        void SetGreen(unsigned int green)
        {
            SetChannel(ShiftGreen(), BitsG, green);
        }

        void SetBlue(unsigned int blue)
        {
            SetChannel(ShiftBlue(), BitsB, blue);
        }

        void SetAlpha(unsigned int alpha)
        {
            if constexpr (HasAlpha)
            {
                SetChannel(ShiftAlpha(), BitsA, alpha);
            }
        }

        void SetChannel(unsigned int shift, unsigned int bits, unsigned int channel)
        {
            const unsigned int mask = ChannelMask(bits) << shift;
            SetValue((Value() & ~mask) | ((channel & ChannelMask(bits)) << shift));
        }

        void ClearToBlack()
        {
            SetValue(0);
            if constexpr (HasAlpha)
            {
                SetAlpha(ChannelMask(BitsA));
            }
        }
    };

    using RGB888 = PackedPixel<8, 8, 8>;
    using RGBA8888 = PackedPixel<8, 8, 8, 8>;
    using BGR888 = PackedPixel<8, 8, 8, 0, ChannelOrder::BGR>;
    using BGRA8888 = PackedPixel<8, 8, 8, 8, ChannelOrder::BGR>;
    using XRGB8888 = BGRA8888;
    using ARGB8888 = BGRA8888;
    using RGB565 = PackedPixel<5, 6, 5, 0, ChannelOrder::BGR>;
    using BGR565 = PackedPixel<5, 6, 5, 0, ChannelOrder::RGB>;
    using ARGB4444 = PackedPixel<4, 4, 4, 4, ChannelOrder::BGR>;
    using XRGB4444 = ARGB4444;
    using ARGB1555 = PackedPixel<5, 5, 5, 1, ChannelOrder::BGR>;
    using XRGB1555 = ARGB1555;
    using ARGB2101010 = PackedPixel<10, 10, 10, 2, ChannelOrder::BGR>;
    using XRGB2101010 = ARGB2101010;
    using RGB332 = PackedPixel<3, 3, 2, 0, ChannelOrder::BGR>;

    struct Half
    {
        unsigned short m_bits{ 0 };

        float ToFloat() const
        {
            const unsigned int sign = (m_bits >> 15) & 0x1u;
            const unsigned int exponent = (m_bits >> 10) & 0x1Fu;
            const unsigned int mantissa = m_bits & 0x3FFu;
            if(exponent == 0)
            {
                const float value = std::ldexpf(static_cast<float>(mantissa), -24);
                return sign ? -value : value;
            }
            unsigned int bits = sign << 31;
            if(exponent == 31)
            {
                bits |= (0xFFu << 23) | (mantissa << 13);
            }
            else
            {
                bits |= ((exponent + 112u) << 23) | (mantissa << 13);
            }
            float value;
            std::memcpy(&value, &bits, sizeof(value));
            return value;
        }

        void FromFloat(float value)
        {
            unsigned int bits = 0;
            std::memcpy(&bits, &value, sizeof(bits));
            const unsigned int sign = ((bits >> 31) & 0x1u) << 15;
            const int exponent = static_cast<int>((bits >> 23) & 0xFFu) - 127;
            const unsigned int mantissa = bits & 0x7FFFFFu;
            if(exponent > 15)
            {
                m_bits = static_cast<unsigned short>(sign | (0x1Fu << 10) | (mantissa ? 0x3FFu : 0u));
            }
            else if(exponent >= -14)
            {
                m_bits = static_cast<unsigned short>(sign | (static_cast<unsigned int>(exponent + 15) << 10) | (mantissa >> 13));
            }
            else if(exponent >= -24)
            {
                m_bits = static_cast<unsigned short>(sign | ((mantissa | 0x800000u) >> (-exponent - 1)));
            }
            else
            {
                m_bits = static_cast<unsigned short>(sign);
            }
        }
    };

    struct Float32
    {
        float m_value{ 0.0f };

        float ToFloat() const
        {
            return m_value;
        }

        void FromFloat(float value)
        {
            m_value = value;
        }
    };

    template< typename TStorage >
    struct LuminancePixel
    {
        TStorage m_luminance{ 0 };

        unsigned int Luminance() const
        {
            return static_cast<unsigned int>(m_luminance);
        }

        void SetLuminance(unsigned int luminance)
        {
            m_luminance = static_cast<TStorage>(luminance);
        }

        void ClearToBlack()
        {
            m_luminance = 0;
        }
    };

    template< typename TStorage >
    struct AlphaPixel
    {
        TStorage m_alpha{ 0 };

        unsigned int Alpha() const
        {
            return static_cast<unsigned int>(m_alpha);
        }

        void SetAlpha(unsigned int alpha)
        {
            m_alpha = static_cast<TStorage>(alpha);
        }

        void ClearToBlack()
        {
            m_alpha = static_cast<TStorage>(-1); //opaque
        }
    };

    template< typename TStorage >
    struct LuminanceAlphaPixel
    {
        TStorage m_luminance{ 0 };
        TStorage m_alpha{ 0 };

        unsigned int Luminance() const
        {
            return static_cast<unsigned int>(m_luminance);
        }

        void SetLuminance(unsigned int luminance)
        {
            m_luminance = static_cast<TStorage>(luminance);
        }

        unsigned int Alpha() const
        {
            return static_cast<unsigned int>(m_alpha);
        }

        void SetAlpha(unsigned int alpha)
        {
            m_alpha = static_cast<TStorage>(alpha);
        }

        void ClearToBlack()
        {
            m_luminance = 0;
            m_alpha = static_cast<TStorage>(-1); //opaque
        }
    };

    template< typename TStorage >
    struct RedPixel
    {
        TStorage m_red{ 0 };

        unsigned int Red() const
        {
            return static_cast<unsigned int>(m_red);
        }

        void SetRed(unsigned int red)
        {
            m_red = static_cast<TStorage>(red);
        }

        void ClearToBlack()
        {
            m_red = 0;
        }
    };

    template< typename TStorage >
    struct RedGreenPixel
    {
        TStorage m_red{ 0 };
        TStorage m_green{ 0 };

        unsigned int Red() const
        {
            return static_cast<unsigned int>(m_red);
        }

        void SetRed(unsigned int red)
        {
            m_red = static_cast<TStorage>(red);
        }

        unsigned int Green() const
        {
            return static_cast<unsigned int>(m_green);
        }

        void SetGreen(unsigned int green)
        {
            m_green = static_cast<TStorage>(green);
        }

        void ClearToBlack()
        {
            m_red = 0;
            m_green = 0;
        }
    };

    template< typename TStorage >
    struct IndexPixel
    {
        TStorage m_index{ 0 };

        unsigned int Index() const
        {
            return static_cast<unsigned int>(m_index);
        }

        void SetIndex(unsigned int index)
        {
            m_index = static_cast<TStorage>(index);
        }

        void ClearToBlack()
        {
            m_index = 0;
        }
    };

    template< typename TStorage, unsigned int Channels >
    struct FloatColorPixel
    {
        static_assert((Channels >= 3) && (Channels <= 4), "FloatColorPixel needs three or four channels");

        TStorage m_channels[Channels];

        float Red() const
        {
            return m_channels[0].ToFloat();
        }

        float Green() const
        {
            return m_channels[1].ToFloat();
        }

        float Blue() const
        {
            return m_channels[2].ToFloat();
        }

        float Alpha() const
        {
            if constexpr (Channels > 3)
            {
                return m_channels[3].ToFloat();
            }
            else
            {   //no alpha channel means opaque
                return 1.0f;
            }
        }

        void SetRed(float red)
        {
            m_channels[0].FromFloat(red);
        }

        void SetGreen(float green)
        {
            m_channels[1].FromFloat(green);
        }

        void SetBlue(float blue)
        {
            m_channels[2].FromFloat(blue);
        }

        void SetAlpha(float alpha)
        {
            if constexpr (Channels > 3)
            {
                m_channels[3].FromFloat(alpha);
            }
        }

        void ClearToBlack()
        {
            for(unsigned int channel = 0; channel < Channels; ++channel)
            {
                m_channels[channel].FromFloat(0.0f);
            }
            if constexpr (Channels > 3)
            {
                m_channels[3].FromFloat(1.0f); //opaque
            }
        }
    };

    template< typename TStorage >
    struct RedFloatPixel
    {
        TStorage m_red{ 0 };

        float Red() const
        {
            return m_red.ToFloat();
        }

        void SetRed(float red)
        {
            m_red.FromFloat(red);
        }

        void ClearToBlack()
        {
            m_red.FromFloat(0.0f);
        }
    };

    struct R11F_G11F_B10F
    {
        unsigned int m_value{ 0 };

        static float UnpackChannel(unsigned int bits, unsigned int mantissaBits)
        {
            const unsigned int exponent = bits >> mantissaBits;
            const unsigned int mantissa = bits & ((1u << mantissaBits) - 1u);
            if(exponent == 0)
            {
                return std::ldexpf(static_cast<float>(mantissa), -14 - static_cast<int>(mantissaBits));
            }
            return std::ldexpf(1.0f + (static_cast<float>(mantissa) / static_cast<float>(1u << mantissaBits)), static_cast<int>(exponent) - 15);
        }

        static unsigned int PackChannel(float value, unsigned int mantissaBits)
        {
            if(!(value > 0.0f))
            {
                return 0;
            }
            int exponent2 = 0;
            const float fraction = std::frexpf(value, &exponent2);
            const int exponent = exponent2 + 14;
            if(exponent >= 31)
            {
                return (30u << mantissaBits) | ((1u << mantissaBits) - 1u);
            }
            if(exponent >= 1)
            {
                const unsigned int mantissa = static_cast<unsigned int>((2.0f * fraction - 1.0f) * static_cast<float>(1u << mantissaBits) + 0.5f);
                if(mantissa == (1u << mantissaBits))
                {
                    return static_cast<unsigned int>(exponent + 1) << mantissaBits;
                }
                return (static_cast<unsigned int>(exponent) << mantissaBits) | mantissa;
            }
            const unsigned int denormal = static_cast<unsigned int>(value * std::ldexpf(1.0f, 14 + static_cast<int>(mantissaBits)) + 0.5f);
            if(denormal >= (1u << mantissaBits))
            {
                return 1u << mantissaBits;
            }
            return denormal;
        }

        float Red() const
        {
            return UnpackChannel(m_value >> 21, 6);
        }

        float Green() const
        {
            return UnpackChannel((m_value >> 10) & 0x7FFu, 6);
        }

        float Blue() const
        {
            return UnpackChannel(m_value & 0x3FFu, 5);
        }

        void SetRed(float red)
        {
            m_value = (m_value & ~(0x7FFu << 21)) | (PackChannel(red, 6) << 21);
        }

        void SetGreen(float green)
        {
            m_value = (m_value & ~(0x7FFu << 10)) | (PackChannel(green, 6) << 10);
        }

        void SetBlue(float blue)
        {
            m_value = (m_value & ~0x3FFu) | PackChannel(blue, 5);
        }

        void ClearToBlack()
        {
            m_value = 0;
        }
    };

    struct D16
    {
        unsigned short m_depth{ 0 };

        unsigned int Depth() const
        {
            return m_depth;
        }

        void SetDepth(unsigned int depth)
        {
            m_depth = static_cast<unsigned short>(depth);
        }

        void ClearToBlack()
        {
            m_depth = 0xFFFF; //far plane
        }
    };

    struct D24
    {
        unsigned int m_depth{ 0 };

        unsigned int Depth() const
        {
            return m_depth & 0x00FFFFFFu;
        }

        void SetDepth(unsigned int depth)
        {
            m_depth = depth & 0x00FFFFFFu;
        }

        void ClearToBlack()
        {
            m_depth = 0x00FFFFFFu; //far plane
        }
    };

    struct D32F
    {
        float m_depth{ 0.0f };

        float Depth() const
        {
            return m_depth;
        }

        void SetDepth(float depth)
        {
            m_depth = depth;
        }

        void ClearToBlack()
        {
            m_depth = 1.0f; //far plane
        }
    };

    struct S8
    {
        unsigned char m_stencil{ 0 };

        unsigned int Stencil() const
        {
            return m_stencil;
        }

        void SetStencil(unsigned int stencil)
        {
            m_stencil = static_cast<unsigned char>(stencil);
        }

        void ClearToBlack()
        {
            m_stencil = 0;
        }
    };

    struct D24S8
    {
        unsigned int m_value{ 0 };

        unsigned int Depth() const
        {
            return m_value >> 8;
        }

        void SetDepth(unsigned int depth)
        {
            m_value = (m_value & 0xFFu) | ((depth & 0x00FFFFFFu) << 8);
        }

        unsigned int Stencil() const
        {
            return m_value & 0xFFu;
        }

        void SetStencil(unsigned int stencil)
        {
            m_value = (m_value & 0xFFFFFF00u) | (stencil & 0xFFu);
        }

        void ClearToBlack()
        {
            m_value = 0xFFFFFF00u; //far plane, zero stencil
        }
    };

    struct D32F_S8
    {
        float m_depth{ 0.0f };
        unsigned int m_stencil{ 0 };

        float Depth() const
        {
            return m_depth;
        }

        void SetDepth(float depth)
        {
            m_depth = depth;
        }

        unsigned int Stencil() const
        {
            return m_stencil;
        }

        void SetStencil(unsigned int stencil)
        {
            m_stencil = stencil;
        }

        void ClearToBlack()
        {
            m_depth = 1.0f; //far plane
            m_stencil = 0;
        }
    };

    using L8 = LuminancePixel<unsigned char>;
    using A8 = AlphaPixel<unsigned char>;
    using LA8 = LuminanceAlphaPixel<unsigned char>;
    using R8 = RedPixel<unsigned char>;
    using RG8 = RedGreenPixel<unsigned char>;
    using R16 = RedPixel<unsigned short>;
    using R16F = RedFloatPixel<Half>;
    using R32F = RedFloatPixel<Float32>;
    using RGB16F = FloatColorPixel<Half, 3>;
    using RGBA16F = FloatColorPixel<Half, 4>;
    using RGB32F = FloatColorPixel<Float32, 3>;
    using RGBA32F = FloatColorPixel<Float32, 4>;
    using I8 = IndexPixel<unsigned char>;

    template< class TPixel = RGB888 >
    class Image
    {
    public:

		Image()
        {
        }

		Image(size_t width, size_t height)
        {
            m_width = width;
            m_height = height;
            m_bytes = reinterpret_cast<byte*>(new TPixel[width * height]);
        }

		virtual ~Image()
        {
            Free();
        }

        void SetSize(size_t width, size_t height)
        {
            SetSize(width, height, width);
        }

        void SetSize(size_t width, size_t height, size_t stride)
        {
            if((width != m_width) || (height != m_height) || ((stride * m_pixelSize) != m_stride))
            {
                Free();
                m_width = width;
                m_height = height;
                SetStride(stride * m_pixelSize);
                m_bytes = new byte[m_stride * m_height];
            }
        }

        void SetRowOrder(RowOrder rowOrder)
        {
            m_rowOrder = rowOrder;
        }

        void SetFourCC(uint32_t fourcc)
        {
            m_fourcc = fourcc;
        }

        byte* operator[](size_t index)
        {
            return m_bytes ? m_bytes + (index * m_pixelSize) : nullptr;
        }

        byte* At(size_t x, size_t y)
        {
            if(m_bytes)
            {
                const size_t row = (m_rowOrder == RowOrder::TopDown) ? y : (m_height - 1 - y);
                return m_bytes + (row * Stride()) + (x * m_pixelSize);
            }
            return nullptr;
        }

        template< typename TPixelFunction >
        void VisitPixels(TPixelFunction&& pixel_function)
        {
            if(m_bytes)
            {
                const size_t stride = Stride();
                for(size_t y = 0; y < m_height; ++y)
                {
                    byte* line = m_bytes + (y * stride);
                    for(size_t x = 0; x < m_width; ++x)
                    {
                        TPixel* pixel = reinterpret_cast<TPixel*>(line + (x * m_pixelSize));
                        pixel_function(pixel);
                    }
                }
            }
        }

        template< typename TLineFunction >
        void VisitLines(TLineFunction&& line_function)
        {
            if(m_bytes)
            {
                const size_t stride = Stride();
                for(size_t y = 0; y < m_height; ++y)
                {
                    const size_t row = (m_rowOrder == RowOrder::TopDown) ? y : (m_height - 1 - y);
                    TPixel* line = reinterpret_cast<TPixel*>(m_bytes + (row * stride));
                    line_function(line);
                }
            }
        }

        void ClearToBlack()
        {
            VisitPixels([](TPixel* pixel)
            {
                pixel->ClearToBlack();
            });
        }

    protected:

        void SetStride(size_t stride)
        {
            m_stride = stride;
        }

        size_t Stride() const
        {
            return m_stride ? m_stride : (m_width * m_pixelSize);
        }

        void Free()
        {
            if(m_bytes)
            {
                delete [] m_bytes;
                m_bytes = nullptr;
            }
        }

        const size_t m_pixelSize{sizeof(TPixel)};
        size_t m_width{ 0 };
        size_t m_height{ 0 };
        byte* m_bytes{nullptr};
        size_t m_stride{ 0 }; //bytes per line
        uint32_t m_fourcc{ 0 }; //fourcc code or something else
        RowOrder m_rowOrder{ RowOrder::TopDown };
    };

}}//qor::framework

#endif//QOR_PP_H_FRAMEWORK_RESOURCES_IMAGE
