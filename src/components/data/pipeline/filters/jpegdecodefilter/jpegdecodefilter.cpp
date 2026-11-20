// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "jpegdecodefilter.h"

#ifndef STBI_MAX_DIMENSIONS
#   define STBI_MAX_DIMENSIONS (1 << 24)
#endif

#define stbi__f2f(x)  ((int) (((x) * 4096 + 0.5)))
#define stbi__fsh(x)  ((x) * 4096)

#define STBI_NOTUSED(v)  (void)(v)
#define STBI__MARKER_none  0xff

// derived from jidctint -- DCT_ISLOW
#define STBI__IDCT_1D(s0,s1,s2,s3,s4,s5,s6,s7) \
   int t0,t1,t2,t3,p1,p2,p3,p4,p5,x0,x1,x2,x3; \
   p2 = s2;                                    \
   p3 = s6;                                    \
   p1 = (p2+p3) * stbi__f2f(0.5411961f);       \
   t2 = p1 + p3*stbi__f2f(-1.847759065f);      \
   t3 = p1 + p2*stbi__f2f( 0.765366865f);      \
   p2 = s0;                                    \
   p3 = s4;                                    \
   t0 = stbi__fsh(p2+p3);                      \
   t1 = stbi__fsh(p2-p3);                      \
   x0 = t0+t3;                                 \
   x3 = t0-t3;                                 \
   x1 = t1+t2;                                 \
   x2 = t1-t2;                                 \
   t0 = s7;                                    \
   t1 = s5;                                    \
   t2 = s3;                                    \
   t3 = s1;                                    \
   p3 = t0+t2;                                 \
   p4 = t1+t3;                                 \
   p1 = t0+t3;                                 \
   p2 = t1+t2;                                 \
   p5 = (p3+p4)*stbi__f2f( 1.175875602f);      \
   t0 = t0*stbi__f2f( 0.298631336f);           \
   t1 = t1*stbi__f2f( 2.053119869f);           \
   t2 = t2*stbi__f2f( 3.072711026f);           \
   t3 = t3*stbi__f2f( 1.501321110f);           \
   p1 = p5 + p1*stbi__f2f(-0.899976223f);      \
   p2 = p5 + p2*stbi__f2f(-2.562915447f);      \
   p3 = p3*stbi__f2f(-1.961570560f);           \
   p4 = p4*stbi__f2f(-0.390180644f);           \
   t3 += p1+p4;                                \
   t2 += p2+p3;                                \
   t1 += p2+p4;                                \
   t0 += p1+p3;


#define stbi__div4(x) ((stbi_uc) ((x) >> 2))
#define stbi__div16(x) ((stbi_uc) ((x) >> 4))

// use comparisons since in some cases we handle more than one case (e.g. SOF)
#define stbi__DNL(x)         ((x) == 0xdc)
#define stbi__SOI(x)         ((x) == 0xd8)
#define stbi__EOI(x)         ((x) == 0xd9)
#define stbi__SOF(x)         ((x) == 0xc0 || (x) == 0xc1 || (x) == 0xc2)
#define stbi__SOS(x)         ((x) == 0xda)

#define stbi__SOF_progressive(x)   ((x) == 0xc2)

namespace qor{ namespace pipeline{ namespace components{
/*
static int      stbi__jpeg_test(stbi__context *s);
static void    *stbi__jpeg_load(stbi__context *s, int *x, int *y, int *comp, int req_comp, stbi__result_info *ri);
static int      stbi__jpeg_info(stbi__context *s, int *x, int *y, int *comp);*/

    enum
    {
        STBI__SCAN_load=0,
        STBI__SCAN_type,
        STBI__SCAN_header
    };

