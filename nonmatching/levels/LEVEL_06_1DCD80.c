/* USA LEVEL_06.REL at 0x1DCD80, sdk991111 / gnu-ee-trial.
 * Linked 440/472 bytes. 108 differing words, first at +0x4.
 * Revisit the GNU RTTI class layout and label reachability with the original bitfields and adjustment widths.
 */

struct TypeInfo;
typedef char *(*CastFn)(const struct TypeInfo *, const struct TypeInfo *, int,
                       char *, const struct TypeInfo *, char *);

typedef struct {
    char pad00[0x10];
    short adjustment;
    CastFn cast;
} CastTable;

struct TypeInfo {
    char *name;
    const CastTable *table;
};

typedef struct {
    const struct TypeInfo *type;
    unsigned int flags_and_offset;
} BaseInfo;

typedef struct {
    struct TypeInfo type;
    const BaseInfo *bases;
    unsigned int base_count;
} ClassTypeInfo;

extern int func_1DCC10(char **left, char **right);

char *func_1DCD80(ClassTypeInfo *self, struct TypeInfo *wanted, int public_only,
                  char *object, const struct TypeInfo *subtype, char *subobject)
{
    unsigned int i;
    char *result = 0;

    if (func_1DCC10(&self->type.name, &wanted->name))
        return object;

    for (i = 0; i < self->base_count; ++i) {
        const BaseInfo *base = &self->bases[i];
        unsigned int flags = base->flags_and_offset;
        char *p;
        char *hit;

        if (public_only && (flags >> 30) != 1)
            continue;

        p = object + (flags & 0x1FFFFFFF);
        if (flags & 0x20000000)
            p = *(char **)p;
        hit = base->type->table->cast(
            (const struct TypeInfo *)((const char *)base->type + base->type->table->adjustment),
            wanted, public_only, p, subtype, subobject);

        if (hit == 0)
            continue;
        if (result == 0) {
            result = hit;
        } else if (result != hit) {
            const CastTable *table;
            char *first;
            char *second;

            if (subtype == 0)
                return 0;
            table = wanted->table;
            first = table->cast(
                (const struct TypeInfo *)((const char *)wanted + table->adjustment),
                subtype, 1, result, 0, 0);
            table = wanted->table;
            second = table->cast(
                (const struct TypeInfo *)((const char *)wanted + table->adjustment),
                subtype, 1, hit, 0, 0);
            if (first == second)
                return 0;
            if (first != subobject) {
                if (second != subobject)
                    return 0;
                result = hit;
            }
        }
    }

    return result;
}
