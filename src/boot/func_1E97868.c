/* RAC5 role
 * Symbol: func_1E97868
 * Name: StepToCallerFrame
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Loads the unwind state for a code address and computes its frame
 *   address from the state of the called frame: the saved base register when
 *   there is one, otherwise the called frame's own address, plus the frame
 *   offset. Returns null when the address has no frame data.
 * Evidence: __frame_state_for fills the state and func_1E97760 finds the saved
 *   base register. func_1E97900 calls this body for every frame it passes.
 * Scope: SCUS_976.15, BOOT 0x01E97868, one placement
 */

/* USA boot 0x01E97868, 140 bytes. next_stack_level of the public GCC
 * gcc/libgcc2.c (L_eh), adapted from the accepted LEVEL_01_1EBC50.c with the
 * boot call targets.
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

extern void *__frame_state_for(void *, void *);
extern long long *func_1E97760(unsigned short, void *, int);

typedef struct Input {
    int initial;
    char pad_04[0x298];
    char status[1];
} Input;

void *func_1E97868(void *context, Input *input, void *key)
{
    char *entry = __frame_state_for(context, key);
    unsigned short index;

    if (entry == 0)
        return 0;

    index = *(unsigned short *)(entry + 0x298);
    if (input->status[index] != 0) {
        long long saved_register = *func_1E97760(index, input, 0);
        *(int *)entry = (int)saved_register;
    } else
        *(int *)entry = input->initial;
    *(int *)entry += *(int *)(entry + 8);
    return entry;
}
