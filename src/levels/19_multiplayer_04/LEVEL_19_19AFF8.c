/* RAC5 role
 * Symbol: func_19AFF8
 * Name: MatchThrownType
 * Kind: descriptive
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Tests whether a thrown type can be caught as a given type. Equal
 *   types return the object pointer, a class type asks its descriptor to
 *   convert the object to the caught base, and pointer types are compared
 *   level by level with their const and volatile flags. Returns the object
 *   pointer to hand to the handler, or zero when the types do not fit.
 * Evidence: func_19A930 is the type_info equality operator, func_19B5D8 is
 *   __dynamic_cast, and func_19ADB0, func_19BCE0, func_19BC70 and func_19BB90
 *   return the runtime descriptors of the class, pointer, qualified and
 *   function type kinds. The logic is that of __throw_type_match_rtti in the
 *   public GCC 2.95 runtime.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x19AFF8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x19AFF8 */
typedef void *(*TypeFn)(void);

struct TypeInfo;

typedef struct {
    short thisOffset;
    short pad02;
    TypeFn typeFunction;
    short destroyOffset;
    short pad0A;
    void *destroy;
    short castOffset;
    short pad12;
    void *(*cast)(void *self, const struct TypeInfo *target, int isPublic, void *object, const struct TypeInfo *sub, void *subObject);
} TypeTable;

typedef struct TypeInfo {
    const char *name;
    const TypeTable *table;
} TypeInfo;

/* pointer types; qualified types add the flags */
typedef struct {
    TypeInfo info;
    const TypeInfo *type;
    int flags;
} DerivedInfo;

enum { QUAL_NONE = 0, QUAL_CONST = 1, QUAL_VOLATILE = 2 };

extern int func_19A930(const TypeInfo *a, const TypeInfo *b);
extern void *func_19B5D8(TypeFn from, TypeFn to, int isPublic, void *object, TypeFn sub, const void *subObject);
extern const TypeInfo *func_19B688(void);
extern void *func_19ADB0(void);
extern void *func_19AF90(void);
extern void *func_19BB90(void);
extern void *func_19BC70(void);
extern void *func_19BCE0(void);

/* one checked conversion per descriptor class */
static __inline__ const void *AsUser(const TypeInfo *info)
{
    if (info == 0)
        return 0;
    return func_19B5D8(info->table->typeFunction, func_19ADB0, 1, (char *)info + info->table->thisOffset, func_19AF90, info);
}

static __inline__ const void *AsPointer(const TypeInfo *info)
{
    if (info == 0)
        return 0;
    return func_19B5D8(info->table->typeFunction, func_19BCE0, 1, (char *)info + info->table->thisOffset, func_19AF90, info);
}

static __inline__ const void *AsQualified(const TypeInfo *info)
{
    if (info == 0)
        return 0;
    return func_19B5D8(info->table->typeFunction, func_19BC70, 1, (char *)info + info->table->thisOffset, func_19AF90, info);
}

static __inline__ int LacksConst(int flags)
{
    return !(flags & QUAL_CONST);
}

void *func_19AFF8(const TypeInfo *catchType, const TypeInfo *throwType, void *object)
{
    void *result;
    const TypeInfo *user;
    const DerivedInfo *from;

    if (func_19A930(catchType, throwType))
        return object;

    result = 0;
    user = AsUser(throwType);
    if (user) {
        result = user->table->cast((char *)user + user->table->castOffset, catchType, 1, object, 0, 0);
    } else if ((from = AsPointer(throwType)) != 0) {
        const DerivedInfo *to = AsPointer(catchType);
        const DerivedInfo *at;
        const DerivedInfo *innerFrom;
        const TypeInfo *subFrom;
        const TypeInfo *subTo;
        int fromFlags;
        int toFlags;

        if (!to)
            goto fail;
        subFrom = from->type;
        subTo = to->type;

        at = AsQualified(subFrom);
        if (at) {
            fromFlags = at->flags;
            subFrom = at->type;
        } else
            fromFlags = QUAL_NONE;

        at = AsQualified(subTo);
        if (at) {
            toFlags = at->flags;
            subTo = at->type;
        } else
            toFlags = QUAL_NONE;

        if ((fromFlags & QUAL_CONST) > (toFlags & QUAL_CONST) || (fromFlags & QUAL_VOLATILE) > (toFlags & QUAL_VOLATILE))
            goto fail;

        if (func_19A930(subTo, subFrom))
            result = object;
        else if (func_19A930(subTo, func_19B688()) && (subFrom == 0 || !func_19B5D8(subFrom->table->typeFunction, func_19BB90, 1, (char *)subFrom + subFrom->table->thisOffset, func_19AF90, subFrom)))
            result = object;
        else if ((user = AsUser(subFrom)) != 0) {
            result = user->table->cast((char *)user + user->table->castOffset, subTo, 1, object, 0, 0);
        } else if ((innerFrom = AsPointer(subFrom)) != 0) {
            const DerivedInfo *innerTo = AsPointer(subTo);
            int keepsConst;

            if (!innerTo)
                goto fail;
            keepsConst = toFlags & QUAL_CONST;
            for (subTo = innerTo->type, subFrom = innerFrom->type;; subTo = innerTo->type, subFrom = innerFrom->type) {
                at = AsQualified(subFrom);
                if (at) {
                    fromFlags = at->flags;
                    subFrom = at->type;
                } else
                    fromFlags = QUAL_NONE;

                at = AsQualified(subTo);
                if (at) {
                    toFlags = at->flags;
                    subTo = at->type;
                } else
                    toFlags = QUAL_NONE;

                if ((fromFlags & QUAL_CONST) > (toFlags & QUAL_CONST) || (fromFlags & QUAL_VOLATILE) > (toFlags & QUAL_VOLATILE))
                    goto fail;
                if (!keepsConst
                    && ((fromFlags & QUAL_CONST) < (toFlags & QUAL_CONST) || (fromFlags & QUAL_VOLATILE) < (toFlags & QUAL_VOLATILE)))
                    goto fail;

                if (func_19A930(subTo, subFrom)) {
                    result = object;
                    break;
                }

                innerTo = AsPointer(subTo);
                innerFrom = AsPointer(subFrom);
                if (!innerTo || !innerFrom)
                    goto fail;
                if (LacksConst(toFlags))
                    keepsConst = 0;
            }
        }
    }
fail:
    return result;
}
