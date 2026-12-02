/* USA FRONTEND.REL:0x0269E8, 472-byte body.
 * Isolated sdk991111 / gnu-ee-trial, -O2 -G0.
 * 440 of 472 bytes. First differing word +0x4 in both assigned modules.
 * Reopen: Recover the lifetime of the original object and loop index,
 * spilled in the larger retail frame.
 */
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

extern int func_026878(char **first, char **second);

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
    void *matched = 0;
    unsigned int i;

    if (func_026878(&self->type.name, &target->name))
        return object;

    for (i = 0; i < self->count; ++i) {
        const BaseType *base = &self->bases[i];
        unsigned int flags = base->flags_and_offset;
        char *base_object;
        void *candidate;

        if (public_only && flags >> 30 != 1)
            continue;
        base_object = (char *)object + (flags & 0x1fffffffu);
        if (flags & 0x20000000u)
            base_object = *(char **)base_object;
        candidate = cast(base->type, target, public_only, base_object, subtype, subobject);
        if (candidate == 0)
            continue;
        if (matched == 0) {
            matched = candidate;
        } else if (matched != candidate) {
            if (subtype != 0) {
                void *left = cast(target, subtype, 1, matched, 0, 0);
                void *right = cast(target, subtype, 1, candidate, 0, 0);

                if (left == right)
                    return 0;
                if (left == subobject)
                    continue;
                if (right == subobject) {
                    matched = candidate;
                    continue;
                }
            }
            return 0;
        }
    }
    return matched;
}
