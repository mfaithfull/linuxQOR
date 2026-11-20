// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_COMPONENTS_FRAMEWORK_PIPELINE_FILTERS_JPEGDECODE
#define QOR_PP_H_COMPONENTS_FRAMEWORK_PIPELINE_FILTERS_JPEGDECODE

#include <stdlib.h>
#include "src/framework/data/pipeline/filter.h"

namespace qor{ namespace pipeline{ namespace components{

    typedef unsigned char stbi_uc;
    typedef unsigned short stbi_us;
    typedef uint16_t stbi__uint16;
    typedef int16_t  stbi__int16;
    typedef uint32_t stbi__uint32;
    typedef int32_t  stbi__int32;

// huffman decoding acceleration
#define FAST_BITS   9  // larger handles more cases; smaller stomps less cache

    typedef struct
    {
        int      (*read)  (void *user,char *data,int size);   // fill 'data' with 'size' bytes.  return number of bytes actually read
        void     (*skip)  (void *user,int n);                 // skip the next 'n' bytes, or 'unget' the last -n bytes if negative
        int      (*eof)   (void *user);                       // returns nonzero if we are at end of file/data
    } stbi_io_callbacks;

    typedef struct
    {
        stbi__uint32 img_x, img_y;
        int img_n, img_out_n;

        stbi_io_callbacks io;
        void *io_user_data;

        int read_from_callbacks;
        int buflen;
        stbi_uc buffer_start[128];
        int callback_already_read;

        stbi_uc *img_buffer, *img_buffer_end;
        stbi_uc *img_buffer_original, *img_buffer_original_end;
    } stbi__context;

    typedef struct
    {
        stbi_uc  fast[1 << FAST_BITS];
        // weirdly, repacking this into AoS is a 10% speed loss, instead of a win
        stbi__uint16 code[256];
        stbi_uc  values[256];
        stbi_uc  size[257];
        unsigned int maxcode[18];
        int    delta[17];   // old 'firstsymbol' - old 'firstcode'
    } stbi__huffman;

    typedef struct
    {
        stbi__context *s;
        stbi__huffman huff_dc[4];
        stbi__huffman huff_ac[4];
        stbi__uint16 dequant[4][64];
        stbi__int16 fast_ac[4][1 << FAST_BITS];

        // sizes for components, interleaved MCUs
        int img_h_max, img_v_max;
        int img_mcu_x, img_mcu_y;
        int img_mcu_w, img_mcu_h;

        // definition of jpeg image component
        struct
        {
            int id;
            int h,v;
            int tq;
            int hd,ha;
            int dc_pred;

            int x,y,w2,h2;
            stbi_uc *data;
            void *raw_data, *raw_coeff;
            stbi_uc *linebuf;
            short   *coeff;   // progressive only
            int      coeff_w, coeff_h; // number of 8x8 coefficient blocks
        } img_comp[4];

        stbi__uint32   code_buffer; // jpeg entropy-coded buffer
        int            code_bits;   // number of valid bits
        unsigned char  marker;      // marker seen while filling entropy buffer
        int            nomore;      // flag if we saw a marker so must stop

        int            progressive;
        int            spec_start;
        int            spec_end;
        int            succ_high;
        int            succ_low;
        int            eob_run;
        int            jfif;
        int            app14_color_transform; // Adobe APP14 tag
        int            rgb;

        int scan_n, order[4];
        int restart_interval, todo;

        // kernels
        void (*idct_block_kernel)(stbi_uc *out, int out_stride, short data[64]);
        void (*YCbCr_to_RGB_kernel)(stbi_uc *out, const stbi_uc *y, const stbi_uc *pcb, const stbi_uc *pcr, int count, int step);
        stbi_uc *(*resample_row_hv_2_kernel)(stbi_uc *out, stbi_uc *in_near, stbi_uc *in_far, int w, int hs);
    } stbi__jpeg;

    class qor_pp_module_interface(QOR_JPEGDECODE) JPEGDecodeFilter : public qor::pipeline::Filter
    {
    public:

        JPEGDecodeFilter() = default;
        virtual ~JPEGDecodeFilter() = default;

        virtual pipeline::FlowState ReadFilter(size_t& unitsProcessed, size_t unitsToProcess);

        virtual pipeline::FlowState WriteFilter(size_t& unitsProcessed, size_t unitsToProcess)
        {
            return Decode(unitsProcessed, unitsToProcess);
        }

        virtual pipeline::FlowState Decode(size_t& unitsProcessed, size_t unitsToProcess);

    };

}}}//qor::pipeline::components

#endif//QOR_PP_H_COMPONENTS_FRAMEWORK_PIPELINE_FILTERS_JPEGDECODE
