/* LEVEL_05.REL 0x1DD230, 472-byte body.
 * GNU __class_type_info::dcast with the measured six-argument virtual call and this adjustment.
 * The sdk991111 route links 472 of 472 bytes, with 31 differing words from +0x4.
 * Recover the saved-register lifetimes of the requested type, base index, and match pointer under the runtime profile.
 */
/*
 * Adapted from GCC 2.95.3 gcc/cp/tinfo.cc, __class_type_info::dcast:
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 *
 * Base-info layout follows gcc/cp/tinfo.h at the same revision.
 * Copyright (C) 1994, 1995, 1996, 1998 Free Software Foundation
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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU CC; see the file COPYING. If not, write to
 * the Free Software Foundation, 59 Temple Place - Suite 330,
 * Boston, MA 02111-1307, USA.
 *
 * As a special exception, if you link this library with other files,
 * some of which are compiled with GCC, to produce an executable,
 * this library does not by itself cause the resulting executable
 * to be covered by the GNU General Public License.
 * This exception does not however invalidate any other reasons why
 * the executable file might be covered by the GNU General Public License.
 *
 * This C form spells out the retail virtual-call adjustment and base-info
 * packing, including the zero defaults on the two ambiguity checks.
 */
struct TypeInfo;
typedef void *(*Dcast)(const struct TypeInfo *, const struct TypeInfo *,
                       int, void *, const struct TypeInfo *, void *);

struct TypeVtable {
    char pad00[0x10];
    short dcast_adjustment;
    Dcast dcast;
};

struct TypeInfo {
    const char *name;
    const struct TypeVtable *vtable;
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
    unsigned int count;
};

extern int type_info_equal(const struct TypeInfo *, const struct TypeInfo *)
    __asm__("func_1DD0C0");

static __inline__ void *cast_base(const struct TypeInfo *self,
                                 const struct TypeInfo *desired, int public_only,
                                 void *object, const struct TypeInfo *sub,
                                 void *subobject)
{
    const struct TypeVtable *table = self->vtable;
    self = (const struct TypeInfo *)((const char *)self + table->dcast_adjustment);
    return table->dcast(self, desired, public_only, object, sub, subobject);
}

void *func_1DD230(const struct ClassTypeInfo *self, const struct TypeInfo *desired,
                  int public_only, void *object, const struct TypeInfo *sub,
                  void *subobject)
{
    void *match = 0;
    unsigned int i;

    if (type_info_equal(&self->type, desired))
        return object;

    for (i = 0; i < self->count; i++) {
        const struct BaseInfo *base;
        void *candidate;

        if (public_only && self->bases[i].access != 1)
            continue;
        base = &self->bases[i];
        candidate = (char *)object + base->offset;
        if (base->is_virtual)
            candidate = *(void **)candidate;
        candidate = cast_base(base->type, desired, public_only, candidate, sub, subobject);

        if (candidate == 0)
            continue;
        if (match == 0) {
            match = candidate;
        } else if (match != candidate) {
            if (sub != 0) {
                void *old_subobject = cast_base(desired, sub, 1, match, 0, 0);
                void *new_subobject = cast_base(desired, sub, 1, candidate, 0, 0);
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
