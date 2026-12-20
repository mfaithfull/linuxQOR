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

// doc: docs/src/qor/essentials/text/shaping/font/lifecycle.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../font/lifecycle.h"

namespace qor{ namespace textshaping{

TS_font TS_FontFromMemory(void *FileData, int FileSize, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData)
{
  TS_font Result = QOR_PP_TS__ZERO;

  if(!Allocator)
  {
    // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
    Allocator = TSDefaultAllocator;
  }

  if(FileData && (FileSize > 0))
  {
    TS_load_font_state LoadFontState = QOR_PP_TS__ZERO;
    int ScratchSize, OutputSize;
    TS_load_font_error Error = TS_LoadFont(&Result, &LoadFontState, FileData, (int)FileSize, FontIndex, &ScratchSize, &OutputSize);

    if(Error == QOR_PP_TS_LOAD_FONT_ERROR_NEED_TO_CREATE_BLOB)
    {
      void *ScratchMemory = TSAllocatorAllocate(Allocator, AllocatorData, (size_t)ScratchSize);
      void *OutputMemory = TSAllocatorAllocate(Allocator, AllocatorData, (size_t)OutputSize);

      TS_PlaceBlob(&Result, &LoadFontState, ScratchMemory, OutputMemory);

      if(Result.Error)
      {
        TSAllocatorFree(Allocator, AllocatorData, OutputMemory);
      }
      TSAllocatorFree(Allocator, AllocatorData, ScratchMemory);

      Result.Allocator = Allocator;
      Result.AllocatorData = AllocatorData;
    }
  }

  return Result;
}

TS_font TS_FontFromFile(const char *FileName, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData, void **FileData, int *FileSize_)
{
  TS_font Result = QOR_PP_TS__ZERO;

  if(!Allocator)
  {
    // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
    Allocator = TSDefaultAllocator;
  }

  FILE *File = fopen(FileName, "rb");

  if(File)
  {
    fseek(File, 0, SEEK_END);
    long FileSize = ftell(File);
    fseek(File, 0, SEEK_SET);

    if(FileSize > 0)
    {
      void *Data = TSAllocatorAllocate(Allocator, AllocatorData, (size_t)FileSize);

      if(Data)
      {
        size_t Ok = fread(Data, (size_t)FileSize, 1, File);

        if(Ok)
        {
          Result = TS_FontFromMemory(Data, (int)FileSize, FontIndex, Allocator, AllocatorData);

          if(!Result.Error)
          {
            if(FileData)
            {
              *FileData = Data;
            }
            else
            {
              TSAllocatorFree(Allocator, AllocatorData, Data);
            }

            if(FileSize_)
            {
              *FileSize_ = (int)FileSize;
            }
          }
        }
        else
        {
          Result.Error = QOR_PP_TS_LOAD_FONT_ERROR_READ_ERROR;
        }

        if(Result.Error)
        {
          TSAllocatorFree(Allocator, AllocatorData, Data);
        }
      }
      else
      {
        Result.Error = QOR_PP_TS_LOAD_FONT_ERROR_OUT_OF_MEMORY;
      }
    }

    fclose(File);
  }
  else
  {
    Result.Error = QOR_PP_TS_LOAD_FONT_ERROR_COULD_NOT_OPEN_FILE;
  }

  return Result;
}

void TS_FreeFont(TS_font *Font)
{
  if(Font->Blob && Font->Allocator)
  {
    TSAllocatorFree(Font->Allocator, Font->AllocatorData, Font->Blob);
  }
}

}}//qor::textshaping