    // given a value that's at position X in the zigzag stream,
    // where does it appear in the 8x8 matrix coded as row-major?
    static const stbi_uc stbi__jpeg_dezigzag[64+15] =
    {
            0,  1,  8, 16,  9,  2,  3, 10,
        17, 24, 32, 25, 18, 11,  4,  5,
        12, 19, 26, 33, 40, 48, 41, 34,
        27, 20, 13,  6,  7, 14, 21, 28,
        35, 42, 49, 56, 57, 50, 43, 36,
        29, 22, 15, 23, 30, 37, 44, 51,
        58, 59, 52, 45, 38, 31, 39, 46,
        53, 60, 61, 54, 47, 55, 62, 63,
        // let corrupt input sample past end
        63, 63, 63, 63, 63, 63, 63, 63,
        63, 63, 63, 63, 63, 63, 63
    };

    // this is a reduced-precision calculation of YCbCr-to-RGB introduced
    // to make sure the code produces the same results in both SIMD and scalar
    #define stbi__float2fixed(x)  (((int) ((x) * 4096.0f + 0.5f)) << 8)
    static void stbi__YCbCr_to_RGB_row(stbi_uc *out, const stbi_uc *y, const stbi_uc *pcb, const stbi_uc *pcr, int count, int step)
    {
        int i;
        for (i=0; i < count; ++i)
        {
            int y_fixed = (y[i] << 20) + (1<<19); // rounding
            int r,g,b;
            int cr = pcr[i] - 128;
            int cb = pcb[i] - 128;
            r = y_fixed +  cr* stbi__float2fixed(1.40200f);
            g = y_fixed + (cr*-stbi__float2fixed(0.71414f)) + ((cb*-stbi__float2fixed(0.34414f)) & 0xffff0000);
            b = y_fixed                                     +   cb* stbi__float2fixed(1.77200f);
            r >>= 20;
            g >>= 20;
            b >>= 20;
            if ((unsigned) r > 255) { if (r < 0) r = 0; else r = 255; }
            if ((unsigned) g > 255) { if (g < 0) g = 0; else g = 255; }
            if ((unsigned) b > 255) { if (b < 0) b = 0; else b = 255; }
            out[0] = (stbi_uc)r;
            out[1] = (stbi_uc)g;
            out[2] = (stbi_uc)b;
            out[3] = 255;
            out += step;
        }
    }

    // take a -128..127 value and stbi__clamp it and convert to 0..255
    qor_pp_forceinline static stbi_uc stbi__clamp(int x)
    {
        // trick to use a single test to catch both cases
        if ((unsigned int) x > 255) {
            if (x < 0) return 0;
            if (x > 255) return 255;
        }
        return (stbi_uc) x;
    }

    static void stbi__idct_block(stbi_uc *out, int out_stride, short data[64])
    {
        int i,val[64],*v=val;
        stbi_uc *o;
        short *d = data;

        // columns
        for (i=0; i < 8; ++i,++d, ++v)
        {
            // if all zeroes, shortcut -- this avoids dequantizing 0s and IDCTing
            if (d[ 8]==0 && d[16]==0 && d[24]==0 && d[32]==0
                && d[40]==0 && d[48]==0 && d[56]==0) {
                //    no shortcut                 0     seconds
                //    (1|2|3|4|5|6|7)==0          0     seconds
                //    all separate               -0.047 seconds
                //    1 && 2|3 && 4|5 && 6|7:    -0.047 seconds
                int dcterm = d[0]*4;
                v[0] = v[8] = v[16] = v[24] = v[32] = v[40] = v[48] = v[56] = dcterm;
            } else {
                STBI__IDCT_1D(d[ 0],d[ 8],d[16],d[24],d[32],d[40],d[48],d[56])
                // constants scaled things up by 1<<12; let's bring them back
                // down, but keep 2 extra bits of precision
                x0 += 512; x1 += 512; x2 += 512; x3 += 512;
                v[ 0] = (x0+t3) >> 10;
                v[56] = (x0-t3) >> 10;
                v[ 8] = (x1+t2) >> 10;
                v[48] = (x1-t2) >> 10;
                v[16] = (x2+t1) >> 10;
                v[40] = (x2-t1) >> 10;
                v[24] = (x3+t0) >> 10;
                v[32] = (x3-t0) >> 10;
            }
        }

        for (i=0, v=val, o=out; i < 8; ++i,v+=8,o+=out_stride)
        {
            // no fast case since the first 1D IDCT spread components out
            STBI__IDCT_1D(v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7])
            // constants scaled things up by 1<<12, plus we had 1<<2 from first
            // loop, plus horizontal and vertical each scale by sqrt(8) so together
            // we've got an extra 1<<3, so 1<<17 total we need to remove.
            // so we want to round that, which means adding 0.5 * 1<<17,
            // aka 65536. Also, we'll end up with -128 to 127 that we want
            // to encode as 0..255 by adding 128, so we'll add that before the shift
            x0 += 65536 + (128<<17);
            x1 += 65536 + (128<<17);
            x2 += 65536 + (128<<17);
            x3 += 65536 + (128<<17);
            // tried computing the shifts into temps, or'ing the temps to see
            // if any were out of range, but that was slower
            o[0] = stbi__clamp((x0+t3) >> 17);
            o[7] = stbi__clamp((x0-t3) >> 17);
            o[1] = stbi__clamp((x1+t2) >> 17);
            o[6] = stbi__clamp((x1-t2) >> 17);
            o[2] = stbi__clamp((x2+t1) >> 17);
            o[5] = stbi__clamp((x2-t1) >> 17);
            o[3] = stbi__clamp((x3+t0) >> 17);
            o[4] = stbi__clamp((x3-t0) >> 17);
        }
    }

