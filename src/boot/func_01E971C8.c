/* RAC5 role
 * Symbol: func_01E971C8
 * Name: eh_context_static
 * Kind: descriptive
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Returns the one static exception context of the program. The
 *   first call clears it and points its dynamic handler chain at the static
 *   first link.
 * Evidence: func_01E971A0 installs this function in __eh_context_fn. The
 *   flag D_01FD35C0 guards the first call. The body is that of
 *   eh_context_static in the public GCC runtime.
 * Scope: SCUS_976.15, BOOT 0x01E971C8, one placement
 */

/* USA boot 0x01E971C8, 104 bytes. It follows eh_context_static in
 * gcc/libgcc2.c of GCC 2.95.3 (public gcc-mirror commit
 * 7f236610e99c7a11fb18f056b6446b3c7c40979c), GPL-2.0-or-later with the libgcc
 * linking exception.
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
struct EhContext {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
};

extern struct EhContext D_01FD35B0;
extern int D_01FD35C0;
extern void *D_01FD35C8[2];
extern void *memset(void *destination, int value, unsigned int size);

struct EhContext *func_01E971C8(void)
{
    if (!D_01FD35C0) {
        D_01FD35C0 = 1;
        memset(&D_01FD35B0, 0, sizeof(D_01FD35B0));
        D_01FD35B0.dynamic_handler_chain = D_01FD35C8;
    }
    return &D_01FD35B0;
}
