/* RAC5 role
 * Symbol: func_01E99560
 * Name: SplitOutOfOrderFrameEntries
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Moves out-of-order frame entries into a separate vector and compacts
 *   the remaining sorted entries in place.
 * Evidence: The previous_max chain tracks earlier entries. The final pass skips
 *   cleared pointers and updates the linear count.
 * Scope: SCUS_976.15, BOOT 0x01E99560, one provisional placement
 */

/* Isolated SN link at the USA BOOT address reproduces all 372 bytes
 * with sdk991111 -O2 -G0 and the GNU assembler. No credit claimed. */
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

/* USA BOOT 0x01E99560. Adapted from GCC 2.95.3 gcc/frame.c, fde_split
 * (GPL-2.0-or-later with the libgcc linking exception; public upstream
 * gcc-mirror commit 7f236610e99c7a11fb18f056b6446b3c7c40979c), the same
 * upstream the retained end_fde_sort adaptation cites. Provisional, no matching credit.  */

#define NULL ((void *) 0)

typedef unsigned int size_t;

typedef          int  sword __attribute__ ((mode (SI)));
typedef unsigned int  uword __attribute__ ((mode (SI)));
typedef unsigned int  uaddr __attribute__ ((mode (pointer)));
typedef          int  saddr __attribute__ ((mode (pointer)));

struct dwarf_fde {
  uword length;
  sword CIE_delta;
  void* pc_begin;
  uaddr pc_range;
} __attribute__ ((packed, aligned (__alignof__ (void *))));

typedef struct dwarf_fde fde;

typedef struct fde_vector
{
  fde **array;
  size_t count;
} fde_vector;

/* Ordering function for FDEs.  Functions can't overlap, so we just compare
   their starting addresses.  */
static inline saddr
fde_compare (fde *x, fde *y)
{
  return (saddr)x->pc_begin - (saddr)y->pc_begin;
}

/* Split LINEAR into a linear sequence with low values and an erratic
   sequence with high values, put the linear one (of longest possible
   length) into LINEAR and the erratic one into ERRATIC. This is O(N).  */
void func_01E99560 (fde_vector *linear, fde_vector *erratic)
{
  size_t count = linear->count;
  size_t linear_max = (size_t) -1;
  size_t previous_max[count];
  size_t i, j;

  for (i = 0; i < count; i++)
    {
      for (j = linear_max;
           j != (size_t) -1
           && fde_compare (linear->array[i], linear->array[j]) < 0;
           j = previous_max[j])
        {
          erratic->array[erratic->count++] = linear->array[j];
          linear->array[j] = (fde *) NULL;
        }
      previous_max[i] = j;
      linear_max = i;
    }

  for (i = 0, j = 0; i < count; i++)
    if (linear->array[i] != (fde *) NULL)
      linear->array[j++] = linear->array[i];
  linear->count = j;
}
