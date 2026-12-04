/* USA LEVEL_17.REL:0x18CF20, 472-byte class type-info cast.
 * Pinned GNU EE links 440 bytes with 117 different words from +0x0.
 * The local equality call and three virtual dispatches preserve the
 * observed argument registers. Reopen with the original virtual call
 * and scope layout and a placement-local equality binding.
 */
struct TypeInfo;
typedef void *(*CastMethod)(const struct TypeInfo *, const struct TypeInfo *,
                            int, void *, const struct TypeInfo *, void *);

struct TypeInfoVtable {
    char pad00[0x10];
    short adjustment;
    CastMethod cast;
};

struct TypeInfo {
    const char *name;
    const struct TypeInfoVtable *vtable;
};

struct BaseInfo {
    const struct TypeInfo *type;
    unsigned int descriptor;
};

struct ClassTypeInfo {
    struct TypeInfo info;
    const struct BaseInfo *bases;
    unsigned int count;
};

extern int func_18CDB0(const struct TypeInfo *, const struct TypeInfo *);

static inline void *cast_base(const struct TypeInfo *base,
                              const struct TypeInfo *target, int check_access,
                              void *object, const struct TypeInfo *source_type,
                              void *source_object)
{
    const struct TypeInfoVtable *vtable = base->vtable;
    const struct TypeInfo *adjusted =
        (const struct TypeInfo *)((const char *)base + vtable->adjustment);

    return vtable->cast(adjusted, target, check_access, object,
                        source_type, source_object);
}

void *func_18CF20(const struct ClassTypeInfo *self, const struct TypeInfo *target,
                  int check_access, void *object,
                  const struct TypeInfo *source_type, void *source_object)
{
    unsigned int i;
    void *result = 0;

    if (func_18CDB0(&self->info, target))
        return object;

    for (i = 0; i < self->count; ++i) {
        const struct BaseInfo *base = &self->bases[i];
        unsigned int descriptor = base->descriptor;
        void *subobject;
        void *candidate;
        void *from_result;
        void *from_candidate;

        if (check_access && (descriptor >> 30) != 1)
            break;

        subobject = (void *)((unsigned int)object + (descriptor & 0x1fffffff));
        if (descriptor & 0x20000000)
            subobject = *(void **)subobject;

        candidate = cast_base(base->type, target, check_access, subobject,
                              source_type, source_object);
        if (candidate == 0)
            continue;
        if (result == 0) {
            result = candidate;
            continue;
        }
        if (candidate == result)
            continue;
        if (source_type == 0)
            return 0;

        from_result = cast_base(target, source_type, 1, result, 0, 0);
        from_candidate = cast_base(target, source_type, 1, candidate, 0, 0);
        if (from_result == from_candidate)
            return 0;
        if (from_result == source_object)
            continue;
        if (from_candidate != source_object)
            return 0;
        result = candidate;
    }

    return result;
}
