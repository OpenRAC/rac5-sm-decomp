/* USA LEVEL_01.REL:0x1ED148, 228-byte body.
 * Isolated sdk991111 / gnu-ee-trial, -O2 -G0.
 * 228 of 228 bytes exact. Adapted from accepted FRONTEND:0x025ED0 C with
 * the local holder and initialization addresses.
 * Reopen: Verify the remaining object list and frame initializer bindings
 * before extending the accepted source.
 */
/* LEVEL_01:0x1ED148 -- finds the exception frame record that covers a code address. Ported from OpenRAC/rac2-decomp src/core/001232F0.c (find_fde) through the accepted FRONTEND:0x025ED0 form. */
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

extern struct object *D_00398F50;
extern void func_1ED008(struct object *);

fde *func_1ED148(void *pc) {
    struct object *ob;
    unsigned int lo, hi;

    __gthread_mutex_lock(&object_mutex);

    for (ob = D_00398F50; ob; ob = ob->next) {
        if (ob->pc_begin == 0)
            func_1ED008(ob);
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

/* Port of GNU CC find_fde and the single-threaded mutex stubs.
 * frame.c copyright (C) 1997, 1998, 2000 Free Software Foundation, Inc.
 * Contributed by Jason Merrill <jason@cygnus.com>.
 * gthr-single.h copyright (C) 1997 Free Software Foundation, Inc.
 * Upstream files at GCC release commit 7f236610e99c7a11fb18f056b6446b3c7c40979c:
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/frame.c
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/gthr-single.h
 * Local types replace the upstream headers. The list and initialization call
 * use the USA module's symbols. The original thread stubs are inlined.
 *
 * GNU CC is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 * GNU CC is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU CC; see the file COPYING. If not, write to
 * the Free Software Foundation, 59 Temple Place - Suite 330,
 * Boston, MA 02111-1307, USA.
 *
 * As a special exception, if you link this library with other files,
 * some of which are compiled with GCC, to produce an executable,
 * this library does not by itself cause the resulting executable
 * to be covered by the GNU General Public License.
 * This exception does not however invalidate any other reasons why
 * the executable file might be covered by the GNU General Public License.
 */
