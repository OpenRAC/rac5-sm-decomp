/* RAC5 role
 * Symbol: func_1E977E8
 * Name: CopySavedRegister
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Copies a saved register from one unwind context to another and
 *   returns the copy result. The register number selects a width of 16, 4 or 8
 *   bytes.
 * Evidence: func_1E97760 resolves both addresses. The thresholds at 31 and 64
 *   select the length passed to memcpy.
 * Scope: SCUS_976.15, BOOT 0x01E977E8, one placement
 */

/* USA boot 0x01E977E8, 124 bytes. copy_reg of the public GCC gcc/libgcc2.c
 * (L_eh), adapted from the accepted LEVEL_01_1EBBD0.c with the boot call
 * targets.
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

extern void *func_1E97760(int, void *, int);
extern void *memcpy(void *, const void *, unsigned int);

void *func_1E977E8(int mode, void *first, void *second)
{
    void *source = func_1E97760(mode, first, 0);
    void *target = func_1E97760(mode, second, 0);
    int length;
    if (mode >= 31) {
        if (mode < 64) length = 4;
        else length = 8;
    } else length = 16;
    return memcpy(target, source, length);
}
