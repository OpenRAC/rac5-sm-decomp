/* USA LEVEL_06.REL copy of the accepted LEVEL_15.REL source src/levels/15_giant_clank_metalis/LEVEL_15_140EF0.c
   (LEVEL_15.REL 0x140EF0), placed at 0x1DB140..+484. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* USA LEVEL_15/LEVEL_21:0x140EF0 (484 bytes), __rethrow.
 * Placement adaptation of the accepted frontend __rethrow.c.
 */
/* libgcc _eh.o: func_140EF0, adapted from the public GNU EE libgcc2.c
 * (gnu-ee-binutils-gcc-1.1, GPL-2.0-or-later with the libgcc linking exception).
 * The sibling retained __throw establishes the same two frame_state objects;
 * this variant also records the supplied exception-table index.
 * FIRST_PSEUDO_REGISTER=79 and the EE 64-bit long give the measured 0x2F0
 * frame_state extent. All register-save operations come from the compiler's
 * public unwind builtins, not ad-hoc instruction sequences.
 */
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
typedef char FrameStateExtent[sizeof(frame_state) == 0x2F0 ? 1 : -1];

struct eh_context
{
  void *handler_label;
  void **dynamic_handler_chain;
  void *info;
  void *table_index;
};

extern char *(*D_001F88A0)(void);

extern void func_1DA3C8(void);
extern void *memcpy(void *, const void *, unsigned int);

extern struct frame_state *func_1DC6B8(void *, struct frame_state *);

extern void *func_1DAC30(struct eh_context *, void *, frame_state *,
			   frame_state **);

/* We first search for an exception handler, and if we don't find it, we call
   __terminate on the current stack frame so that we may use the debugger to
   walk the stack and understand why no handler was found. If we find one,
   then we unwind the frames down to the one that has the handler and transfer
   control into the handler.  */

void func_140EF0(void *index)
{
  struct eh_context *eh = (struct eh_context *)(*D_001F88A0) ();
  void *pc, *handler;
  frame_state ustruct;
  frame_state *udata = &ustruct;
  frame_state my_ustruct, *my_udata = &my_ustruct;

  /* This is required for C++ semantics.  We must call terminate if we
     try and rethrow an exception, when there is no exception currently
     active.  */
  if (! eh->info)
    func_1DA3C8 ();

  eh->table_index = index;

  /* Start at our stack frame.  */
label:
  udata = func_1DC6B8 (&&label, udata);
  if (! udata)
    func_1DA3C8 ();

  /* We need to get the value from the CFA register. */
  udata->cfa = __builtin_dwarf_cfa ();

  memcpy (my_udata, udata, sizeof (*udata));

  /* Do any necessary initialization to access arbitrary stack frames.
     On the SPARC, this means flushing the register windows.  */
  __builtin_unwind_init ();

  /* Now reset pc to the right throw point.  */
  pc = __builtin_extract_return_addr (__builtin_return_address (0)) - 1;

  handler = func_1DAC30 (eh, pc, my_udata, &udata);

  /* Now go!  */

  __builtin_eh_return ((void *)eh,
		       udata->cfa - my_udata->cfa,
		       handler);

  /* Epilogue:  restore the handler frame's register values and return
     to the stub.  */
}

/* Public source: gnu-ee-binutils-gcc-1.1, gcc/libgcc2.c (_eh).
 * Archive: https://web.archive.org/web/20060518234647id_/http://ps2dev.sourceforge.net:80/downloads/ee/gnu-ee-binutils-gcc-1.1.tar.gz
 * SHA-256: 1f518043e252d6eda726386971d52eda26541ab936ea73a9783d73712b595f92
 * This copy adapts the accepted frontend routine to Metalis addresses.
 */
/* Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.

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