    static stbi_uc *stbi__resample_row_hv_2(stbi_uc *out, stbi_uc *in_near, stbi_uc *in_far, int w, int hs)
    {
        // need to generate 2x2 samples for every one in input
        int i,t0,t1;
        if (w == 1) {
            out[0] = out[1] = stbi__div4(3*in_near[0] + in_far[0] + 2);
            return out;
        }

        t1 = 3*in_near[0] + in_far[0];
        out[0] = stbi__div4(t1+2);
        for (i=1; i < w; ++i) {
            t0 = t1;
            t1 = 3*in_near[i]+in_far[i];
            out[i*2-1] = stbi__div16(3*t0 + t1 + 8);
            out[i*2  ] = stbi__div16(3*t1 + t0 + 8);
        }
        out[w*2-1] = stbi__div4(t1+2);

        STBI_NOTUSED(hs);

        return out;
    }


    // set up the kernels
    static void stbi__setup_jpeg(stbi__jpeg *j)
    {
        j->idct_block_kernel = stbi__idct_block;
        j->YCbCr_to_RGB_kernel = stbi__YCbCr_to_RGB_row;
        j->resample_row_hv_2_kernel = stbi__resample_row_hv_2;

#ifdef STBI_SSE2
        if (stbi__sse2_available()) {
            j->idct_block_kernel = stbi__idct_simd;
            j->YCbCr_to_RGB_kernel = stbi__YCbCr_to_RGB_simd;
            j->resample_row_hv_2_kernel = stbi__resample_row_hv_2_simd;
        }
#endif

#ifdef STBI_NEON
        j->idct_block_kernel = stbi__idct_simd;
        j->YCbCr_to_RGB_kernel = stbi__YCbCr_to_RGB_simd;
        j->resample_row_hv_2_kernel = stbi__resample_row_hv_2_simd;
#endif
    }

    static void stbi__refill_buffer(stbi__context *s)
    {
        int n = (s->io.read)(s->io_user_data,(char*)s->buffer_start,s->buflen);
        s->callback_already_read += (int) (s->img_buffer - s->img_buffer_original);
        if (n == 0) {
            // at end of file, treat same as if from memory, but need to handle case
            // where s->img_buffer isn't pointing to safe memory, e.g. 0-byte file
            s->read_from_callbacks = 0;
            s->img_buffer = s->buffer_start;
            s->img_buffer_end = s->buffer_start+1;
            *s->img_buffer = 0;
        } else {
            s->img_buffer = s->buffer_start;
            s->img_buffer_end = s->buffer_start + n;
        }
    }

