// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

/*
    LICENSE
      zlib License

      (C) Copyright 2024-2025 Jimmy Lefevre

      This software is provided 'as-is', without any express or implied
      warranty.  In no event will the authors be held liable for any damages
      arising from the use of this software.

      Permission is granted to anyone to use this software for any purpose,
      including commercial applications, and to alter it and redistribute it
      freely, subject to the following restrictions:

      1. The origin of this software must not be misrepresented; you must not
         claim that you wrote the original software. If you use this software
         in a product, an acknowledgment in the product documentation would be
         appreciated but is not required.
      2. Altered source versions must be plainly marked as such, and must not be
         misrepresented as being the original software.
      3. This notice may not be removed or altered from any source distribution.
*/

// doc: docs/src/qor/essentials/text/shaping/engine/context_font.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../core/allocator.h"
#include "../core/hash.h"
#include "../engine/context_font.h"

namespace qor{ namespace textshaping{

kbts__context_font *kbts__ShapePushFont(kbts_shape_context *Context, kbts_u32 *Handle)
{
  kbts__context_font *Result = 0;

  if(!Context->Error)
  {
    kbts__arena_lifetime Lifetime = kbts__BeginLifetime(&Context->FontArena);

    kbts__context_font_block_header *LastBlockHeader = Context->FontBlockSentinel.Prev;

    if(!(Context->FontCount & (KBTS__CONTEXT_FONTS_PER_BLOCK - 1)))
    {
      // D4: non-QOR allocation. New context-font blocks allocated via the font
      // arena (its allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
      kbts__context_font_block *NewBlock = kbts__PushType(&Context->FontArena, kbts__context_font_block);
      if(!NewBlock)
      {
        Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
        return 0;
      }
      std::memset(NewBlock, 0, sizeof(*NewBlock));

      if(NewBlock)
      {
        kbts__context_font_block_header *NewBlockHeader = &NewBlock->Header;

        KBTS__DLLIST_INSERT_BEFORE(NewBlockHeader, &Context->FontBlockSentinel);

        KBTS__FOR(FontIndex, 0, KBTS__CONTEXT_FONTS_PER_BLOCK)
        {
          NewBlock->Fonts[FontIndex].Generation = 0;
        }

        LastBlockHeader = NewBlockHeader;
      }
      else
      {
        Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
      }
    }

    if(!Context->Error)
    {
      kbts__context_font_block *LastBlock = (kbts__context_font_block *)LastBlockHeader;
      kbts_un NewFontIndex = Context->FontCount++;

      Result = &LastBlock->Fonts[NewFontIndex & (KBTS__CONTEXT_FONTS_PER_BLOCK - 1)];
      Result->Lifetime = Lifetime;
      Result->Generation += 1;
      KBTS__ZERO_TYPE(&Result->Info);

      *Handle = ((kbts_u32)Result->Generation << 16) | (kbts_u32)NewFontIndex;
    }
  }

  return Result;
}

kbts__context_font *kbts__GetContextFont(kbts_shape_context *Context, kbts_u32 ContextFontHandle)
{
  kbts__context_font *Result = 0;
  if(!Context->Error)
  {
    kbts_un FontIndex = ContextFontHandle & 0xFFFF;
    if(FontIndex < Context->FontCount)
    {
      kbts_un RunningIndex = FontIndex;
      kbts__context_font_block_header *BlockHeader = Context->FontBlockSentinel.Next;
      while(RunningIndex >= KBTS__CONTEXT_FONTS_PER_BLOCK)
      {
        BlockHeader = BlockHeader->Next;
        RunningIndex -= KBTS__CONTEXT_FONTS_PER_BLOCK;
      }

      kbts__context_font_block *Block = (kbts__context_font_block *)BlockHeader;
      kbts__context_font *Font = &Block->Fonts[RunningIndex];
      kbts_un FontGeneration = ContextFontHandle >> 16;

      if(Font->Generation == FontGeneration)
      {
        Result = Font;
      }
    }
  }

  return Result;
}

int kbts__ShapeSetFontVariations(kbts_shape_context *Context, kbts_u32 ContextFontHandle, kbts_variation *Variations, int VariationCount, kbts__shape_set_font_variations_flags Flags)
{
  int Result = 0;
  kbts__context_font *ContextFont = kbts__GetContextFont(Context, ContextFontHandle);

  if(ContextFont)
  {
    int AxisCount;
    kbts_GetVariationInfo(ContextFont->Info.Font, &AxisCount, 0);

    if(AxisCount > 0)
    {
      float *VariationVector = ContextFont->Info.VariationVector;

      for(int AxisIndex = 0;
          AxisIndex < AxisCount;
          ++AxisIndex)
      {
        kbts_variation_axis_info AxisInfo;
        kbts_GetVariationAxisInfo(ContextFont->Info.Font, AxisIndex, &AxisInfo);

        float AxisValue = AxisInfo.DefaultValue;
        int Found = 0;

        for(int VariationIndex = 0;
            VariationIndex < VariationCount;
            ++VariationIndex)
        {
          kbts_variation *Variation = &Variations[VariationIndex];

          if(Variation->Tag == AxisInfo.Tag)
          {
            AxisValue = Variation->Value;
            Result += 1;
            Found = 1;

            break;
          }
        }

        if(Found ||
           (Flags & KBTS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET))
        {
          VariationVector[AxisIndex] = AxisValue;
        }
      }

      ContextFont->Info.Flags |= KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY;
    }
  }

  return Result;
}

int kbts_ShapeSetFontVariations(kbts_shape_context *Context, kbts_u32 ContextFontHandle, kbts_variation *Variations, int VariationCount)
{
  return kbts__ShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, 0);
}

void kbts__InitializeContextFont(kbts_shape_context *Context, kbts__context_font *ContextFont, kbts_font *Font)
{
  KBTS_ASSERT(Font->Blob);
  ContextFont->Info.Font = Font;

  int AxisCount;
  kbts_GetVariationInfo(Font, &AxisCount, 0);
  // D4: non-QOR allocation. The variation vector allocated via the font arena
  // (its allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
  ContextFont->Info.VariationVector = kbts__PushArray(&Context->FontArena, float, AxisCount);
}

kbts_font *kbts_ShapePushFont2(kbts_shape_context *Context, kbts_font *Font, kbts_variation *Variations, int VariationCount, kbts_u32 *ContextFontHandle_)
{
  kbts_u32 ContextFontHandle = 0xFFFF0000u;

  if(!Context->Error && Font && Font->Blob)
  {
    kbts__context_font *ContextFont = kbts__ShapePushFont(Context, &ContextFontHandle);

    if(ContextFont)
    {
      kbts__InitializeContextFont(Context, ContextFont, Font);

      kbts__ShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, KBTS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET);
    }
  }

