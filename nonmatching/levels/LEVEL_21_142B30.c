/* Comparison and algorithm provenance for the legacy class RTTI walk:
 * https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 * The C implementation makes the retail type layout, slot and bindings explicit.
 */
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

/* Legacy class RTTI traversal reconstructed from retail control flow.
 * USA LEVEL_21.REL entry 0x142B30.
 * The sdk991111 route links 464 of 472 bytes with 105 differing words
 * starting at +0x4. Revisit the index and byte-offset lifetimes across
 * recursive calls and review the table layout with constructor controls.
 * The C translation exposes the legacy virtual-slot adjustment and
 * preserves the two recursive probes used for ambiguous casts.
 */
struct TypeInfo;
typedef void *(*CastMethod)(const struct TypeInfo *, const struct TypeInfo *, int,
                            void *, const struct TypeInfo *, void *);

struct TypeTable {
    char pad00[0x10];
    short cast_adjustment;
    CastMethod cast;
};

struct TypeInfo {
    char *name;
    const struct TypeTable *table;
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

extern int func_1429C0(char **, char **);

static inline void *cast_through(const struct TypeInfo *type,
                                 const struct TypeInfo *desired, int public_only,
                                 void *object, const struct TypeInfo *subtype, void *subobject)
{
    const struct TypeTable *table = type->table;
    return table->cast((const struct TypeInfo *)((const char *)type + table->cast_adjustment),
                       desired, public_only, object, subtype, subobject);
}

void *func_142B30(struct ClassTypeInfo *self, struct TypeInfo *desired, int public_only,
             void *object, const struct TypeInfo *subtype, void *subobject)
{
    void *match = 0;
    unsigned int i;

    if (func_1429C0(&self->type.name, &desired->name))
        return object;
    for (i = 0; i < self->count; i++) {
        const struct BaseInfo *base = &self->bases[i];
        void *candidate;
        if (public_only && base->access != 1)
            continue;
        candidate = (char *)object + base->offset;
        if (base->is_virtual)
            candidate = *(void **)candidate;
        candidate = cast_through(base->type, desired, public_only, candidate, subtype, subobject);
        if (candidate == 0)
            continue;
        if (match == 0) {
            match = candidate;
        } else if (match != candidate) {
            if (subtype != 0) {
                void *left = cast_through(desired, subtype, 1, match, 0, 0);
                void *right = cast_through(desired, subtype, 1, candidate, 0, 0);
                if (left != right && left == subobject)
                    continue;
                if (left != right && right == subobject) {
                    match = candidate;
                    continue;
                }
            }
            return 0;
        }
    }
    return match;
}
