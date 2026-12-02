/* USA LEVEL_15.REL:0x142B30.
 * sdk991111/gnu-ee-trial, 456/472 linked bytes, 108 differing words, first at +0x4.
 * GNU __class_type_info::dcast adaptation. SDK route keeps the frame
 * stride but still differs in save and local-variable allocation. Recover
 * the original local lifetimes and check the old virtual table roles
 * before retrying.
 */
/* GNU GCC 2.95.3 gcc/cp/tinfo.cc, __class_type_info::dcast.
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 * The C adaptation makes the old GNU virtual dispatch and base descriptor
 * layout explicit. The target loads a short this adjustment beside the
 * method pointer. The original terms and exception follow. The base fields also follow
 * public GCC 2.95.3 gcc/cp/tinfo.h, copyright (C) 1994, 1995, 1996,
 * 1998 Free Software Foundation.
 */
typedef struct TypeInfo TypeInfo;
typedef struct BaseInfo BaseInfo;

typedef struct {
    char pad00[0x10];
    short adjust;
    void *(*cast)(const TypeInfo *, const TypeInfo *, int, void *,
                  const TypeInfo *, void *);
} TypeVtable;

struct TypeInfo {
    const char *name;
    const TypeVtable *vtable;
    const BaseInfo *bases;
    unsigned int base_count;
};

struct BaseInfo {
    const TypeInfo *type;
    unsigned int offset : 29;
    unsigned int is_virtual : 1;
    unsigned int access : 2;
};

extern int func_1429C0(const TypeInfo *, const TypeInfo *);

static __inline__ void *cast_base(const TypeInfo *type,
                                const TypeInfo *desired, int public_only,
                                void *obj, const TypeInfo *sub, void *subobj)
{
    const TypeVtable *vt = type->vtable;
    return vt->cast((const TypeInfo *)((const char *)type + vt->adjust),
                    desired, public_only, obj, sub, subobj);
}

void *func_142B30(const TypeInfo *type, const TypeInfo *desired, int public_only,
                  void *obj, const TypeInfo *sub, void *subobj)
{
    unsigned int i;
    void *match = 0;

    if (func_1429C0(type, desired))
        return obj;

    for (i = 0; i < type->base_count; ++i) {
        const BaseInfo *base = &type->bases[i];
        void *candidate;

        if (public_only && base->access != 1)
            continue;
        candidate = (char *)obj + base->offset;
        if (base->is_virtual)
            candidate = *(void **)candidate;
        candidate = cast_base(base->type, desired, public_only, candidate,
                              sub, subobj);
        if (candidate == 0)
            continue;
        if (match == 0) {
            match = candidate;
        } else if (match != candidate) {
            if (sub) {
                void *old_subobj = cast_base(desired, sub, 1, match, 0, 0);
                void *new_subobj = cast_base(desired, sub, 1, candidate, 0, 0);

                if (old_subobj != new_subobj) {
                    if (old_subobj == subobj)
                        continue;
                    if (new_subobj == subobj) {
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

/* Copyright (C) 1994, 1996, 1998 Free Software Foundation.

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
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */
