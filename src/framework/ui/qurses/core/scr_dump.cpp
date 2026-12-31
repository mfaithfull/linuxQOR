// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/scr_dump.md

#include "src/configuration/configuration.h"

/* Phase 5 (docs/CPP_PLAN5.md): QPD v1 field-by-field serialization.
 *
 * putwin/getwin serialize one window (Window methods); scr_dump/scr_init/
 * scr_restore/scr_set operate on curscr (Screen methods). The C API entry
 * points were removed in step 5; callers use the qurses methods directly.
 *
 * The format (docs/CPP_PLAN5.md §2):
 *   "QPD" (3 bytes) + version byte 1 + uint32 record count + records.
 *   Each record serializes the WINDOW fields explicitly in canonical
 *   little-endian, no pointer values. Subwindows/subpads are dumped with
 *   their full ancestor chain (root-first) and reconstructed top-down with
 *   line sharing (the subwindow's rows point into the parent's buffers).
 *
 * Old "PDC"-marked dumps are rejected by getwin (marker mismatch).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"

#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace qor { namespace ui { namespace qurses {

static const char QPD_MARKER[3] = { 'Q', 'P', 'D' };
static const unsigned char QDUMPVER = 1;

static constexpr int MAX_GEOMETRY = 1 << 20;

/*----------------------------------------------------------------------
 * Canonical little-endian encoding helpers (docs/CPP_PLAN5.md §4).
 * Each integer is written/read as explicit bytes, low-order-first, so
 * the format is host-endianness independent.
 *----------------------------------------------------------------------*/

static bool putU8(FILE* f, unsigned char v)
{
    return fwrite(&v, 1, 1, f) == 1;
}

static bool getU8(FILE* f, unsigned char* out)
{
    return fread(out, 1, 1, f) == 1;
}

