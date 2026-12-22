/* RAC5 role
 * Symbol: __frame_state_for
 * Name: __frame_state_for
 * Kind: recovered
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Computes the saved-register state of the function that contains a
 *   code address. Runs the unwind instructions of its common record and then
 *   those of its own record up to the address. Copies the state to the
 *   caller's record and returns it, or null when the address has no frame
 *   data.
 * Evidence: The boot symbol table names this address. func_01E98D60 finds the
 *   record, func_01E98E48 reads the common part and func_01E98F50 executes one
 *   instruction.
 * Scope: SCUS_976.15, BOOT 0x01E99388, one placement
 */

/* USA boot 0x01E99388, 472 bytes. Adapted from __frame_state_for in
 * gcc/frame.c of GCC 2.95.3 (public gcc-mirror commit
 * 7f236610e99c7a11fb18f056b6446b3c7c40979c), GPL-2.0-or-later with the libgcc
 * linking exception. The static helpers of the same file are separate boot
 * bodies.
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

#define FIRST_PSEUDO_REGISTER 79

struct frame_state
{
  void *cfa;
  void *eh_ptr;
  long cfa_offset;
  long args_size;
  long reg_or_offset[FIRST_PSEUDO_REGISTER + 1];
  unsigned short cfa_reg;
  unsigned short retaddr_column;
  char saved[FIRST_PSEUDO_REGISTER + 1];
};

struct frame_state_internal
{
  struct frame_state s;
  struct frame_state_internal *saved_state;
};

typedef struct dwarf_fde fde;

struct dwarf_cie
{
  unsigned int length;
  int CIE_id;
  unsigned char version;
  char augmentation[0];
} __attribute__ ((packed, aligned (__alignof__ (void *))));

struct dwarf_fde
{
  unsigned int length;
  int CIE_delta;
  void *pc_begin;
  unsigned int pc_range;
} __attribute__ ((packed, aligned (__alignof__ (void *))));

struct cie_info
{
  char *augmentation;
  void *eh_ptr;
  int code_align;
  int data_align;
  unsigned ra_regno;
};

extern fde *func_01E98D60 (void *pc_target);
extern void *func_01E98E48 (fde *f, struct cie_info *c);
extern void *func_01E98F50 (void *p, struct frame_state_internal *state,
			       struct cie_info *info, void **pc);
extern void *func_0258C0 (unsigned char *buf, unsigned *r);
extern void *memset (void *, int, unsigned int);
extern void *memcpy (void *, const void *, unsigned int);

static inline struct dwarf_cie *
get_cie (fde *f)
{
  return ((void *)&f->CIE_delta) - f->CIE_delta;
}

static inline fde *
next_fde (fde *p)
{
  return (fde *)(((char *)p) + p->length + sizeof (p->length));
}

struct frame_state *
__frame_state_for (void *pc_target, struct frame_state *state_in)
{
  fde *f;
  void *insn, *end, *pc;
  struct cie_info info;
  struct frame_state_internal state;

  f = func_01E98D60 (pc_target);
  if (f == 0)
    return 0;

  insn = func_01E98E48 (f, &info);
  if (insn == 0)
    return 0;

  memset (&state, 0, sizeof (state));
  state.s.retaddr_column = info.ra_regno;
  state.s.eh_ptr = info.eh_ptr;

  /* First decode all the insns in the CIE.  */
  end = next_fde ((fde *) get_cie (f));
  while (insn < end)
    insn = func_01E98F50 (insn, &state, &info, 0);

  insn = ((fde *)f) + 1;

  if (info.augmentation[0] == 'z')
    {
      int i;
      insn = func_0258C0 (insn, &i);
      insn += i;
    }

  /* Then the insns in the FDE up to our target PC.  */
  end = next_fde (f);
  pc = f->pc_begin;
  while (insn < end && pc <= pc_target)
    insn = func_01E98F50 (insn, &state, &info, &pc);

  memcpy (state_in, &state.s, sizeof (state.s));
  return state_in;
}
