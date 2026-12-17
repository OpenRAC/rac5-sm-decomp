/* RAC5 role
 * Symbol: func_01E98C20
 * Name: InitializeFrameIndex
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Counts frame entries in one stream or a list of streams and builds an
 *   address-sorted index with its covered code range.
 * Evidence: func_01E98B50 supplies the count. The collector updates pc_begin and
 *   pc_end and func_01E988E8 returns the sorted array.
 * Scope: SCUS_976.15, BOOT 0x01E98C20, one provisional placement
 */

/* Isolated SN link at the USA BOOT address reproduces all 316 bytes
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

/* USA BOOT 0x01E98C20. Adapted from GCC 2.95.3 gcc/frame.c, frame_init
 * (GPL-2.0-or-later with the libgcc linking exception; public upstream
 * gcc-mirror commit 7f236610e99c7a11fb18f056b6446b3c7c40979c), the same
 * upstream the retained end_fde_sort adaptation cites. count_fdes, add_fdes
 * and end_fde_sort are separate boot definitions at 0x01E98B50, 0x01E98B98
 * and 0x01E988E8. Provisional, no matching credit.  */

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

typedef struct fde_accumulator
{
  fde_vector linear;
  fde_vector erratic;
} fde_accumulator;

struct object
{
  void *pc_begin;
  void *pc_end;
  fde *fde_begin;
  fde **fde_array;
  size_t count;
  struct object *next;
};

extern void *malloc (unsigned int);
extern size_t func_01E98B50 (fde *);
extern void func_01E98B98 (fde *, fde_accumulator *, void **, void **);
extern fde **func_01E988E8 (fde_accumulator *, size_t);

static inline void
start_fde_sort (fde_accumulator *accu, size_t count)
{
  accu->linear.array = (fde **) malloc (sizeof (fde *) * count);
  accu->erratic.array = (fde **) malloc (sizeof (fde *) * count);
  accu->linear.count = 0;
  accu->erratic.count = 0;
}

/* Set up a sorted array of pointers to FDEs for a loaded object.  We
   count up the entries before allocating the array because it's likely to
   be faster.  */

void
func_01E98C20 (struct object* ob)
{
  size_t count;
  fde_accumulator accu;
  void *pc_begin, *pc_end;

  if (ob->fde_array)
    {
      fde **p = ob->fde_array;
      for (count = 0; *p; ++p)
	count += func_01E98B50 (*p);
    }
  else
    count = func_01E98B50 (ob->fde_begin);

  ob->count = count;

  start_fde_sort (&accu, count);
  pc_begin = (void*)(uaddr)-1;
  pc_end = 0;

  if (ob->fde_array)
    {
      fde **p = ob->fde_array;
      for (; *p; ++p)
	func_01E98B98 (*p, &accu, &pc_begin, &pc_end);
    }
  else
    func_01E98B98 (ob->fde_begin, &accu, &pc_begin, &pc_end);

  ob->fde_array = func_01E988E8 (&accu, count);
  ob->pc_begin = pc_begin;
  ob->pc_end = pc_end;
}