static bool putU32(FILE* f, std::uint32_t v)
{
    unsigned char bytes[4];
    bytes[0] = static_cast<unsigned char>(v & 0xffu);
    bytes[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
    bytes[2] = static_cast<unsigned char>((v >> 16) & 0xffu);
    bytes[3] = static_cast<unsigned char>((v >> 24) & 0xffu);
    return fwrite(bytes, 4, 1, f) == 1;
}

static bool getU32(FILE* f, std::uint32_t* out)
{
    unsigned char bytes[4];
    if (fread(bytes, 4, 1, f) != 1)
        return false;
    *out = static_cast<std::uint32_t>(bytes[0])
         | (static_cast<std::uint32_t>(bytes[1]) << 8)
         | (static_cast<std::uint32_t>(bytes[2]) << 16)
         | (static_cast<std::uint32_t>(bytes[3]) << 24);
    return true;
}

static bool putI32(FILE* f, int v)
{
    return putU32(f, static_cast<std::uint32_t>(v));
}

static bool getI32(FILE* f, int* out)
{
    std::uint32_t u;
    if (!getU32(f, &u))
        return false;
    *out = static_cast<int>(u);
    return true;
}

/*----------------------------------------------------------------------
 * Window::writeRecord — serialize one window record (§2.2).
 *----------------------------------------------------------------------*/

bool Window::writeRecord(FILE* f, Window* win)
{
    if (!win)
        return false;

    std::uint32_t own_id = win->window_id_;
    std::uint32_t parent_id = win->parent_ ? win->parent_->window_id_ : 0;

    if (!putU32(f, own_id))          return false;
    if (!putU32(f, parent_id))       return false;
    if (!putI32(f, win->cur_y_))      return false;
    if (!putI32(f, win->cur_x_))      return false;
    if (!putI32(f, win->max_y_))      return false;
    if (!putI32(f, win->max_x_))      return false;
    if (!putI32(f, win->beg_y_))      return false;
    if (!putI32(f, win->beg_x_))      return false;
    if (!putI32(f, win->flags_))     return false;
    if (!putU32(f, static_cast<std::uint32_t>(win->attrs_))) return false;
    if (!putU32(f, static_cast<std::uint32_t>(win->bkgd_))) return false;
    if (!putU8(f, static_cast<unsigned char>(win->clear_)))     return false;
    if (!putU8(f, static_cast<unsigned char>(win->leaveit_)))   return false;
    if (!putU8(f, static_cast<unsigned char>(win->scroll_)))    return false;
    if (!putU8(f, static_cast<unsigned char>(win->nodelay_)))   return false;
    if (!putU8(f, static_cast<unsigned char>(win->immed_)))     return false;
    if (!putU8(f, static_cast<unsigned char>(win->sync_)))      return false;
    if (!putU8(f, static_cast<unsigned char>(win->use_keypad_))) return false;
    if (!putI32(f, win->top_marg_))     return false;
    if (!putI32(f, win->bottom_marg_))  return false;
    if (!putI32(f, win->delay_ms_))   return false;
    if (!putI32(f, win->par_x_))      return false;
    if (!putI32(f, win->par_y_))      return false;
    if (!putI32(f, win->pad_.pad_y_))      return false;
    if (!putI32(f, win->pad_.pad_x_))      return false;
    if (!putI32(f, win->pad_.pad_top_))    return false;
    if (!putI32(f, win->pad_.pad_left_))   return false;
    if (!putI32(f, win->pad_.pad_bottom_)) return false;
    if (!putI32(f, win->pad_.pad_right_))  return false;

    /* Line block: only when the window owns its lines. */
    if (!(win->flags_ & (_SUBWIN | _SUBPAD)))
    {
        for (int i = 0; i < win->max_y_; i++)
        {
            for (int j = 0; j < win->max_x_; j++)
            {
                std::uint32_t cell = (win->lines_[i] && win->lines_[i][j])
                    ? static_cast<std::uint32_t>(win->lines_[i][j]) : 0u;
                if (!putU32(f, cell))
                    return false;
            }
        }
    }

    return true;
}

/*----------------------------------------------------------------------
 * Window::readRecord — deserialize one window record (§5.3).
 *----------------------------------------------------------------------*/

Window* Window::readRecord(FILE* f,
                           std::unordered_map<std::uint32_t, Window*>& by_id,
                           std::vector<Window*>& reconstructed)
{
    std::uint32_t own_id, parent_id;
    int cury, curx, maxy, maxx, begy, begx, flags;
    std::uint32_t attrs, bkgd;
    unsigned char clear_b, leaveit_b, scroll_b, nodelay_b;
    unsigned char immed_b, sync_b, use_keypad_b;
    int tmarg, bmarg, delayms, parx, pary;
    int pad_y, pad_x, pad_top, pad_left, pad_bottom, pad_right;

    if (!getU32(f, &own_id))              return nullptr;
    if (!getU32(f, &parent_id))           return nullptr;
    if (!getI32(f, &cury))                return nullptr;
    if (!getI32(f, &curx))                return nullptr;
    if (!getI32(f, &maxy))                return nullptr;
    if (!getI32(f, &maxx))                return nullptr;
    if (!getI32(f, &begy))                return nullptr;
    if (!getI32(f, &begx))                return nullptr;
    if (!getI32(f, &flags))               return nullptr;
    if (!getU32(f, &attrs))               return nullptr;
    if (!getU32(f, &bkgd))                return nullptr;
    if (!getU8(f, &clear_b))              return nullptr;
    if (!getU8(f, &leaveit_b))            return nullptr;
    if (!getU8(f, &scroll_b))             return nullptr;
    if (!getU8(f, &nodelay_b))            return nullptr;
    if (!getU8(f, &immed_b))              return nullptr;
    if (!getU8(f, &sync_b))               return nullptr;
    if (!getU8(f, &use_keypad_b))         return nullptr;
    if (!getI32(f, &tmarg))               return nullptr;
    if (!getI32(f, &bmarg))               return nullptr;
    if (!getI32(f, &delayms))             return nullptr;
    if (!getI32(f, &parx))                return nullptr;
    if (!getI32(f, &pary))                return nullptr;
    if (!getI32(f, &pad_y))               return nullptr;
    if (!getI32(f, &pad_x))               return nullptr;
    if (!getI32(f, &pad_top))             return nullptr;
    if (!getI32(f, &pad_left))            return nullptr;
    if (!getI32(f, &pad_bottom))          return nullptr;
    if (!getI32(f, &pad_right))           return nullptr;

    /* Geometry sanity check (gotcha 17). */
    if (maxy <= 0 || maxy > MAX_GEOMETRY || maxx <= 0 || maxx > MAX_GEOMETRY)
        return nullptr;

    Window* win = Window::makeNew(maxy, maxx, begy, begx);
    if (!win)
        return nullptr;

    win->cur_y_ = cury;
    win->cur_x_ = curx;
    win->flags_ = flags;
    win->attrs_ = static_cast<chtype>(attrs);
    win->bkgd_ = static_cast<chtype>(bkgd);
    win->clear_ = static_cast<bool>(clear_b);
    win->leaveit_ = static_cast<bool>(leaveit_b);
    win->scroll_ = static_cast<bool>(scroll_b);
    win->nodelay_ = static_cast<bool>(nodelay_b);
    win->immed_ = static_cast<bool>(immed_b);
    win->sync_ = static_cast<bool>(sync_b);
    win->use_keypad_ = static_cast<bool>(use_keypad_b);
    win->top_marg_ = tmarg;
    win->bottom_marg_ = bmarg;
    win->delay_ms_ = delayms;
    win->par_x_ = parx;
    win->par_y_ = pary;
    win->pad_.pad_y_ = pad_y;
    win->pad_.pad_x_ = pad_x;
    win->pad_.pad_top_ = pad_top;
    win->pad_.pad_left_ = pad_left;
    win->pad_.pad_bottom_ = pad_bottom;
    win->pad_.pad_right_ = pad_right;

    bool owns_lines = !(flags & (_SUBWIN | _SUBPAD));

    if (owns_lines)
    {
        if (!Window::makeLines(win))
        {
            delete win;
            return nullptr;
        }

        for (int i = 0; i < maxy; i++)
        {
            for (int j = 0; j < maxx; j++)
            {
                std::uint32_t cell;
                if (!getU32(f, &cell))
                {
                    delete win;
                    return nullptr;
                }
                win->lines_[i][j] = static_cast<chtype>(cell);
            }
        }
    }
    else
    {
        /* Subwindow/subpad: resolve parent from the local id map. */
        auto it = by_id.find(parent_id);
        if (it == by_id.end())
        {
            delete win;
            return nullptr;
        }

        Window* parent = it->second;

        /* Bounds-validate before re-sharing lines (gotcha 16). */
        if (pary < 0 || parx < 0 ||
            pary + maxy > parent->max_y_ ||
            parx + maxx > parent->max_x_)
        {
            delete win;
            return nullptr;
        }

        win->parent_ = parent;

        for (int i = 0; i < maxy; i++)
            win->lines_[i] = parent->lines_[pary + i] + parx;
    }

    Window::touchAll(win);

    /* Reconstructed windows get fresh ids from the counter, distinct from
     * the dumped ids (docs/CPP_PLAN5.md §6.4); by_id keeps the dumped ids
     * as keys so parent resolution works within this call. */
    win->window_id_ = Screen::Get().next_window_id_++;
    by_id[own_id] = win;
    reconstructed.push_back(win);

    return win;
}

/*----------------------------------------------------------------------
 * Window::putwin — collect the ancestor chain and write root-first
 * records (§5.2).
 *----------------------------------------------------------------------*/

int Window::PutWin(FILE* filep)
{

    if (!lines_ || !filep)
        return ERR;

    /* Collect the chain: [target, parent, ..., root]. */
    std::vector<Window*> chain;
    for (Window* w = this; w; w = w->parent_)
        chain.push_back(w);

    /* Reverse to root-first: [root, ..., parent, target]. */
    std::vector<Window*> ordered(chain.rbegin(), chain.rend());

    /* Write the header. */
    if (fwrite(QPD_MARKER, 3, 1, filep) != 1)
        return ERR;
    if (!putU8(filep, QDUMPVER))
        return ERR;
    if (!putU32(filep, static_cast<std::uint32_t>(ordered.size())))
        return ERR;

    /* Write each record, root-first. */
    for (size_t i = 0; i < ordered.size(); i++)
    {
        if (!writeRecord(filep, ordered[i]))
            return ERR;
    }

    return OK;
}

/*----------------------------------------------------------------------
 * Window::getwin — read the header, reconstruct top-down with line
 * sharing, return the target (last record). (§5.3)
 *----------------------------------------------------------------------*/

Window* Window::GetWin(FILE* filep)
{

    if (!filep)
        return nullptr;

    /* Read and validate the header. */
    char marker[3];
    unsigned char version;
    std::uint32_t count;

    if (fread(marker, 3, 1, filep) != 1)
        return nullptr;
    if (std::memcmp(marker, QPD_MARKER, 3) != 0)
        return nullptr;
    if (!getU8(filep, &version))
        return nullptr;
    if (version != QDUMPVER)
        return nullptr;
    if (!getU32(filep, &count))
        return nullptr;
    if (count == 0)
        return nullptr;
    if (count > static_cast<std::uint32_t>(MAX_GEOMETRY))
        return nullptr;

    std::vector<Window*> reconstructed;
    std::unordered_map<std::uint32_t, Window*> by_id;

    Window* target = nullptr;

    for (std::uint32_t i = 0; i < count; i++)
    {
        Window* win = readRecord(filep, by_id, reconstructed);
        if (!win)
        {
            /* Error cleanup: free all reconstructed windows. */
            for (Window* w : reconstructed)
                delete w;
            return nullptr;
        }

        target = win;
    }

    return target;
}

/*----------------------------------------------------------------------
 * Screen serialization methods — unchanged, delegate to putwin/getwin.
 *----------------------------------------------------------------------*/

int Screen::ScrDump(const char* filename)
{

    FILE* filep = nullptr;

    if (filename && (filep = fopen(filename, "wb")) != nullptr)
    {
        int result = CursCr().PutWin(filep);
        fclose(filep);
        return result;
    }

    return ERR;
}

int Screen::ScrInit(const char* filename)
{

    (void)filename;

    return OK;
}

int Screen::ScrRestore(const char* filename)
{

    FILE* filep = nullptr;

    if (filename && (filep = fopen(filename, "rb")) != nullptr)
    {
        Window* replacement = Window::GetWin(filep);
        fclose(filep);

        if (replacement)
        {
            int result = Window::Overwrite(replacement, &CursCr());
            delete replacement;
            return result;
        }
    }

    return ERR;
}

int Screen::ScrSet(const char* filename)
{

    return ScrRestore(filename);
}

}}}//qor::ui::qurses
