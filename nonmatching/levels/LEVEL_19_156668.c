/* Installs the owner update callback and initializes the motion from the anchor and two offsets.
 *
 * Isolated SN link: 372/392 bytes, first difference at +0x0.
 * Review the scene-indexed data rows and liveness of the two endpoint vectors across the motion call.
 */
typedef struct Actor Actor;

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
    unsigned char reserved_00[0xDC];
    void (*update)(Actor *actor);
} Owner;

typedef struct {
    unsigned char reserved_00[3];
    unsigned char last_config;
    Actor *anchor;
    Vec3 start_offset, end_offset;
    unsigned char config;
    unsigned char reserved_21;
    unsigned short flags;
    unsigned char reserved_24[0x1C];
    int field_40;
    float duration;
    unsigned char reserved_48[4];
    int field_4c;
} Motion;

struct Actor {
    unsigned char reserved_00[0x30];
    Vec3 position;
    unsigned char reserved_3c[4];
    Type *type;
    unsigned char variant;
    unsigned char reserved_45[3];
    Owner *owner;
    unsigned char reserved_4c[0xC];
    Motion *motion;
    unsigned char reserved_5c[8];
    unsigned int flags;
};

typedef struct {
    unsigned char record[0x68];
} MotionConfig;

typedef struct {
    unsigned char reserved_00[4];
    float duration;
    unsigned char reserved_08[0x18];
} DurationConfig;

extern MotionConfig D_001DE578[];
extern DurationConfig D_001CFED0[];
extern int D_001D16A0;
extern void func_155E68(Actor *actor);
extern void func_086308(MotionConfig *config, Motion *motion, Vec3 *start,
                        Vec3 *end, unsigned int flags);
extern void func_154A90(Actor *actor, int selection, unsigned int state);

void func_156668(Actor *actor)
{
    float duration = D_001CFED0[D_001D16A0 - 16].duration;
    Motion *motion = actor->motion;
    Actor *anchor;
    Vec3 start, end;
    Variant *variant;
    Type *type;
    unsigned int actor_flags;
    unsigned int flags;
    unsigned int config;

    motion->field_4c = 0;
    motion->duration = duration;
    actor->owner->update = func_155E68;

    anchor = motion->anchor;
    start.x = motion->start_offset.x + anchor->position.x;
    start.y = motion->start_offset.y + anchor->position.y;
    start.z = motion->start_offset.z + anchor->position.z;
    end.x = motion->end_offset.x + anchor->position.x;
    end.y = motion->end_offset.y + anchor->position.y;
    end.z = motion->end_offset.z + anchor->position.z;

    type = anchor->type;
    variant = type->variants + anchor->variant;
    actor_flags = anchor->flags;
    config = motion->config;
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

    motion->last_config = config;
    func_086308(&D_001DE578[config], motion, &start, &end, flags | motion->flags);
    motion->field_40 = 0;
    func_154A90(actor, 0xFF, 3);
}
