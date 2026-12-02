/* USA LEVEL_03.REL 0x18E030, 772-byte hook initializer.
 * The pinned GNU EE route links 748 bytes with 176 differing words from
 * +0x00 in the frame.
 * The bounded reference cursors change the prologue and loop scheduling.
 * Reopen on a measured layout for the surrounding reference records.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct HookState HookState;

typedef struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    unsigned int kind;
    unsigned char pad_44;
    unsigned char mode;
    char pad_46[0xE];
    HookState *state;
    char pad_58[9];
    unsigned char flags_61;
    char pad_62[2];
    unsigned int flags_64;
    char pad_68[8];
    float timer;
    char pad_74[2];
    unsigned char state_76;
} Object;

typedef union Ref {
    unsigned int offset;
    Object *target;
} Ref;

typedef struct PathPoint {
    Vec3 position;
    float w;
} PathPoint;

typedef struct Path {
    char pad_00[4];
    PathPoint *points;
} Path;

typedef union PathRef {
    unsigned int offset;
    Path *target;
} PathRef;

struct HookState {
    Ref main;
    Ref linked;
    Ref secondary;
    PathRef path;
    float span_squared;
    unsigned int value_14;
    Ref refs_18[8];
    Ref refs_38[2];
    char pad_40[8];
    Ref refs_48[6];
    char pad_60[8];
    Ref refs_68[6];
    Ref moving[8];
    Ref optional_1;
    void *active;
    Ref optional_2;
    Ref required;
};

extern char *D_0021F414;
extern int func_18EE88(Ref *ref);
extern unsigned int func_0272E8(int index, int mask);

static __inline__ int resolve(Ref *ref)
{
    if (ref->offset != 0) {
        ref->target = (Object *)(D_0021F414 + ref->offset);
        return 1;
    }
    return 0;
}

static __inline__ int resolve_object(Ref *ref)
{
    Object *object;

    if (ref->offset == 0)
        return 0;
    object = (Object *)(D_0021F414 + ref->offset);
    if (object->kind == 0) {
        ref->target = 0;
        return 0;
    }
    ref->target = object;
    return 1;
}

int func_18E030(Object *object)
{
    HookState *state = object->state;
    Object *linked;
    PathPoint *points;
    unsigned int i;
    Ref *first = state->refs_18;
    Ref *second = state->refs_38;
    Ref *third = state->refs_48;
    Ref *fourth = state->refs_68;
    Ref *moving = state->moving;
    float dx;
    float dz;

    if (!resolve(&state->main))
        return 0;

    for (i = 0; i < 8; ++i, ++moving) {
        if (i < 6)
            func_18EE88(first++);
        if (i < 2)
            func_18EE88(second++);
        if (i < 6)
            func_18EE88(third++);
        if (i < 3)
            func_18EE88(fourth++);
        if (!resolve(moving))
            return 0;
        moving->target->flags_61 &= ~1u;
    }

    if (!resolve_object(&state->linked) || !resolve_object(&state->secondary))
        return 0;
    resolve_object(&state->optional_1);
    resolve_object(&state->optional_2);
    if (!resolve(&state->required))
        return 0;

    if (state->path.offset != 0)
        state->path.target = (Path *)(D_0021F414 + state->path.offset);
    points = state->path.target->points;
    dx = points[1].position.x - points[0].position.x;
    dz = points[1].position.z - points[0].position.z;
    state->span_squared = dx * dx + dz * dz;
    object->timer = 0.0f;
    state->value_14 = 0;
    object->state_76 = 32;
    state->active = 0;

    if (func_0272E8(0x30, 0xFF) == 0)
        return 1;

    linked = state->linked.target;
    points = linked->state->path.target->points;
    linked->position.x = points[0].position.x;
    linked->position.y = points[0].position.y;
    linked->position.z = points[0].position.z;
    linked->mode = 1;
    linked->timer = 0.0f;
    state->secondary.target->flags_64 |= 0x10;
    return 0;
}
