/* FRONTEND:0x0269E8, 472 bytes. Dynamic cast of the C++ runtime type information for classes with several bases (GCC 2.95 libgcc tinfo2.cc, __class_type_info::dcast): walks the base table, casts the object to each base that leads to the target and resolves ambiguous candidates through the subtype. */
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
    void *matched;
    unsigned int i;

    if (func_026878(&self->type.name, &target->name))
        return object;

    matched = 0;
    for (i = 0; i < self->count; i++) {
        void *p;

        if (public_only && self->bases[i].flags_and_offset >> 30 != 1)
            continue;
        p = (char *)object + (self->bases[i].flags_and_offset & 0x1fffffffu);
        if ((self->bases[i].flags_and_offset >> 29) & 1)
            p = *(void **)p;
        p = cast(self->bases[i].type, target, public_only, p, subtype, subobject);
        if (p == 0)
            continue;
        if (matched == 0) {
            matched = p;
        } else if (matched != p) {
            if (subtype != 0) {
                void *os = cast(target, subtype, 1, matched, 0, 0);
                void *ns = cast(target, subtype, 1, p, 0, 0);

                if (os == ns)
                    ;
                else if (os == subobject)
                    continue;
                else if (ns == subobject) {
                    matched = p;
                    continue;
                }
            }
            return 0;
        }
    }
    return matched;
}