    qor_pp_forceinline static stbi_uc stbi__get8(stbi__context *s)
    {
        if (s->img_buffer < s->img_buffer_end)
        {
            return *s->img_buffer++;
        }
        if (s->read_from_callbacks)
        {
            stbi__refill_buffer(s);
            return *s->img_buffer++;
        }
        return 0;
    }

    static int stbi__get16be(stbi__context *s)
    {
        int z = stbi__get8(s);
        return (z << 8) + stbi__get8(s);
    }

    // if there's a pending marker from the entropy stream, return that
    // otherwise, fetch from the stream and get a marker. if there's no
    // marker, return 0xff, which is never a valid marker value
    static stbi_uc stbi__get_marker(stbi__jpeg *j)
    {
        stbi_uc x;
        if (j->marker != STBI__MARKER_none)
        {
            x = j->marker;
            j->marker = STBI__MARKER_none;
            return x;
        }
        x = stbi__get8(j->s);
        if (x != 0xff) return STBI__MARKER_none;
        while (x == 0xff)
        {
            x = stbi__get8(j->s); // consume repeated 0xff fill bytes
        }
        return x;
    }

    namespace
    {
        const char *stbi__g_failure_reason;
    }

    #ifndef STBI_NO_FAILURE_STRINGS
    static int stbi__err(const char *str)
    {
        stbi__g_failure_reason = str;
        return 0;
    }
    #endif

    static int stbi__build_huffman(stbi__huffman *h, int *count)
    {
        int i,j,k=0;
        unsigned int code;
        // build size list for each symbol (from JPEG spec)
        for (i=0; i < 16; ++i)
        {
            for (j=0; j < count[i]; ++j)
            {
                h->size[k++] = (stbi_uc) (i+1);
                if(k >= 257)
                {
                    return stbi__err("bad size list: Corrupt JPEG");
                }
            }
        }
        h->size[k] = 0;

        // compute actual symbols (from jpeg spec)
        code = 0;
        k = 0;
        for(j=1; j <= 16; ++j)
        {
            // compute delta to add to code to compute symbol id
            h->delta[j] = k - code;
            if (h->size[k] == j)
            {
                while (h->size[k] == j)
                {
                    h->code[k++] = (stbi__uint16) (code++);
                }
                if (code-1 >= (1u << j))
                {
                    return stbi__err("bad code lengths: Corrupt JPEG");
                }
            }
            // compute largest code + 1 for this size, preshifted as needed later
            h->maxcode[j] = code << (16-j);
            code <<= 1;
        }
        h->maxcode[j] = 0xffffffff;

        // build non-spec acceleration table; 255 is flag for not-accelerated
        memset(h->fast, 255, 1 << FAST_BITS);
        for (i=0; i < k; ++i)
        {
            int s = h->size[i];
            if (s <= FAST_BITS)
            {
                int c = h->code[i] << (FAST_BITS-s);
                int m = 1 << (FAST_BITS-s);
                for (j=0; j < m; ++j)
                {
                    h->fast[c+j] = (stbi_uc) i;
                }
            }
        }
        return 1;
    }

    // build a table that decodes both magnitude and value of small ACs in one go.
    static void stbi__build_fast_ac(stbi__int16* fast_ac, stbi__huffman* h)
    {
        int i;
        for (i=0; i < (1 << FAST_BITS); ++i)
        {
            stbi_uc fast = h->fast[i];
            fast_ac[i] = 0;
            if (fast < 255)
            {
                int rs = h->values[fast];
                int run = (rs >> 4) & 15;
                int magbits = rs & 15;
                int len = h->size[fast];

                if (magbits && len + magbits <= FAST_BITS)
                {
                    // magnitude code followed by receive_extend code
                    int k = ((i << len) & ((1 << FAST_BITS) - 1)) >> (FAST_BITS - magbits);
                    int m = 1 << (magbits - 1);
                    if (k < m)
                    {
                        k += (~0U << magbits) + 1;
                    }
                    // if the result is small enough, we can fit it in fast_ac table
                    if (k >= -128 && k <= 127)
                    {
                        fast_ac[i] = (stbi__int16) ((k * 256) + (run * 16) + (len + magbits));
                    }
                }
            }
        }
    }

