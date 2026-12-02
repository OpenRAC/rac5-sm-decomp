/*
 * USA LEVEL_02.REL 0x202AD0. sdk991111 GCC, GNU EE assembler, SN linker, -quiet
 * -O2 -G0.
 * 440 of 472 bytes, 108 differing words, first changed byte +0x4.
 * class_type_info dynamic cast. The packed FDE and vtable pointers bind the
 * entry. Base records encode a signed adjustment, a virtual flag and public
 * access. The local type identity comparison is at 202960. Return null on an
 * unresolved ambiguity.
 * Recover index and adjusted-object lifetimes across the virtual calls and test
 * the original ambiguity paths.
 */

typedef struct TypeInfo TypeInfo;

typedef char *(*CastMethod)(void *, TypeInfo *, int, char *, TypeInfo *, char *);

struct CastVtable {
    char pad00[0x10];
    short adjustment;
    CastMethod cast;
};

struct TypeInfo {
    char *name;
    struct CastVtable *vtable;
};

struct BaseInfo {
    TypeInfo *type;
    unsigned int flags_offset;
};

struct ClassInfo {
    TypeInfo type;
    struct BaseInfo *bases;
    unsigned int count;
};

extern int func_202960(char **left, char **right);

static __inline__ char *cast(TypeInfo *type, TypeInfo *to, int public_only,
                             char *object, TypeInfo *subtype, char *subobject)
{
    struct CastVtable *vtable = type->vtable;
    return vtable->cast((char *)type + vtable->adjustment, to, public_only,
                        object, subtype, subobject);
}

char *func_202AD0(struct ClassInfo *self, TypeInfo *to, int public_only,
                 char *object, TypeInfo *subtype, char *subobject)
{
    unsigned int i;
    char *result = 0;

    if (func_202960(&self->type.name, &to->name))
        return object;

    for (i = 0; i < self->count; i++) {
        struct BaseInfo *base = &self->bases[i];
        unsigned int flags = base->flags_offset;
        char *base_object;
        char *candidate, *old_subobject, *new_subobject;

        if (public_only && (flags >> 30) != 1)
            continue;

        base_object = object + (flags & 0x1fffffff);
        if (flags & 0x20000000)
            base_object = *(char **)base_object;
        candidate = cast(base->type, to, public_only, base_object, subtype, subobject);
        if (candidate == 0)
            continue;
        if (result == 0) {
            result = candidate;
            continue;
        }
        if (result == candidate)
            continue;
        if (subtype == 0)
            return 0;

        old_subobject = cast(to, subtype, 1, result, 0, 0);
        new_subobject = cast(to, subtype, 1, candidate, 0, 0);
        if (old_subobject == new_subobject)
            return 0;
        if (old_subobject == subobject)
            continue;
        if (new_subobject != subobject)
            return 0;
        result = candidate;
    }
    return result;
}
