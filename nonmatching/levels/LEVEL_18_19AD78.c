/* LEVEL_18.REL:0x19AD78, 472-byte body.
 * Adapts the old GNU class RTTI traversal to the verified adjusted virtual-call ABI.
 * sdk991111 links 444 bytes with 108 differing words,
 * beginning at +0x4.
 * Recover the local pointer and loop lifetimes around the ambiguity checks and verify the vtable binding in each module.
 */
// Methods for type_info for -*- C++ -*- Run Time Type Identification.
// Copyright (C) 1994, 1996 Free Software Foundation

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

/* C adaptation of __class_type_info::dcast from EGCS 1.1, gcc/cp/tinfo.cc.
 * Public Git blob d8380da29a4c8dc229db24e512988dea0c0a8f96.
 * The C layout represents the unsigned base descriptors, adjusted virtual
 * calls and argument order observed in the USA REL.
 */

struct TypeInfo;
typedef void *CastFn(const struct TypeInfo *, const struct TypeInfo *, int,
                     void *, const struct TypeInfo *, void *);

struct CastSlot {
    char pad00[0x10];
    short this_adjustment;
    short reserved;
    CastFn *cast;
};

struct BaseClass {
    const struct TypeInfo *type;
    unsigned int properties;
};

struct TypeInfo {
    const char *name;
    const struct CastSlot *vtable;
    const struct BaseClass *bases;
    unsigned int base_count;
};

extern int func_19AC08(const struct TypeInfo *, const struct TypeInfo *);

static __inline__ void *cast_base(const struct TypeInfo *type,
                                  const struct TypeInfo *desired, int only_public,
                                  void *object, const struct TypeInfo *from, void *subobject)
{
    const struct CastSlot *slot = type->vtable;
    const struct TypeInfo *adjusted = (const struct TypeInfo *)
        ((const char *)type + slot->this_adjustment);
    return slot->cast(adjusted, desired, only_public, object, from, subobject);
}

void *func_19AD78(const struct TypeInfo *type, const struct TypeInfo *desired,
                  int only_public, void *object, const struct TypeInfo *from,
                  void *subobject)
{
    void *match = 0;
    unsigned int i;

    if (func_19AC08(type, desired))
        return object;

    for (i = 0; i < type->base_count; i++) {
        const struct BaseClass *base = &type->bases[i];
        unsigned int properties = base->properties;
        void *candidate;

        if (only_public && (properties >> 30) != 1)
            continue;

        candidate = (char *)object + (properties & 0x1fffffff);
        if (properties & 0x20000000)
            candidate = *(void **)candidate;
        candidate = cast_base(base->type, desired, only_public, candidate, from, subobject);
        if (candidate == 0)
            continue;
        if (match == 0) {
            match = candidate;
        } else if (match != candidate) {
            if (from != 0) {
                void *old_source = cast_base(desired, from, 1, match, 0, 0);
                void *new_source = cast_base(desired, from, 1, candidate, 0, 0);
                if (old_source != new_source) {
                    if (old_source == subobject)
                        continue;
                    if (new_source == subobject) {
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