    static void stbi__skip(stbi__context *s, int n)
    {
        if (n == 0) return;  // already there!
        if (n < 0)
        {
            s->img_buffer = s->img_buffer_end;
            return;
        }
        if (s->io.read)
        {
            int blen = (int) (s->img_buffer_end - s->img_buffer);
            if (blen < n)
            {
                s->img_buffer = s->img_buffer_end;
                (s->io.skip)(s->io_user_data, n - blen);
                return;
            }
        }
        s->img_buffer += n;
    }

    static int stbi__process_marker(stbi__jpeg *z, int m)
    {
        int L;
        switch (m) {
            case STBI__MARKER_none: // no marker found
                return stbi__err("expected marker: Corrupt JPEG");

            case 0xDD: // DRI - specify restart interval
                if (stbi__get16be(z->s) != 4) return stbi__err("bad DRI len: Corrupt JPEG");
                z->restart_interval = stbi__get16be(z->s);
                return 1;

            case 0xDB: // DQT - define quantization table
                L = stbi__get16be(z->s)-2;
                while (L > 0) {
                    int q = stbi__get8(z->s);
                    int p = q >> 4, sixteen = (p != 0);
                    int t = q & 15,i;
                    if (p != 0 && p != 1) return stbi__err("bad DQT type: Corrupt JPEG");
                    if (t > 3) return stbi__err("bad DQT table: Corrupt JPEG");

                    for (i=0; i < 64; ++i)
                    z->dequant[t][stbi__jpeg_dezigzag[i]] = (stbi__uint16)(sixteen ? stbi__get16be(z->s) : stbi__get8(z->s));
                    L -= (sixteen ? 129 : 65);
                }
                return L==0;

            case 0xC4: // DHT - define huffman table
                L = stbi__get16be(z->s)-2;
                while (L > 0) {
                    stbi_uc *v;
                    int sizes[16],i,n=0;
                    int q = stbi__get8(z->s);
                    int tc = q >> 4;
                    int th = q & 15;
                    if (tc > 1 || th > 3) return stbi__err("bad DHT header: Corrupt JPEG");
                    for (i=0; i < 16; ++i) {
                    sizes[i] = stbi__get8(z->s);
                    n += sizes[i];
                    }
                    if(n > 256) return stbi__err("bad DHT header: Corrupt JPEG"); // Loop over i < n would write past end of values!
                    L -= 17;
                    if (tc == 0) {
                    if (!stbi__build_huffman(z->huff_dc+th, sizes)) return 0;
                    v = z->huff_dc[th].values;
                    } else {
                    if (!stbi__build_huffman(z->huff_ac+th, sizes)) return 0;
                    v = z->huff_ac[th].values;
                    }
                    for (i=0; i < n; ++i)
                    v[i] = stbi__get8(z->s);
                    if (tc != 0)
                    stbi__build_fast_ac(z->fast_ac[th], z->huff_ac + th);
                    L -= n;
                }
                return L==0;
        }

        // check for comment block or APP blocks
        if ((m >= 0xE0 && m <= 0xEF) || m == 0xFE)
        {
            L = stbi__get16be(z->s);
            if (L < 2) {
                if (m == 0xFE)
                    return stbi__err("bad COM len: Corrupt JPEG");
                else
                    return stbi__err("bad APP len: Corrupt JPEG");
            }
            L -= 2;

            if (m == 0xE0 && L >= 5) { // JFIF APP0 segment
                static const unsigned char tag[5] = {'J','F','I','F','\0'};
                int ok = 1;
                int i;
                for (i=0; i < 5; ++i)
                    if (stbi__get8(z->s) != tag[i])
                    ok = 0;
                L -= 5;
                if (ok)
                    z->jfif = 1;
            }
            else if (m == 0xEE && L >= 12)
            { // Adobe APP14 segment
                static const unsigned char tag[6] = {'A','d','o','b','e','\0'};
                int ok = 1;
                int i;
                for (i=0; i < 6; ++i)
                {
                    if (stbi__get8(z->s) != tag[i])
                    {
                        ok = 0;
                    }
                }
                L -= 6;
                if (ok)
                {
                    stbi__get8(z->s); // version
                    stbi__get16be(z->s); // flags0
                    stbi__get16be(z->s); // flags1
                    z->app14_color_transform = stbi__get8(z->s); // color transform
                    L -= 6;
                }
            }

            stbi__skip(z->s, L);
            return 1;
        }

        return stbi__err("unknown marker: Corrupt JPEG");
    }

