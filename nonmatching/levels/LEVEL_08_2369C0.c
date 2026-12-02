/* LEVEL_08.REL:0x2369C0.
 * GNU RTTI dynamic cast. The slot at byte 0x10 supplies the signed this adjustment and the dispatch function.
 * sdk991111 / gnu-ee-trial links 456 of 472 bytes.
 * 108 differing words, first at +0x4.
 * Reopen by reviewing the following condition.
 * Recover the original base-walk induction variable and preserve the null-hit and ambiguity branch layout.
 */
/*
 * GCC 2.95.3, gcc/cp/tinfo.cc, __class_type_info::dcast.
 * https://raw.githubusercontent.com/gcc-mirror/gcc/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 * C translation of the virtual calls and base descriptors for the measured
 * GNU C++ ABI. The retail type equality function is linked separately.
 */

/* Copyright (C) 1994, 1996, 1998 Free Software Foundation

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
Boston, MA 02111-1307, USA.
As a special exception, if you link this library with other files,
some of which are compiled with GCC, to produce an executable,
this library does not by itself cause the resulting executable
to be covered by the GNU General Public License.
This exception does not however invalidate any other reasons why
the executable file might be covered by the GNU General Public License. */

struct TypeInfo;

struct CastSlot {
    short this_offset;
    short reserved;
    void *(*cast)(const struct TypeInfo *, const struct TypeInfo *, int,
                  void *, const struct TypeInfo *, void *);
};

struct TypeInfo {
    char *name;
    const struct CastSlot *vtable;
};

struct BaseInfo {
    const struct TypeInfo *type;
    unsigned int offset : 29;
    unsigned int is_virtual : 1;
    unsigned int access : 2;
};

struct ClassTypeInfo {
    struct TypeInfo type;
    const struct BaseInfo *bases;
    unsigned int base_count;
};

extern int func_236850(char **, char **);

static __inline__ void *cast_base(const struct TypeInfo *type,
                                  const struct TypeInfo *desired,
                                  int public_only, void *object,
                                  const struct TypeInfo *subtype, void *subobject)
{
    const struct CastSlot *slot = type->vtable + 2;
    const struct TypeInfo *adjusted =
        (const struct TypeInfo *)((const char *)type + slot->this_offset);

    return slot->cast(adjusted, desired, public_only, object, subtype, subobject);
}

void *func_2369C0(const struct ClassTypeInfo *type, const struct TypeInfo *desired,
                int public_only, void *object,
                const struct TypeInfo *subtype, void *subobject)
{
    unsigned int i;
    void *match = 0;

    if (func_236850((char **)&type->type.name, (char **)&desired->name))
        return object;
    for (i = 0; i < type->base_count; ++i) {
        const struct BaseInfo *base = &type->bases[i];
        void *candidate;

        if (public_only && base->access != 1)
            continue;
        candidate = (char *)object + base->offset;
        if (base->is_virtual)
            candidate = *(void **)candidate;
        candidate = cast_base(base->type, desired, public_only, candidate,
                              subtype, subobject);
        if (!candidate)
            continue;
        if (!match) {
            match = candidate;
        } else if (match != candidate) {
            if (subtype) {
                void *old_sub = cast_base(desired, subtype, 1, match, 0, 0);
                void *new_sub = cast_base(desired, subtype, 1, candidate, 0, 0);

                if (old_sub != new_sub) {
                    if (old_sub == subobject)
                        continue;
                    if (new_sub == subobject) {
                        match = candidate;
                        continue;
                    }
                }
            }
            return 0;
        }
    }
    return match;
}
