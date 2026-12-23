/* RAC5 role
 * Symbol: __sjpopnthrow
 * Name: __sjpopnthrow
 * Kind: recovered
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Removes the innermost dynamic exception handler after running
 *   its pending cleanups, then throws the active exception again. It never
 *   returns.
 * Evidence: The boot symbol table names this address. The body walks the
 *   cleanup list of the handler from __eh_context_fn, unlinks the handler and
 *   ends in a call to __sjthrow, which never returns. The body follows the GCC
 *   runtime function of the same name.
 * Scope: SCUS_976.15, BOOT 0x01E973D0, one placement
 */

/* USA boot 0x01E973D0, 280 bytes. It follows __sjpopnthrow in gcc/libgcc2.c
 * of GCC 2.95.3 (public gcc-mirror commit
 * 7f236610e99c7a11fb18f056b6446b3c7c40979c), GPL-2.0-or-later with the libgcc
 * linking exception.
 */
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
typedef struct eh_context {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
} eh_context;

extern void *(*__eh_context_fn)(void);
extern void __terminate(void);
extern void __sjthrow(void) __attribute__((noreturn));

void __sjpopnthrow(void) {
    eh_context *eh = (*__eh_context_fn)();
    void ***dhc = &eh->dynamic_handler_chain;
    void (*func)(void *, int);
    void *arg;
    void ***cleanup;

    cleanup = (void ***)&(*dhc)[1];

    if (cleanup[0]) {
        double store[200];
        void **buf = (void **)store;
        buf[1] = 0;
        buf[0] = (*dhc);

        if (!__builtin_setjmp(&buf[2])) {
            *dhc = buf;
            while (cleanup[0]) {
                func = (void (*)(void *, int))cleanup[0][1];
                arg = (void *)cleanup[0][2];

                cleanup[0] = (void **)cleanup[0][0];

                (*func)(arg, 2);
            }
            *dhc = buf[0];
        } else {
            __terminate();
        }
    }

    *dhc = (void **)(*dhc)[0];

    __sjthrow();
}