    qor_pp_forceinline static int stbi__at_eof(stbi__context *s)
    {
        if (s->io.read)
        {
            if (!(s->io.eof)(s->io_user_data)) return 0;
            // if feof() is true, check if buffer = end
            // special case: we've only got the special 0 character at the end
            if (s->read_from_callbacks == 0) return 1;
        }

        return s->img_buffer >= s->img_buffer_end;
    }

    // returns 1 if the product is valid, 0 on overflow.
    // negative factors are considered invalid.
    static int stbi__mul2sizes_valid(int a, int b)
    {
        if (a < 0 || b < 0) return 0;
        if (b == 0) return 1; // mul-by-0 is always safe
        // portable way to check for no overflows in a*b
        return a <= INT_MAX/b;
    }

    // return 1 if the sum is valid, 0 on overflow.
    // negative terms are considered invalid.
    static int stbi__addsizes_valid(int a, int b)
    {
        if (b < 0) return 0;
        // now 0 <= b <= INT_MAX, hence also
        // 0 <= INT_MAX - b <= INTMAX.
        // And "a + b <= INT_MAX" (which might overflow) is the
        // same as a <= INT_MAX - b (no overflow)
        return a <= INT_MAX - b;
    }

    // returns 1 if "a*b*c + add" has no negative terms/factors and doesn't overflow
    static int stbi__mad3sizes_valid(int a, int b, int c, int add)
    {
        return stbi__mul2sizes_valid(a, b) && stbi__mul2sizes_valid(a*b, c) && stbi__addsizes_valid(a*b*c, add);
    }

    // returns 1 if "a*b + add" has no negative terms/factors and doesn't overflow
    static int stbi__mad2sizes_valid(int a, int b, int add)
    {
    return stbi__mul2sizes_valid(a, b) && stbi__addsizes_valid(a*b, add);
    }

    static void *stbi__malloc(size_t size)
    {
        return new byte[size];
    }

    static void *stbi__malloc_mad2(int a, int b, int add)
    {
        if (!stbi__mad2sizes_valid(a, b, add)) return NULL;
        return stbi__malloc(a*b + add);
    }

    static void *stbi__malloc_mad3(int a, int b, int c, int add)
    {
        if (!stbi__mad3sizes_valid(a, b, c, add)) return NULL;
        return stbi__malloc(a*b*c + add);
    }

    static int stbi__free_jpeg_components(stbi__jpeg *z, int ncomp, int why)
    {
        int i;
        for (i=0; i < ncomp; ++i)
        {
            if (z->img_comp[i].raw_data)
            {
                delete((unsigned char*)(z->img_comp[i].raw_data));
                z->img_comp[i].raw_data = nullptr;
                z->img_comp[i].data = nullptr;
            }
            if (z->img_comp[i].raw_coeff)
            {
                delete((unsigned char*)(z->img_comp[i].raw_coeff));
                z->img_comp[i].raw_coeff = 0;
                z->img_comp[i].coeff = 0;
            }
            if (z->img_comp[i].linebuf)
            {
                delete(z->img_comp[i].linebuf);
                z->img_comp[i].linebuf = nullptr;
            }
        }
        return why;
    }


