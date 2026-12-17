/* RAC5 role
 * Symbol: func_01E98B50
 * Name: CountLiveFrameEntries
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Counts frame records with a code address, skipping common information
 *   records and discarded entries until the zero-length terminator.
 * Evidence: The scan advances by record length and skips zero CIE_delta or
 *   pc_begin. The initializer uses the count for allocation.
 * Scope: SCUS_976.15, BOOT 0x01E98B50, one provisional placement
 */

/* Isolated SN link at the USA BOOT address reproduces all 72 bytes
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

/* USA BOOT 0x01E98B50 (entry; one end_fde_sort alignment word precedes at
 * 0x01E98B4C). Adapted from GCC 2.95.3 gcc/frame.c, count_fdes
 * (GPL-2.0-or-later with the libgcc linking exception; public upstream
 * gcc-mirror commit 7f236610e99c7a11fb18f056b6446b3c7c40979c), the same
 * upstream the retained end_fde_sort adaptation cites. Provisional, no
 * matching credit.  */

typedef unsigned int size_t;

typedef          int  sword __attribute__ ((mode (SI)));
typedef unsigned int  uword __attribute__ ((mode (SI)));
typedef unsigned int  uaddr __attribute__ ((mode (pointer)));

struct dwarf_fde {
  uword length;
  sword CIE_delta;
  void* pc_begin;
  uaddr pc_range;
} __attribute__ ((packed, aligned (__alignof__ (void *))));

typedef struct dwarf_fde fde;

/* Return the address of the FDE after P.  */
static inline fde *
next_fde (fde *p)
{
  return (fde *)(((char *)p) + p->length + sizeof (p->length));
}

size_t
func_01E98B50 (fde *this_fde)
{
  size_t count;

  for (count = 0; this_fde->length != 0; this_fde = next_fde (this_fde))
    {
      /* Skip CIEs and linked once FDE entries.  */
      if (this_fde->CIE_delta == 0 || this_fde->pc_begin == 0)
	continue;

      ++count;
    }

  return count;
}
