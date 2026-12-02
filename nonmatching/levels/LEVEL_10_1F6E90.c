// Copyright (C) 1994, 1996, 1998 Free Software Foundation

// This file is part of GNU CC.

// GNU CC is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2, or (at your option)
// any later version.

// GNU CC is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with GNU CC; see the file COPYING.  If not, write to
// the Free Software Foundation, 59 Temple Place - Suite 330,
// Boston, MA 02111-1307, USA.

// As a special exception, if you link this library with other files,
// some of which are compiled with GCC, to produce an executable,
// this library does not by itself cause the resulting executable
// to be covered by the GNU General Public License.
// This exception does not however invalidate any other reasons why
// the executable file might be covered by the GNU General Public License.

// Public upstream: GCC 2.95.3, gcc/cp/tinfo.cc.
// https://raw.githubusercontent.com/gcc-mirror/gcc/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
// RAC5 uses the six-argument virtual method ABI, packed base metadata,
// and signed this adjustments observed at this placement.

/* LEVEL_10.REL:0x1F6E90.
 * The pinned route links 444 of 472 bytes, with 114 differing words.
 * First differing word at +0x0.
 * Reopen after checking virtual-call temporaries and the base-table and object-pointer lifetimes.
 */
/* USA LEVEL_10.REL C++ RTTI base traversal. The original method name is
 * dcast__C17__class_type_infoRC9type_infoiPvPC9type_infoT3.
 */
struct TypeInfo;

typedef void *(*DynamicCast)(char *, const struct TypeInfo *, int, void *,
                             const struct TypeInfo *, void *);

struct CastVtable {
    char pad00[0x10];
    short adjust_this;
    char pad12[2];
    DynamicCast cast;
};

struct TypeInfo {
    const char *name;
    const struct CastVtable *vtable;
};

struct BaseClass {
    const struct TypeInfo *type;
    unsigned int flags_and_offset;
};

struct ClassTypeInfo {
    struct TypeInfo parent;
    const struct BaseClass *bases;
    unsigned int base_count;
};

extern int func_1F6D20(const struct TypeInfo *, const struct TypeInfo *);

static __inline__ void *cast_via_vtable(const struct TypeInfo *type,
                                       const struct TypeInfo *desired,
                                       int public_only, void *object,
                                       const struct TypeInfo *subtype,
                                       void *subobject)
{
    const struct CastVtable *table = type->vtable;
    return table->cast((char *)type + table->adjust_this, desired,
                       public_only, object, subtype, subobject);
}

void *func_1F6E90(const struct ClassTypeInfo *self,
                  const struct TypeInfo *desired, int public_only,
                  void *object, const struct TypeInfo *subtype,
                  void *subobject)
{
    void *match;
    unsigned int i;

    if (func_1F6D20(&self->parent, desired))
        return object;

    match = 0;
    for (i = 0; i < self->base_count; i++) {
        const struct BaseClass *base = &self->bases[i];
        unsigned int flags = base->flags_and_offset;
        void *candidate;
        if (public_only && (flags >> 30) != 1)
            continue;
        candidate = (char *)object + (flags & 0x1fffffff);
        if (flags & 0x20000000)
            candidate = *(void **)candidate;
        candidate = cast_via_vtable(base->type, desired, public_only,
                                    candidate, subtype, subobject);
        if (candidate == 0)
            continue;
        if (match == 0) {
            match = candidate;
        } else if (match != candidate) {
            if (subtype != 0) {
                void *old_subobject = cast_via_vtable(desired, subtype, 1, match, 0, 0);
                void *new_subobject = cast_via_vtable(desired, subtype, 1, candidate, 0, 0);

                if (old_subobject != new_subobject) {
                    if (old_subobject == subobject)
                        continue;
                    if (new_subobject == subobject) {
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
