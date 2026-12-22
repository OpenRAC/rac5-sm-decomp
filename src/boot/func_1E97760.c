/* RAC5 role
 * Symbol: func_1E97760
 * Name: GetSavedRegisterAddress
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Returns the address where a register is saved in an unwind context.
 *   Follows entries that name another register, then adds the saved offset to
 *   the frame address. Aborts when the register is not saved.
 * Evidence: func_1E977E8, func_1E97868 and func_1E97900 call this body. The
 *   saved array holds 1 for a stack offset and 2 for another register.
 * Scope: SCUS_976.15, BOOT 0x01E97760, one placement
 */

/* USA boot 0x01E97760, 136 bytes. get_reg_addr of the public GCC gcc/libgcc2.c
 * (L_eh), adapted from the accepted src/levels/shared/FRONTEND_0248D0.c with
 * the boot call target. This target has no register windows, so in_reg_window
 * returns 0.
 */
/* More subroutines needed by GCC output code on some machines.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1989, 92-98, 1999 free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

typedef int word_type __attribute__ ((mode (__word__)));

#define FIRST_PSEUDO_REGISTER 79

typedef struct frame_state
{
  void *cfa;
  void *eh_ptr;
  long cfa_offset;
  long args_size;
  long reg_or_offset[FIRST_PSEUDO_REGISTER+1];
  unsigned short cfa_reg;
  unsigned short retaddr_column;
  char saved[FIRST_PSEUDO_REGISTER+1];
} frame_state;

#define REG_SAVED_OFFSET 1
#define REG_SAVED_REG 2
#define NULL ((void *) 0)
extern void abort (void);

static inline int in_reg_window (int reg, frame_state *udata) { return 0; }

/* Get the address of register REG as saved in UDATA, where SUB_UDATA is a
   frame called by UDATA or 0.  */

word_type * func_1E97760 (unsigned reg, frame_state *udata, frame_state *sub_udata)
{
  while (udata->saved[reg] == REG_SAVED_REG)
    {
      reg = udata->reg_or_offset[reg];
      if (in_reg_window (reg, udata))
	{
          udata = sub_udata;
	  sub_udata = NULL;
	}
    }
  if (udata->saved[reg] == REG_SAVED_OFFSET)
    return (word_type *)(udata->cfa + udata->reg_or_offset[reg]);
  else
    abort ();
}