  if(ContextFontHandle_)
  {
    *ContextFontHandle_ = ContextFontHandle;
  }

  return Font;
}

kbts_font *kbts_ShapePushFont(kbts_shape_context *Context, kbts_font *Font)
{
  kbts_font *Result = kbts_ShapePushFont2(Context, Font, 0, 0, 0);
  return Result;
}

kbts_font *kbts_ShapePopFont(kbts_shape_context *Context)
{
  kbts_font *Result = 0;

  if(!Context->Error && Context->FontCount)
  {
    kbts__context_font_block *Block = (kbts__context_font_block *)Context->FontBlockSentinel.Prev;
    kbts_un BlockFontIndex = (Context->FontCount - 1) & (KBTS__CONTEXT_FONTS_PER_BLOCK - 1);
    kbts__context_font *Font = &Block->Fonts[BlockFontIndex];
    Result = Font->Info.Font;

    if(!BlockFontIndex)
    {
      // The EndLifetime() call below will also free this font block.
      KBTS__DLLIST_REMOVE(&Block->Header);
    }

    kbts__EndLifetime(&Font->Lifetime);
    Context->FontCount -= 1;
  }

  return Result;
}

kbts_font *kbts_ShapePushFontFromFile2(kbts_shape_context *Context, const char *FileName, int FontIndex, kbts_variation *Variations, int VariationCount, kbts_u32 *ContextFontHandle_)
{
  kbts_font *Result = 0;
  kbts_u32 ContextFontHandle = 0xFFFF0000u;
  kbts__context_font *ContextFont = kbts__ShapePushFont(Context, &ContextFontHandle);

  if(ContextFont)
  {
    // D4: non-QOR allocation. The kbts_font allocated via the font arena (its
    // allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
    Result = kbts__PushType(&Context->FontArena, kbts_font);
    if(Result)
    {
      *Result = kbts_FontFromFile(FileName, FontIndex, kbts__ArenaAllocator, &Context->FontArena, 0, 0);

      if(!Result->Error)
      {
        kbts__InitializeContextFont(Context, ContextFont, Result);

        kbts__ShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, KBTS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET);
      }
      else
      {
        kbts_ShapePopFont(Context);
        Result = 0;
      }
    }
    else
    {
      Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
    }
  }

  if(ContextFontHandle_)
  {
    *ContextFontHandle_ = ContextFontHandle;
  }

  return Result;
}

kbts_font *kbts_ShapePushFontFromFile(kbts_shape_context *Context, const char *FileName, int FontIndex)
{
  kbts_font *Result = kbts_ShapePushFontFromFile2(Context, FileName, FontIndex, 0, 0, 0);
  return Result;
}

