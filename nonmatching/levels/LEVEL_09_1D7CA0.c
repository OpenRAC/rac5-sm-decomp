/* LEVEL_09.REL 0x1D7CA0..0x1D7E78 (exclusive).
 * 440/472 linked bytes, first differing byte +0x0.
 * Review the virtual-search ABI and compare with the corresponding public GNU runtime release.
 */
struct TypeInfo;

typedef void *TypeSearch(struct TypeInfo *, struct TypeInfo *, int, void *,
                         struct TypeInfo *, void *);

struct TypeVtable {
    char leading[0x10];
    short adjustment;
    TypeSearch *search;
};

struct TypeInfo {
    const char *name;
    const struct TypeVtable *vtable;
};

struct BaseType {
    struct TypeInfo *type;
    unsigned int flags_and_offset;
};

struct ClassTypeInfo {
    struct TypeInfo info;
    const struct BaseType *bases;
    unsigned int base_count;
};

extern int func_1D7B30(char **, char **);

static __inline__ void *search_type(struct TypeInfo *type, struct TypeInfo *target,
                                    int public_only, void *object,
                                    struct TypeInfo *source, void *original)
{
    const struct TypeVtable *vtable = type->vtable;
    struct TypeInfo *adjusted = (struct TypeInfo *)((char *)type + vtable->adjustment);
    return vtable->search(adjusted, target, public_only, object, source, original);
}

void *func_1D7CA0(struct ClassTypeInfo *type, struct TypeInfo *target,
                  int public_only, char *object, struct TypeInfo *source,
                  void *original)
{
    void *match = 0;
    unsigned int i;

    if (func_1D7B30((char **)&type->info, (char **)target))
        return object;

    for (i = 0; i < type->base_count; ++i) {
        const struct BaseType *base = &type->bases[i];
        unsigned int flags = base->flags_and_offset;
        void *subobject;
        void *candidate;

        if (public_only && (flags >> 30) != 1)
            continue;
        subobject = object + (flags & 0x1fffffffu);
        if (flags & 0x20000000u)
            subobject = *(void **)subobject;
        candidate = search_type(base->type, target, public_only, subobject,
                                source, original);
        if (candidate == 0 || candidate == match)
            continue;
        if (match != 0) {
            void *first;
            void *second;

            if (source == 0)
                return 0;
            first = search_type(target, source, 1, match, 0, 0);
            second = search_type(target, source, 1, candidate, 0, 0);
            if (first == second)
                return 0;
            if (first == original)
                continue;
            if (second != original)
                return 0;
        }
        match = candidate;
    }

    return match;
}
