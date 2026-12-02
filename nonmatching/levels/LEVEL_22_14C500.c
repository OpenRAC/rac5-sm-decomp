/* Public reference for find_fde and its notice:
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/frame.c
 */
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

/* Placement of the frame lookup reconstructed in FRONTEND_025ED0.c.
 * USA LEVEL_22.REL entry 0x14C500.
 * The accepted FRONTEND lookup also uses sdk991111 with the GNU assembler.
 * That route reproduces all 228 bytes here. Review local list-head and frame
 * initialization bindings along with the accepted FRONTEND placement.
 * The RAC5 control adapts OpenRAC/rac2-decomp src/core/001232F0.c from
 * GCC frame.c. This copy substitutes the frame-list and callee addresses.
 */
/* libgcc.a frame.o: find_fde, from the gcc/frame.c of gnu-ee-binutils-gcc-1.1
   with gthr-single.h's object mutex (GPL-2.0-or-later with the libgcc linking
   exception). The inline __gthread_mutex_lock/unlock calls return 0 and leave
   no code, but the unlock's inline body ends a block between the object walk
   and the ob == 0 test. */

struct dwarf_fde {
    unsigned int length;
    int CIE_delta;
    void *pc_begin;
    unsigned int pc_range;
};

typedef struct dwarf_fde fde;

struct object {
    void *pc_begin;
    void *pc_end;
    struct dwarf_fde *fde_begin;
    struct dwarf_fde **fde_array;
    unsigned int count;
    struct object *next;
};

typedef int __gthread_mutex_t;

static __inline__ int __gthread_mutex_lock(__gthread_mutex_t *mutex __attribute__ ((__unused__))) {
    return 0;
}

static __inline__ int __gthread_mutex_unlock(__gthread_mutex_t *mutex __attribute__ ((__unused__))) {
    return 0;
}

static __gthread_mutex_t object_mutex = 0;

extern struct object *D_002E88D0;
extern void func_14C3C0(struct object *);

fde *func_14C500(void *pc) {
    struct object *ob;
    unsigned int lo, hi;

    __gthread_mutex_lock(&object_mutex);

    for (ob = D_002E88D0; ob; ob = ob->next) {
        if (ob->pc_begin == 0)
            func_14C3C0(ob);
        if (pc >= ob->pc_begin && pc < ob->pc_end)
            break;
    }

    __gthread_mutex_unlock(&object_mutex);

    if (ob == 0)
        return 0;

    /* Standard binary search algorithm.  */
    for (lo = 0, hi = ob->count; lo < hi;) {
        unsigned int i = (lo + hi) / 2;
        fde *f = ob->fde_array[i];

        if (pc < f->pc_begin)
            hi = i;
        else if (pc >= f->pc_begin + f->pc_range)
            lo = i + 1;
        else
            return f;
    }

    return 0;
}
