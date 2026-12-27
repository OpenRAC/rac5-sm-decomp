/* RAC5 role
 * Symbol: func_1A0DE8
 * Name: AdvanceBossPhase
 * Kind: inferred
 * Subsystem: Bosses / Kalidon boss
 * Confidence: medium
 * Behavior: Advances the phase of a boss with the health that is left. At
 *   three quarters, a half and a quarter of the health it enters the next
 *   phase, starts another action and, for the second change, switches its
 *   twelve turrets off. At zero health it makes the shape of its hull larger,
 *   files its bounds again and starts the last action. While it waits in the
 *   third phase, a part that was shot off spins and flies on; after a set
 *   distance it disappears in a burst of sparks and smoke.
 * Evidence: func_19FDD0 starts an action, func_1A5B88 switches one turret of
 *   the two lists off, func_1223D0 and func_123BD8 turn the loose part,
 *   func_0DB010 adds one particle and func_094EA0 files the bounds. That the
 *   object is a boss is inferred from the health steps and the turrets.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1A2310
 */

/* LEVEL_03.REL:0x1A2310 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix3 {
    Vec4 rows[3];
} Matrix3;

typedef struct Shape {
    char pad_00[0xC];
    float radius_0C;
    char pad_10[4];
    float height_14;
} Shape;

typedef struct Hull {
    char pad_00[4];
    Shape *shape_04;
} Hull;

typedef struct Variant {
    char pad_00[0xC];
    Hull *hull_0C;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Node {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char wide_03;
    Object *owner_04;
} Node;

typedef struct Boss {
    char pad_00[0x40];
    Vec3 velocity_40;
    float health_4C;
    char pad_50[0x40];
    float flown_90;
    float range_94;
    char pad_98[4];
    unsigned char loose_part_9C;
    char pad_9D[3];
    unsigned char count_A0;
    char pad_A1[0x10];
    unsigned char arrived_B1;
    unsigned char held_B2;
    char pad_B3[5];
    Object *parts_B8[10];
    unsigned char *left_turrets_E0[6];
    unsigned char *right_turrets_F8[6];
} Boss;

struct Object {
    Vec4 side_00;
    Vec4 up_10;
    Vec4 forward_20;
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char action_45;
    unsigned char phase_46;
    char pad_47[0xC];
    unsigned char shown_53;
    Boss *boss_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern Grid D_0024A578[];
extern float D_003B1FD0;

extern float cosf(float x);
extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern float func_07C888(Object *object);
extern int func_081B70(void *low, void *high, void *object);
extern void func_094EA0(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_095488(Grid *grid, unsigned int index);
extern void func_0DB010(int kind, const Vec4 *position, const Vec4 *direction, float f0, float f1, unsigned int color, unsigned int end_color, float f2, float f3, float f4, void *matrix, int mode, int tag);
extern void func_1223D0(Matrix3 *out, const Vec4 *axis, float angle);
extern void func_123BD8(Object *out, const Object *left, const Matrix3 *right);
extern void func_19FDD0(Object *object, int action);
extern void func_1A1FF0(Object *object);
extern void func_1A5B88(unsigned char *turret);

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->hull_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RemoveNode(Grid *grid, Node *node)
{
    if (node->id_00 != 0xFFFF) {
        func_095488(grid, node->id_00);
        node->id_00 = 0xFFFF;
    }
}

static inline void FileNode(Node *node, Vec4 *low, Vec4 *high, int wide, unsigned int flags)
{
    RemoveNode(&D_0024A578[node->wide_03], node);
    node->wide_03 = wide;
    func_094EA0(&D_0024A578[wide], node, low, high, flags);
}

static inline void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081B70(&low, &high, node->owner_04))
        FileNode(node, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveNode(&D_0024A578[node->wide_03], node);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float RandomRange(float low, float high)
{
    float width = high - low;

    return low + width * RandomUnit();
}

static inline void RandomDirection(Vec4 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = Sqrt(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static inline void RandomCircle(Vec4 *out)
{
    float angle = RandomUnit() * 2.0f * 3.1415927f;

    out->x = cosf(angle);
    out->z = sinf(angle);
}

static inline void ScaleFlat(Vec4 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void AddScaled(Vec4 *d, const Vec3 *s, float scale)
{
    d->x += s->x * scale;
    d->y += s->y * scale;
    d->z += s->z * scale;
}

static inline void StopTurrets(Boss *boss)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        func_1A5B88(boss->left_turrets_E0[i]);
        func_1A5B88(boss->right_turrets_F8[i]);
    }
}

void func_1A0DE8(Object *object)
{
    Boss *boss = object->boss_54;
    float health = boss->health_4C * D_003B1FD0;

    switch (object->phase_46) {
    case 0:
        if (health <= 0.75f) {
            object->phase_46 = 1;
            func_1A1FF0(object);
            func_19FDD0(object, 0x14);
        }
        break;
    case 1:
        if (object->action_45 != 0x1D && object->action_45 != 0x1E && object->action_45 != 0x1F && health <= 0.5f) {
            object->phase_46 = 2;
            boss->arrived_B1 = 0;
            func_19FDD0(object, 0xC);
            StopTurrets(boss);
        }
        break;
    case 2:
        if (health <= 0.25f && object->action_45 == 0x11 && func_07C888(object) <= 0.06660000f) {
            func_19FDD0(object, 0x12);
            object->phase_46 = 3;
            boss->count_A0 = 0;
        }
        break;
    case 3:
        if (health <= 0.0f) {
            StopTurrets(boss);
            object->class_40->variants_04->hull_0C->shape_04->radius_0C = 3.0f;
            object->class_40->variants_04->hull_0C->shape_04->height_14 = 4.0f;
            MoveNode(object->node_58, GetRegionFlags(object) | 0x1000);
            func_19FDD0(object, 0x24);
            object->phase_46 = 4;
        } else {
            Object *part = boss->parts_B8[boss->loose_part_9C];

            if ((part->shown_53 & 1) && !boss->held_B2) {
                Matrix3 turn;

                func_1223D0(&turn, &part->up_10, -(0.41887906f * STEP));
                func_123BD8(part, part, &turn);
                AddScaled(&part->position_30, &boss->velocity_40, (2.0f * STEP));
                boss->flown_90 += (2.0f * STEP);
                if (boss->flown_90 >= boss->range_94) {
                    Vec4 center;
                    Vec4 direction;
                    Vec4 point;
                    unsigned int i;

                    part->shown_53 &= ~1;
                    Copy(&center, &part->position_30);
                    for (i = 0; i < 5; i++) {
                        Vec4 offset;

                        RandomDirection(&direction);
                        RandomCircle(&offset);
                        ScaleFlat(&offset, 0.4f);
                        offset.y = 0.0f;
                        Add(&point, &offset, &center);
                        func_0DB010(0, &point, &direction, 0.00120000006f, 0.8f, 0xFF4080FF, 0, 1.0f, 0.0f, RandomRange(-(0.10000001f * STEP), (0.10000001f * STEP)), 0, 1, 6);
                    }
                    for (i = 0; i < 10; i++) {
                        Vec4 offset;

                        RandomCircle(&direction);
                        ScaleFlat(&direction, 0.00120000006f);
                        direction.y = RandomRange(0.0f, (0.80000007f * STEP));
                        RandomCircle(&offset);
                        ScaleFlat(&offset, 0.4f);
                        offset.y = 0.5f;
                        Add(&point, &offset, &center);
                        func_0DB010(0, &point, &direction, (0.10000001f * STEP), 0.8f, 0xFF444444, 0x00FFFFFF, 1.0f, 0.0f, RandomRange(-(0.10000001f * STEP), (0.10000001f * STEP)), 0, 3, 14);
                    }
                }
            }
        }
        break;
    }
}
