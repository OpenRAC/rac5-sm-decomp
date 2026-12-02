/*
 * sdk991111 links 440/472 bytes, 107 different words, first byte +0x4.
 * Recover the loop counter and virtual adjustment lifetimes with the
 * accepted RTTI constructor, equality and cast callers as controls.
 */
/* Search the class's bases for a cast result and reject ambiguous subobjects. */
struct TypeInfo;

typedef void *(*Cast)(const struct TypeInfo *, const struct TypeInfo *, int,
                      void *, const struct TypeInfo *, void *);

struct CastSlot {
    short adjustment;
    short reserved;
    Cast function;
};

struct TypeVTable {
    char pad00[0x10];
    struct CastSlot cast;
};

struct BaseInfo {
    const struct TypeInfo *type;
    unsigned int flags;
};

struct TypeInfo {
    const char *name;
    const struct TypeVTable *table;
    const struct BaseInfo *bases;
    unsigned int count;
};

extern int func_19A930(const struct TypeInfo *, const struct TypeInfo *);

static __inline__ void *cast_base(const struct TypeInfo *self,
                                  const struct TypeInfo *target, int public_only,
                                  void *instance, const struct TypeInfo *source,
                                  void *source_instance)
{
    const struct CastSlot *slot = &self->table->cast;
    return slot->function((const struct TypeInfo *)((const char *)self + slot->adjustment),
                          target, public_only, instance, source, source_instance);
}

void *func_19AAA0(const struct TypeInfo *self, const struct TypeInfo *target,
                  int public_only, void *instance, const struct TypeInfo *source,
                  void *source_instance)
{
    void *result = 0;
    unsigned int i;

    if (func_19A930(self, target))
        return instance;
    for (i = 0; i < self->count; ++i) {
        const struct BaseInfo *base = &self->bases[i];
        unsigned int flags = base->flags;
        void *subobject;
        void *found;

        if (public_only && (flags >> 30) != 1)
            continue;
        subobject = (char *)instance + (flags & 0x1fffffff);
        if ((flags >> 29) & 1)
            subobject = *(void **)subobject;
        found = cast_base(base->type, target, public_only, subobject, source, source_instance);
        if (found == 0 || found == result)
            continue;
        if (result == 0) {
            result = found;
        } else {
            void *first;
            void *second;
            if (source == 0)
                return 0;
            first = cast_base(target, source, 1, result, 0, 0);
            second = cast_base(target, source, 1, found, 0, 0);
            if (first == second)
                return 0;
            if (first == source_instance)
                continue;
            if (second != source_instance)
                return 0;
            result = found;
        }
    }
    return result;
}