    static int stbi__process_frame_header(stbi__jpeg *z, int scan)
    {
        stbi__context *s = z->s;
        int Lf,p,i,q, h_max=1,v_max=1,c;
        Lf = stbi__get16be(s);         if (Lf < 11) return stbi__err("bad SOF len: Corrupt JPEG"); // JPEG
        p  = stbi__get8(s);            if (p != 8) return stbi__err("only 8-bit: JPEG format not supported: 8-bit only"); // JPEG baseline
        s->img_y = stbi__get16be(s);   if (s->img_y == 0) return stbi__err("no header height: JPEG format not supported: delayed height"); // Legal, but we don't handle it--but neither does IJG
        s->img_x = stbi__get16be(s);   if (s->img_x == 0) return stbi__err("0 width: Corrupt JPEG"); // JPEG requires
        if (s->img_y > STBI_MAX_DIMENSIONS) return stbi__err("too large: Very large image (corrupt?)");
        if (s->img_x > STBI_MAX_DIMENSIONS) return stbi__err("too large: Very large image (corrupt?)");
        c = stbi__get8(s);
        if (c != 3 && c != 1 && c != 4) return stbi__err("bad component count: Corrupt JPEG");
        s->img_n = c;
        for (i=0; i < c; ++i)
        {
            z->img_comp[i].data = nullptr;
            z->img_comp[i].linebuf = nullptr;
        }

        if (Lf != 8+3*s->img_n) return stbi__err("bad SOF len: Corrupt JPEG");

        z->rgb = 0;
        for (i=0; i < s->img_n; ++i)
        {
            static const unsigned char rgb[3] = { 'R', 'G', 'B' };
            z->img_comp[i].id = stbi__get8(s);
            if (s->img_n == 3 && z->img_comp[i].id == rgb[i])
            {
                ++z->rgb;
            }
            q = stbi__get8(s);
            z->img_comp[i].h = (q >> 4);  if (!z->img_comp[i].h || z->img_comp[i].h > 4) return stbi__err("bad H: Corrupt JPEG");
            z->img_comp[i].v = q & 15;    if (!z->img_comp[i].v || z->img_comp[i].v > 4) return stbi__err("bad V: Corrupt JPEG");
            z->img_comp[i].tq = stbi__get8(s);  if (z->img_comp[i].tq > 3) return stbi__err("bad TQ: Corrupt JPEG");
        }

        if (scan != STBI__SCAN_load) return 1;

        if (!stbi__mad3sizes_valid(s->img_x, s->img_y, s->img_n, 0)) return stbi__err("too large: Image too large to decode");

        for (i=0; i < s->img_n; ++i)
        {
            if (z->img_comp[i].h > h_max) h_max = z->img_comp[i].h;
            if (z->img_comp[i].v > v_max) v_max = z->img_comp[i].v;
        }

        // check that plane subsampling factors are integer ratios; our resamplers can't deal with fractional ratios
        // and I've never seen a non-corrupted JPEG file actually use them
        for (i=0; i < s->img_n; ++i)
        {
            if (h_max % z->img_comp[i].h != 0) return stbi__err("bad H: Corrupt JPEG");
            if (v_max % z->img_comp[i].v != 0) return stbi__err("bad V: Corrupt JPEG");
        }

        // compute interleaved mcu info
        z->img_h_max = h_max;
        z->img_v_max = v_max;
        z->img_mcu_w = h_max * 8;
        z->img_mcu_h = v_max * 8;
        // these sizes can't be more than 17 bits
        z->img_mcu_x = (s->img_x + z->img_mcu_w-1) / z->img_mcu_w;
        z->img_mcu_y = (s->img_y + z->img_mcu_h-1) / z->img_mcu_h;

        for (i=0; i < s->img_n; ++i)
        {
            // number of effective pixels (e.g. for non-interleaved MCU)
            z->img_comp[i].x = (s->img_x * z->img_comp[i].h + h_max-1) / h_max;
            z->img_comp[i].y = (s->img_y * z->img_comp[i].v + v_max-1) / v_max;
            // to simplify generation, we'll allocate enough memory to decode
            // the bogus oversized data from using interleaved MCUs and their
            // big blocks (e.g. a 16x16 iMCU on an image of width 33); we won't
            // discard the extra data until colorspace conversion
            //
            // img_mcu_x, img_mcu_y: <=17 bits; comp[i].h and .v are <=4 (checked earlier)
            // so these muls can't overflow with 32-bit ints (which we require)
            z->img_comp[i].w2 = z->img_mcu_x * z->img_comp[i].h * 8;
            z->img_comp[i].h2 = z->img_mcu_y * z->img_comp[i].v * 8;
            z->img_comp[i].coeff = 0;
            z->img_comp[i].raw_coeff = 0;
            z->img_comp[i].linebuf = nullptr;
            z->img_comp[i].raw_data = stbi__malloc_mad2(z->img_comp[i].w2, z->img_comp[i].h2, 15);
            if (z->img_comp[i].raw_data == nullptr)
            {
                return stbi__free_jpeg_components(z, i+1, stbi__err("outofmem: Out of memory"));
            }
            // align blocks for idct using mmx/sse
            z->img_comp[i].data = (stbi_uc*) (((size_t) z->img_comp[i].raw_data + 15) & ~15);
            if (z->progressive)
            {
                // w2, h2 are multiples of 8 (see above)
                z->img_comp[i].coeff_w = z->img_comp[i].w2 / 8;
                z->img_comp[i].coeff_h = z->img_comp[i].h2 / 8;
                z->img_comp[i].raw_coeff = stbi__malloc_mad3(z->img_comp[i].w2, z->img_comp[i].h2, sizeof(short), 15);
                if (z->img_comp[i].raw_coeff == nullptr)
                {
                    return stbi__free_jpeg_components(z, i+1, stbi__err("outofmem: Out of memory"));
                }
                z->img_comp[i].coeff = (short*) (((size_t) z->img_comp[i].raw_coeff + 15) & ~15);
            }
        }

        return 1;
    }

