/* USA boot DWARF2 frame-state lookup at 0x01E99388.
 *
 * Adapted from GCC 2.95.3 gcc/frame.c and gcc/frame.h at
 * https://github.com/gcc-mirror/gcc/tree/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc
 * The local declarations model the measured EE layout and bind the original
 * static helpers to their boot addresses. The CIE length is read as a word,
 * and the ULEB128 augmentation length uses the decoder's unsigned result type.
 *
 * The isolated sdk991111 -O2 -G0 link with the pinned GNU assembler
 * reproduces the complete 472-byte body. First difference is absent.
 * Complete boot qualification and the shared unwind declarations need review.
 */

/* Subroutines needed for unwinding stack frames for exception handling.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1997, 1998, 2000 Free Software Foundation, Inc.
   Contributed by Jason Merrill <jason@cygnus.com>.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

/* Header file for unwinding stack frames for exception handling.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1997, 1998 Free Software Foundation, Inc.
   Contributed by Jason Merrill <jason@cygnus.com>.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

struct BootFrameState {
    void *cfa;
    void *exception_table;
    long cfa_offset;
    long argument_size;
    long register_value[80];
    unsigned short cfa_register;
    unsigned short return_column;
    char saved_register[80];
};

struct BootFrameWalk {
    struct BootFrameState frame;
    struct BootFrameWalk *saved;
};

struct BootFrameEntry {
    unsigned int length;
    int cie_distance;
    void *first_pc;
    unsigned int pc_range;
};

struct BootCieInfo {
    const char *augmentation;
    void *exception_table;
    unsigned int code_alignment;
    int data_alignment;
    unsigned int return_column;
};

typedef char BootFrameState_size[sizeof(struct BootFrameState) == 0x2F0 ? 1 : -1];
typedef char BootFrameWalk_size[sizeof(struct BootFrameWalk) == 0x2F8 ? 1 : -1];
typedef char BootFrameEntry_size[sizeof(struct BootFrameEntry) == 0x10 ? 1 : -1];

extern const struct BootFrameEntry *func_01E98D60(void *pc);
extern const unsigned char *func_01E98E48(const struct BootFrameEntry *entry,
                                          struct BootCieInfo *info);
extern const unsigned char *func_01E98F50(const unsigned char *cursor,
                                          struct BootFrameWalk *walk,
                                          struct BootCieInfo *info, void **pc);
extern const unsigned char *func_01E98750(const unsigned char *cursor,
                                          unsigned int *value);
extern void *memset(void *address, int value, unsigned int bytes);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);

struct BootFrameState *__frame_state_for(void *target, struct BootFrameState *output)
{
    const struct BootFrameEntry *entry;
    const unsigned char *cursor;
    const unsigned char *limit;
    const unsigned char *cie;
    struct BootCieInfo info;
    struct BootFrameWalk walk;
    void *location;

    entry = func_01E98D60(target);
    if (entry == 0)
        return 0;

    cursor = func_01E98E48(entry, &info);
    if (cursor == 0)
        return 0;

    memset(&walk, 0, sizeof(walk));
    walk.frame.return_column = info.return_column;
    walk.frame.exception_table = info.exception_table;

    cie = (const unsigned char *)&entry->cie_distance - entry->cie_distance;
    limit = cie + *(const unsigned int *)cie + sizeof(entry->length);
    while (cursor < limit)
        cursor = func_01E98F50(cursor, &walk, &info, 0);

    cursor = (const unsigned char *)(entry + 1);
    if (*info.augmentation == 'z') {
        unsigned int skip;
        cursor = func_01E98750(cursor, &skip);
        cursor += skip;
    }

    limit = (const unsigned char *)entry + entry->length + sizeof(entry->length);
    location = entry->first_pc;
    while (cursor < limit && location <= target)
        cursor = func_01E98F50(cursor, &walk, &info, &location);

    memcpy(output, &walk.frame, sizeof(walk.frame));
    return output;
}
