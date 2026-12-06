/*
 * Adapted from public GCC 2.95.3 gcc/cp/tinfo.cc at 7f236610e99c7a11fb18f056b6446b3c7c40979c.
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 * Translates the method to C with this release's type and virtual-table layouts.
 * Methods for type_info for -*- C++ -*- Run Time Type Identification.
 * Copyright (C) 1994, 1996, 1998 Free Software Foundation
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
 *
 * As a special exception, if you link this library with other files,
 * some of which are compiled with GCC, to produce an executable,
 * this library does not by itself cause the resulting executable
 * to be covered by the GNU General Public License.
 * This exception does not however invalidate any other reasons why
 * the executable file might be covered by the GNU General Public License.
 */

/* FRONTEND:0x0269E8, 472 bytes. Dynamic cast of the C++ runtime type information for classes with several bases (GCC 2.95.3 libgcc tinfo.cc, __class_type_info::dcast): walks the base table, casts the object to each base that leads to the target and resolves ambiguous candidates through the subtype. */
typedef struct TypeInfo TypeInfo;
typedef void *(*CastMethod)(char *self, const TypeInfo *target, int public_only,
                            void *object, const TypeInfo *subtype, void *subobject);

typedef struct {
    char pad00[0x10];
    short adjustment;
    char pad12[2];
    CastMethod cast;
} TypeTable;

struct TypeInfo {
    char *name;
    TypeTable *table;
};

typedef struct {
    const TypeInfo *type;
    unsigned int flags_and_offset;
} BaseType;

typedef struct {
    TypeInfo type;
    const BaseType *bases;
    unsigned int count;
} ClassTypeInfo;

extern int func_026878(const TypeInfo *first, const TypeInfo *second);

static __inline__ void *cast(const TypeInfo *type, const TypeInfo *target,
                             int public_only, void *object,
                             const TypeInfo *subtype, void *subobject)
{
    TypeTable *table = type->table;

    return table->cast((char *)type + table->adjustment, target, public_only,
                       object, subtype, subobject);
}

void *func_0269E8(ClassTypeInfo *self, TypeInfo *target, int public_only,
                  void *object, const TypeInfo *subtype, void *subobject)
{
    void *matched;
    unsigned int i;

    if (func_026878(&self->type, target))
        return object;

    matched = 0;
    for (i = 0; i < self->count; i++) {
        void *p;

        if (public_only && self->bases[i].flags_and_offset >> 30 != 1)
            continue;
        p = (char *)object + (self->bases[i].flags_and_offset & 0x1fffffffu);
        if ((self->bases[i].flags_and_offset >> 29) & 1)
            p = *(void **)p;
        p = cast(self->bases[i].type, target, public_only, p, subtype, subobject);
        if (p == 0)
            continue;
        if (matched == 0) {
            matched = p;
        } else if (matched != p) {
            if (subtype != 0) {
                void *os = cast(target, subtype, 1, matched, 0, 0);
                void *ns = cast(target, subtype, 1, p, 0, 0);

                if (os == ns)
                    ;
                else if (os == subobject)
                    continue;
                else if (ns == subobject) {
                    matched = p;
                    continue;
                }
            }
            return 0;
        }
    }
    return matched;
}