    static int stbi__decode_jpeg_header(stbi__jpeg *z, int scan)
    {
        int m;
        z->jfif = 0;
        z->app14_color_transform = -1; // valid values are 0,1,2
        z->marker = STBI__MARKER_none; // initialize cached marker to empty
        m = stbi__get_marker(z);
        if (!stbi__SOI(m)) return stbi__err("no SOI Corrupt JPEG");
        if (scan == STBI__SCAN_type) return 1;
        m = stbi__get_marker(z);
        while (!stbi__SOF(m))
        {
            if (!stbi__process_marker(z,m)) return 0;
            m = stbi__get_marker(z);
            while (m == STBI__MARKER_none)
            {
                // some files have extra padding after their blocks, so ok, we'll scan
                if (stbi__at_eof(z->s)) return stbi__err("no SOF Corrupt JPEG");
                m = stbi__get_marker(z);
            }
        }
        z->progressive = stbi__SOF_progressive(m);
        if (!stbi__process_frame_header(z, scan)) return 0;
        return 1;
    }

    pipeline::FlowState JPEGDecodeFilter::Decode(size_t& unitsProcessed, size_t unitsToProcess)
    {
        int r;
        stbi__jpeg j{0};
        stbi__context s{0};
        //s.img_buffer = data;
        //s.img_buffer_end = data + unitsToProcess;

        j.s = &s;
        stbi__setup_jpeg(&j);
        r = stbi__decode_jpeg_header(&j, STBI__SCAN_header/*STBI__SCAN_type*/);
        //stbi__rewind(s);
        //return r;
        return pipeline::FlowState::Ok;
    }

    pipeline::FlowState JPEGDecodeFilter::ReadFilter(size_t& unitsProcessed, size_t unitsToProcess)
    {
        //Here we can read from the source at will and whatever size we like
        unitsProcessed = 1;//We read 1 JPEG
        return pipeline::FlowState::Ok;
    }

}}}//qor::pipeline::components
