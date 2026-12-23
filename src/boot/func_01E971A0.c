/* RAC5 role
 * Symbol: func_01E971A0
 * Name: eh_context_initialize
 * Kind: descriptive
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Makes func_01E971C8 the current reader of the exception context
 *   and returns the context that this reader gives. Later calls through
 *   __eh_context_fn go to the reader directly.
 * Evidence: __get_eh_context calls through __eh_context_fn, whose first
 *   value is this function. The program has no thread support here, so the
 *   static context is always chosen. The body is that of eh_context_initialize
 *   in the public GCC runtime.
 * Scope: SCUS_976.15, BOOT 0x01E971A0, one placement
 */

/* USA boot 0x01E971A0, 40 bytes. It follows eh_context_initialize in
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
extern void *(*__eh_context_fn)(void);
extern void *func_01E971C8(void);

void *func_01E971A0(void)
{
    __eh_context_fn = func_01E971C8;
    return __eh_context_fn();
}
