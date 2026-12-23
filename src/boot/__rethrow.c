/* RAC5 role
 * Symbol: __rethrow
 * Name: __rethrow
 * Kind: recovered
 * Subsystem: Runtime / Exceptions
 * Confidence: high
 * Behavior: Throws the current exception again. It ends the program when no
 *   exception is active or its own stack frame is not described. Otherwise it
 *   records the given exception table entry as the start of the search, finds
 *   the handler up the call stack through func_1E97900, restores the registers
 *   of that frame and jumps to the handler.
 * Evidence: The boot symbol table names this address. The body follows
 *   __throw and differs from it only in the table index that it stores in the
 *   exception context, which func_1E97900 reads as the rethrow case.
 * Scope: SCUS_976.15, BOOT 0x01E97E10, one placement
 */

/* USA boot 0x01E97E10, 484 bytes. */
/* libgcc _eh.o: __rethrow, adapted from the public GNU EE libgcc2.c
 * (gnu-ee-binutils-gcc-1.1, GPL-2.0-or-later with the libgcc linking exception).
 * FIRST_PSEUDO_REGISTER=79 and the EE 64-bit long give the measured 0x2F0
 * frame_state extent. All register-save operations come from the compiler's
 * public unwind builtins, not ad-hoc instruction sequences.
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

struct eh_context
{
  void *handler_label;
  void **dynamic_handler_chain;
  void *info;
  void *table_index;
};

extern void *(*__eh_context_fn)(void);

extern void __terminate(void);
extern void *memcpy(void *, const void *, unsigned int);

extern struct frame_state *__frame_state_for(void *, struct frame_state *);

extern void *func_1E97900(struct eh_context *, void *, frame_state *,
			   frame_state **);

/* We first search for an exception handler, and if we don't find it, we call
   __terminate on the current stack frame so that we may use the debugger to
   walk the stack and understand why no handler was found. If we find one,
   then we unwind the frames down to the one that has the handler and transfer
   control into the handler.  */

/* Throws the current exception again from the given table entry and jumps to its handler. */
void __rethrow(void *index)
{
  struct eh_context *eh = (*__eh_context_fn) ();
  void *pc, *handler;
  frame_state ustruct;
  frame_state *udata = &ustruct;
  frame_state my_ustruct, *my_udata = &my_ustruct;

  /* This is required for C++ semantics.  We must call terminate if we
     try and rethrow an exception, when there is no exception currently
     active.  */
  if (! eh->info)
    __terminate ();

  /* The search starts from this table entry.  */
  eh->table_index = index;

  /* Start at our stack frame.  */
label:
  udata = __frame_state_for (&&label, udata);
  if (! udata)
    __terminate ();

  /* We need to get the value from the CFA register. */
  udata->cfa = __builtin_dwarf_cfa ();

  memcpy (my_udata, udata, sizeof (*udata));

  /* Do any necessary initialization to access arbitrary stack frames.
     On the SPARC, this means flushing the register windows.  */
  __builtin_unwind_init ();

  /* Now reset pc to the right throw point.  */
  pc = __builtin_extract_return_addr (__builtin_return_address (0)) - 1;

  handler = func_1E97900 (eh, pc, my_udata, &udata);

  /* Now go!  */

  __builtin_eh_return ((void *)eh,
		       udata->cfa - my_udata->cfa,
		       handler);

  /* Epilogue:  restore the handler frame's register values and return
     to the stub.  */
}
