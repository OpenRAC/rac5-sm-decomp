/* RAC5 role
 * Symbol: func_01E970F8
 * Name: new_eh_context
 * Kind: descriptive
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Allocates a 24 byte exception context, clears it and points its
 *   dynamic handler chain at its own first link. Ends the program when no
 *   memory is left. Returns the context.
 * Evidence: It lies between __empty and __get_eh_context in the exception
 *   runtime of libgcc and calls malloc, __terminate and memset. The body is
 *   that of new_eh_context in the public GCC runtime.
 * Scope: SCUS_976.15, BOOT 0x01E970F8, one placement
 */

/* USA boot 0x01E970F8, 84 bytes. It follows new_eh_context in gcc/libgcc2.c
 * of GCC 2.95.3 (public gcc-mirror commit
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
    void *top_elt[2];
};

extern void *malloc(unsigned int size);
extern void *memset(void *destination, int value, unsigned int size);
extern void __terminate(void);

struct EhContext *func_01E970F8(void)
{
    struct EhContext *context = malloc(sizeof(*context));

    if (!context)
        __terminate();
    memset(context, 0, sizeof(*context));
    context->dynamic_handler_chain = context->top_elt;
    return context;
}