kbts_font *kbts_ShapePushFontFromMemory2(kbts_shape_context *Context, void *Memory, int Length, int FontIndex, kbts_variation *Variations, int VariationCount, kbts_u32 *ContextFontHandle_)
{
  kbts_font *Result = 0;
  kbts_u32 ContextFontHandle = 0xFFFF0000u;

  if(Length > 0)
  {
    kbts__context_font *ContextFont = kbts__ShapePushFont(Context, &ContextFontHandle);

    if(ContextFont)
    {
      // D4: non-QOR allocation. The kbts_font allocated via the font arena (its
      // allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
      Result = kbts__PushType(&Context->FontArena, kbts_font);

      if(Result)
      {
        std::memset(Result, 0, sizeof(*Result));

        int ScratchSize, OutputSize;
        kbts_load_font_state State = KBTS__ZERO;
        kbts_load_font_error Error = kbts_LoadFont(Result, &State, Memory, Length, FontIndex, &ScratchSize, &OutputSize);
        if(Error == KBTS_LOAD_FONT_ERROR_NEED_TO_CREATE_BLOB)
        {
          // D4: non-QOR allocation. The scratch and output blob buffers
          // allocated via the scratch and font arenas (their allocators default
          // to kbts__DefaultAllocator); see shaping/status.md.
          void *Scratch = kbts__PushSize(&Context->ScratchArena, (kbts_un)ScratchSize, 8);
          void *Output = kbts__PushSize(&Context->FontArena, (kbts_un)OutputSize, 8);

          Error = kbts_PlaceBlob(Result, &State, Scratch, Output);
        }

        if(!Error)
        {
          kbts__InitializeContextFont(Context, ContextFont, Result);

          kbts__ShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, KBTS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET);
        }
        else
        {
          kbts_ShapePopFont(Context);
          Result = 0;
        }
      }
      else
      {
        Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
      }
    }
  }

  return Result;
}

kbts_font *kbts_ShapePushFontFromMemory(kbts_shape_context *Context, void *Memory, int Length, int FontIndex)
{
  kbts_font *Result = kbts_ShapePushFontFromMemory2(Context, Memory, Length, FontIndex, 0, 0, 0);
  return Result;
}

kbts__interned_context_font_info *kbts__InternContextFontInfo(kbts_shape_context *Context, kbts__context_font_info *FontInfo)
{
  kbts__interned_context_font_info *Result = &Context->DummyFontInfo;

  if(FontInfo)
  {
    Result = FontInfo->Interned;

    if(!Result ||
       (FontInfo->Flags & KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY))
    {
      int AxisCount;
      kbts_GetVariationInfo(FontInfo->Font, &AxisCount, 0);

      // D4: non-QOR allocation. The interned record allocated via the scratch
      // arena (its allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
      kbts__interned_context_font_info *New = kbts__PushType(&Context->ScratchArena, kbts__interned_context_font_info);

      if(New)
      {
        float *VariationVector;

        if(Result &&
           !(FontInfo->Flags & KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY))
        {
          VariationVector = Result->VariationVector;
        }
        else
        {
          // D4: non-QOR allocation. The variation vector allocated via the
          // scratch arena (its allocator defaults to kbts__DefaultAllocator);
          // see shaping/status.md.
          VariationVector = kbts__PushArray(&Context->ScratchArena, float, AxisCount);

          if(VariationVector)
          {
            std::memcpy(VariationVector, FontInfo->VariationVector, sizeof(*VariationVector) * AxisCount);
          }
          else
          {
            Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

            return 0;
          }
        }

        New->Font = FontInfo->Font;
        New->VariationVector = VariationVector;
        New->VariationVectorNormalized = 0;

        kbts__murmur_state Murmur;
        kbts__MurmurBegin(&Murmur, 0x97978573);
        kbts__MurmurAbsorb(&Murmur, (kbts_u32)(kbts_un)FontInfo->Font);
        kbts__MurmurAbsorb(&Murmur, (kbts_u32)((kbts_un)FontInfo->Font >> 32));
        if(VariationVector)
        {
          for(int AxisIndex = 0;
              AxisIndex < AxisCount;
              ++AxisIndex)
          {
            typedef union {kbts_u32 U; float F;} uf;
            uf *Axis = (uf *)&VariationVector[AxisIndex];

            kbts__MurmurAbsorb(&Murmur, Axis->U);
          }
        }
        New->Hash = kbts__MurmurFinalize(&Murmur);

        FontInfo->Interned = New;
        FontInfo->Flags &= ~KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY;

        Result = New;
      }
      else
      {
        Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

        return 0;
      }
    }
  }

  return Result;
}

}}//qor::textshaping