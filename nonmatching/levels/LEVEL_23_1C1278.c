/* USA LEVEL_23.REL at 0x1C1278. Observed body 472 bytes.
 * GCC class RTTI cast helper reached through a packed virtual table slot.
 * The sdk991111 GNU EE route with -O2 -G0 changes the prologue and loop.
 * Reopen with a measured C++ route or live-range evidence for the
 * stack-backed base index and adjusted dispatch operands.
 * Isolated link 456/472 bytes, first difference at +0x4.
 */
/* C adaptation of GNU CC's __class_type_info::dcast in gcc/cp/tinfo.cc.
 * Upstream https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 * Expresses the observed vtable this-adjustment and the packed base record
 * explicitly for the target ABI.
 */

/* Copyright (C) 1994, 1996, 1998 Free Software Foundation
 *
 * This file is part of GNU CC.
 *
 * GNU CC is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * GNU CC is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU CC; see the file COPYING.  If not, write to
 * the Free Software Foundation, 59 Temple Place - Suite 330,
 * Boston, MA 02111-1307, USA.
 * As a special exception, if you link this library with other files,
 * some of which are compiled with GCC, to produce an executable,
 * this library does not by itself cause the resulting executable
 * to be covered by the GNU General Public License.
 * This exception does not however invalidate any other reasons why
 * the executable file might be covered by the GNU General Public License.
 */
struct TypeInfo;

struct VTable {
    char preceding_slots[0x10];
    short adjust;
    void *(*cast)(void *, const struct TypeInfo *, int, void *,
                  const struct TypeInfo *, void *);
};

struct Base {
    const struct TypeInfo *type;
    unsigned int offset : 29;
    unsigned int indirect : 1;
    unsigned int access : 2;
};

struct TypeInfo {
    const char *name;
    const struct VTable *vtable;
    const struct Base *bases;
    unsigned int base_count;
};

extern int func_1C1108(const struct TypeInfo *, const struct TypeInfo *);

static __inline__ void *dispatch(const struct TypeInfo *type,
                                const struct TypeInfo *desired, int public_only,
                                void *object, const struct TypeInfo *source,
                                void *source_object)
{
    const struct VTable *vtable = type->vtable;
    return vtable->cast((char *)type + vtable->adjust, desired, public_only,
                        object, source, source_object);
}

void *func_1C1278(const struct TypeInfo *type, const struct TypeInfo *desired,
                  int public_only, void *object, const struct TypeInfo *source,
                  void *source_object)
{
    void *match = 0;
    unsigned int index;

    if (func_1C1108(type, desired))
        return object;

    for (index = 0; index < type->base_count; ++index) {
        const struct Base *base = &type->bases[index];
        void *candidate;

        if (public_only && base->access != 1)
            continue;

        candidate = (char *)object + base->offset;
        if (base->indirect)
            candidate = *(void **)candidate;
        candidate = dispatch(base->type, desired, public_only, candidate, source, source_object);
        if (candidate == 0 || candidate == match)
            continue;
        if (match == 0) {
            match = candidate;
            continue;
        }

        if (source != 0) {
            void *previous = dispatch(desired, source, 1, match, 0, 0);
            void *current = dispatch(desired, source, 1, candidate, 0, 0);
            if (previous != current) {
                if (previous == source_object)
                    continue;
                if (current == source_object) {
                    match = candidate;
                    continue;
                }
            }
        }
        return 0;
    }
    return match;
}
