/* LEVEL_04.REL 0x206FF8. Isolated sdk991111 link gives 456/472 bytes and
 * 108 differing words from +0x4. GNU class RTTI cast with the retail vtable
 * adjustment/dispatch and packed base layout. Recover the original per-base
 * induction lifetime and the ambiguous-match branch scheduling.
 */
/* Adapted from GCC's __class_type_info::dcast in gcc/cp/tinfo.cc.
 * https://raw.githubusercontent.com/gcc-mirror/gcc/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc
 * C expresses the observed fixed layout and adjusted virtual dispatch.
 */
// Methods for type_info for -*- C++ -*- Run Time Type Identification.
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

struct TypeInfo;

struct TypeInfoMethods {
    char prefix[0x10];
    short dcast_adjust;
    short pad;
    void *(*dcast)(void *, const struct TypeInfo *, int, void *,
                   const struct TypeInfo *, void *);
};

struct TypeInfo {
    char *name;
    const struct TypeInfoMethods *methods;
};

struct BaseInfo {
    const struct TypeInfo *type;
    unsigned int offset : 29;
    unsigned int virtual_base : 1;
    unsigned int access : 2;
};

struct ClassTypeInfo {
    struct TypeInfo type;
    const struct BaseInfo *bases;
    unsigned int count;
};

extern int func_206E88(char **, char **);

static __inline__ void *cast_subobject(const struct TypeInfo *type,
                                      const struct TypeInfo *desired,
                                      int only_public, void *object,
                                      const struct TypeInfo *source,
                                      void *source_object)
{
    const struct TypeInfoMethods *methods = type->methods;

    return methods->dcast((char *)type + methods->dcast_adjust, desired,
                          only_public, object, source, source_object);
}

void *func_206FF8(struct ClassTypeInfo *self, struct TypeInfo *desired,
                  int only_public, void *object, const struct TypeInfo *source,
                  void *source_object)
{
    void *found = 0;
    unsigned int i;

    if (func_206E88(&self->type.name, &desired->name))
        return object;

    for (i = 0; i < self->count; ++i) {
        const struct BaseInfo *base = &self->bases[i];
        void *candidate;

        if (only_public && base->access != 1)
            continue;

        candidate = (char *)object + base->offset;
        if (base->virtual_base)
            candidate = *(void **)candidate;

        candidate = cast_subobject(base->type, desired, only_public, candidate,
                                   source, source_object);
        if (candidate == 0)
            continue;

        if (found == 0) {
            found = candidate;
        } else if (found != candidate) {
            if (source != 0) {
                void *old_source = cast_subobject(desired, source, 1, found, 0, 0);
                void *new_source = cast_subobject(desired, source, 1, candidate, 0, 0);

                if (old_source != new_source) {
                    if (old_source == source_object)
                        continue;
                    if (new_source == source_object) {
                        found = candidate;
                        continue;
                    }
                }
            }

            return 0;
        }
    }

    return found;
}
