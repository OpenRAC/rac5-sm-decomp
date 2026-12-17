/* RAC5 role
 * Symbol: func_1E97540
 * Name: FindInnermostLegacyHandler
 * Kind: descriptive
 * Subsystem: Runtime / Exceptions
 * Confidence: high
 * Behavior: Finds the innermost legacy exception region containing the supplied
 *   code address. Returns its handler or null when none applies.
 * Evidence: A candidate replaces the previous match only when both of its bounds
 *   lie inside that match.
 * Scope: SCUS_976.15, BOOT 0x01E97540, one provisional placement
 */

/* Isolated SN link at the USA BOOT address reproduces all 216 bytes
 * with sdk991111 -O2 -G0 and the GNU assembler. No credit claimed. */
/* More subroutines needed by GCC output code on some machines.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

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

/* USA BOOT 0x01E97540. Adapted from OpenRAC/rac2-decomp
 * src/core/00120810.c and GCC 2.95.3 gcc/libgcc2.c (old_find_exception_handler).
 * Expose the local search helper under the name used by the BOOT caller.
 * Keep the original table layout and handler selection order. */
typedef struct
{
  void *start_region;
  void *end_region;
  void *exception_handler;
} old_exception_table;

/* Looks up the exception handler for a code address in an old-style table. */
void *func_1E97540(void *pc, old_exception_table *table) {
    if (table) {
        int pos;
        int best = -1;

        /* We can't do a binary search because the table isn't guaranteed
           to be sorted from function to function.  */
        for (pos = 0; table[pos].start_region != (void *)-1; ++pos) {
            if (table[pos].start_region <= pc && table[pos].end_region > pc) {
                /* This can apply.  Make sure it is at least as small as
                   the previous best.  */
                if (best == -1 ||
                    (table[pos].end_region <= table[best].end_region &&
                     table[pos].start_region >= table[best].start_region))
                    best = pos;
            }
            /* But it is sorted by starting PC within a function.  */
            else if (best >= 0 && table[pos].start_region > pc)
                break;
        }
        if (best != -1)
            return table[best].exception_handler;
    }

    return (void *)0;
}
