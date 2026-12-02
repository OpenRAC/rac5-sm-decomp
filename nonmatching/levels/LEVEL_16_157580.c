/* Resets the actor and initializes motion from the path endpoints when available.
 *
 * Isolated SN link: 344/336 bytes, first difference at +0x8.
 * Recover the temporary vector layout and the conditional moves used to form the motion flags.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0xC];
    int feature_0c, feature_10, feature_14;
    unsigned char reserved_18[0x1C];
} Variant;

typedef struct {
    unsigned char reserved_00[4];
    Variant *variants;
    unsigned char reserved_08[0x37];
    unsigned char feature_3f;
} Type;

typedef struct {
    unsigned char reserved_00[0xF];
    unsigned char steep;
    void *path;
    unsigned char reserved_14[0x4C];
    float duration;
} Motion;

typedef struct {
    unsigned char reserved_00[0x40];
    Type *type;
    unsigned char variant;
    unsigned char reserved_45[0x13];
    Motion *motion;
    unsigned char reserved_5c[8];
    unsigned int flags;
} Actor;

typedef struct Row Row;

typedef struct {
    unsigned char record[0x68];
} MotionConfig;

typedef struct {
    unsigned char reserved_00[8];
    float duration;
    unsigned char reserved_0c[0x14];
} DurationConfig;

extern MotionConfig D_001DE3F8[];
extern DurationConfig D_001CECD0[];
extern int D_001D04A0;
extern void func_016CE8(Row *row);
extern void func_155FF8(Actor *actor, int state);
extern int func_0748A0(void *start, void *end, void *path);
extern void func_086158(MotionConfig *config, Motion *motion, Vec3 *start,
                        Vec3 *end, unsigned int flags);

void func_157580(Actor *actor)
{
    Motion *motion = actor->motion;
    Type *type;
    Variant *variant;
    Vec3 start, end;
    unsigned int actor_flags;
    unsigned int flags;

    func_016CE8((Row *)actor);
    func_155FF8(actor, 10);

    type = actor->type;
    variant = type->variants + actor->variant;
    actor_flags = actor->flags;
    flags = (actor_flags & 0x1420) | 1;
    if (variant->feature_0c)
        flags |= 0x80;
    if (variant->feature_10)
        flags |= 0x100;
    if (variant->feature_14)
        flags |= 0x200;
    if (type->feature_3f == 1)
        flags |= 0x800;
    if (actor_flags & 8)
        flags |= 0x400;
    flags |= 0x10;

    if (func_0748A0(&start, &end, motion->path)) {
        int steep = 8.0f < end.x - start.x || 8.0f < end.z - start.z;
        motion->steep = steep;
        func_086158(&D_001DE3F8[steep], motion, &start, &end, flags);
    }
    motion->duration = D_001CECD0[D_001D04A0 - 16].duration;
}
