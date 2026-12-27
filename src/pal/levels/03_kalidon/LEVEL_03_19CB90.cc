/* RAC5 role
 * Symbol: func_19CB90
 * Name: UpdateMungo
 * Kind: descriptive
 * Subsystem: Boss / Mungo
 * Confidence: high
 * Behavior: Per-frame update of the boss Mungo. It counts a timer and shows
 *   the health bar during the fight, then runs the behavior of the current
 *   action and starts the next one when its animation, a distance, an angle or
 *   a timer allows it: the rise with the lift, turning and walking to the
 *   player, the strike with the arm, the shots, picking up, swinging and
 *   throwing a part, the way back to the wall, the work with the turrets, the
 *   jump, and the fall with its camera at the end. Afterwards it advances the
 *   phase of the fight, files the bounds of the object in the grid again, adds
 *   the fading muzzle light and refreshes the pace.
 * Evidence: The class table of the level lists this function as the update
 *   callback of Mungo. func_19FDD0 starts an action by its number, func_07C8B0
 *   tells that the animation has ended, func_039E80 damages the player, and
 *   the action number at 0x45 selects one of 39 cases. func_1A0DE8 advances
 *   the phase and func_081B70 with func_094EA0 files the bounds. The sphere
 *   and capsule tests go through func_10E9F0. The words for the single actions
 *   are inferred from the calls and values of each case.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x19E0B8
 */

/* LEVEL_03.REL:0x19E0B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec2 {
    float x, y;
};

struct Vec3 {
    float x, y, z;
};

struct Vec4 : Vec3 {
    float w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
};

struct Body {
    unsigned char count_00;
    char pad_01[3];
    char *shapes_04;
};

struct Variant {
    char pad_00[0xC];
    void *hull_0C;
    Body *body_10;
    void *part_14;
    char pad_18[0x1C];
};

struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
};

struct Object;

struct Animator {
    char pad_00[8];
    float speed_08;
    char pad_0C[0xD0];
    char *pose_update_DC;
};

struct Node {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char wide_03;
    Object *owner_04;
    float glow_08;
    Vec3 glow_position_0C;
};

struct Entry {
    char pad_00[8];
    unsigned short flags_08;
    char pad_0A[6];
};

struct Grid {
    char pad_00[0x64];
    Entry *entries_64;
};

struct Anchor {
    char pad_00[4];
    Vec4 *positions_04;
};

struct TurretInfo {
    char pad_00[0xC];
    Anchor *anchor_0C;
    char pad_10[0x10];
    unsigned char ready_20;
};

struct Turret {
    Matrix matrix;
    char pad_40[5];
    unsigned char action_45;
    char pad_46[0xD];
    unsigned char shown_53;
    TurretInfo *info_54;
    char pad_58[0x18];
    float timer_70;
};

struct Mover {
    Vec2 target;
    Vec2 velocity;
    char pad_10[0x18];
};

struct Boss {
    Vec3 tip_00;
    float timer_0C;
    Vec3 point_10;
    char pad_1C[4];
    Vec3 muzzle_20;
    char pad_2C[0x10];
    char *voice_3C;
    Vec3 axis_40;
    float health_4C;
    Mover mover_50;
    char pad_78[4];
    char *volume_7C;
    Turret *lift_80;
    Turret *left_84;
    Turret *right_88;
    Turret *spare_8C;
    float flown_90;
    float range_94;
    float pace_98;
    unsigned char part_9C;
    unsigned char selected_9D;
    unsigned char next_9E;
    unsigned char side_9F;
    char pad_A0[4];
    Turret *core_A4;
    Matrix *arm_A8;
    Matrix *arm_AC;
    unsigned char step_B0;
    unsigned char arrived_B1;
    unsigned char held_B2;
    unsigned char mirrored_B3;
    Turret *cover_B4;
    Turret *parts_B8[10];
    Turret *turrets_E0[2][6];
    int goals_110[2][6];
    unsigned int skipped_140;
    Turret *cover_144;
};

struct Object {
    Matrix matrix;
    Class *cls_40;
    unsigned char variant_44;
    unsigned char action_45;
    unsigned char phase_46;
    char pad_47;
    Animator *animator_48;
    char pad_4C[8];
    Boss *boss_54;
    Node *node_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float timer_70;
};

struct Capsule {
    Vec3 start_00;
    Vec3 end_0C;
    Vec3 axis_18;
    float start_radius_24;
    float end_radius_28;
};

struct Segment {
    Vec3 start_00;
    Vec3 end_0C;
    Vec3 axis_18;
};

struct Hit {
    Vec4 normal_00;
    void *owner_10;
    int kind_14;
    char pad_18[8];
};

struct Burst {
    unsigned int count_00;
    char pad_04[0xC];
    unsigned int color_10;
    unsigned int end_color_14;
    float speed_min_18;
    float speed_max_1C;
    float length_20;
    float width_24;
    float shrink_28;
    float life_2C;
    char pad_30[4];
    float scale_34;
    unsigned char mode_38;
    unsigned char style_39;
};

struct TuningTable {
    char pad_00[0x20];
    float values[4][4][4];
};

struct FloatRecord {
    float value;
};

struct WordRecord {
    unsigned int value;
};

extern "C" {
extern char D_00003030[];
extern char D_001A2908[];
extern FloatRecord D_002216E0;
extern WordRecord D_002216EC;
extern float D_00226740;
extern int D_00228298;
extern const Vec4 D_00230D68;
extern const Vec3 D_00230D88;
extern const Vec3 D_00230D98;
extern const Vec3 D_00230DA8;
extern TuningTable D_00232D00;
extern const int D_002336F0;
extern char D_0023F330[];
extern const Vec4 D_0023F340;
extern const Vec4 D_0023F7A8[2];
extern const Burst D_0023F840;
extern float D_0023F8A0[];
extern float D_0023F8AC[];
extern float D_0023F8DC[];
extern Grid D_0024A578[];
extern unsigned long D_00250920;
extern Object *D_0025055C;
extern Matrix D_003B1FD8;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_001088(int a, char *b, Matrix *c);
extern void func_003198(float rate, Vec3 *pos, int snap);
extern float func_013728(Object *object, float *vx, float *vz, float *k);
extern void func_013898(Object *object, float *vx, float *vz, const Vec4 *target, float *k);
extern int func_014000(Vec4 *position, Vec3 *velocity, int mask, int flags, float height, float drop);
extern void func_01A0B0(Vec4 *out);
extern Vec4 *func_01A0F0(void);
extern float func_01F680(Vec4 *contact, Hit *hit, Vec3 *center, float radius, int mask, int value, int excluded);
extern int func_01FEF0(float scale, const Vec4 *a, const Vec4 *b, char *shapes, int count, Object *object);
extern int func_028170(void);
extern int func_02FF60(float amount, Mover *mover, Object *object, float *k, unsigned int flags);
extern int func_039E80(float damage, int element, int hit_class, const void *point, const void *direction, Object *source);
extern void func_03A098(int value);
extern void func_03A360(int value);
extern void func_03A3C0(int value);
extern void func_073D08(Object *object);
extern void func_073D68(Object *object, int amount);
extern void func_0741B8(Object *object);
extern void func_074E18(Object *object);
extern float func_07C808(Object *object, unsigned int index);
extern float func_07C888(Object *object);
extern int func_07C8B0(Object *object, int a);
extern void func_07CB08(Object *object, unsigned int animation, float blend, int a, int b, float time);
extern void func_080918(char *voice);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *object);
extern int func_084588(const char *volume, const Vec4 *point);
extern void func_087C40(unsigned int value);
extern void func_08C940(const Vec3 *position, unsigned int color, float size);
extern void func_094EA0(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_095488(Grid *grid, unsigned int index);
extern void func_0B2080(int owner, unsigned char flag, float value, float amount);
extern int func_0B3A20(char *line, int index, unsigned int flags);
extern int func_0B3A50(int index);
extern void func_0DC028(int group, const Vec4 *origin, const Vec4 *direction, float speed, float distance, float width, unsigned int color,
                        unsigned int end_color, float shrink, float lifetime, int mode, float scale, int style, int flag);
extern int func_10E9F0(const Capsule *capsule, const Vec4 *sphere, Vec4 *contact, Vec3 *push);
extern int func_10FA38(const Segment *segment, float *distance);
extern void func_124060(Vec4 *out, const Object *object, const Vec3 *v);
extern void func_19FDD0(Object *object, int action);
extern void func_1A0DE8(Object *object);
extern void func_1A1698(Object *object, const Vec4 *point);
extern int func_1A1790(Object *object);
extern void func_1A1C28(Object *object);
extern int func_1A1D18(Object *object);
extern void func_1A1EB8(Object *object);
extern int func_1A1F98(Object *object);
extern void func_1A1FF0(Object *object);
extern void func_1A20E0(Object *object);
extern int func_1A2218(Object *object, const void *target, float range);
extern int func_1A25C0(Object *object);
extern float func_1A26B8(Object *object);
extern void func_1A2EB0(float amount, Matrix *arm, const Vec4 *point);
extern void func_1A2F68(Matrix *arm, const Capsule *capsule);
extern void func_1A5B68(Turret *turret);
extern void func_1A6288(Turret *turret);
extern void func_1A62A8(Turret *turret);
extern void func_1A62E0(Turret *turret);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Abs(float x)
{
    return __builtin_fabsf(x);
}

static inline bool IsZero(float x)
{
    return Abs(x) <= 0.00001f;
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline void ScaleXY(Vec3 *const v, float k)
{
    v->x *= k;
    v->y *= k;
}

static inline void RandomDirection(Vec3 *const out)
{
    float angle;
    float cosine;
    float sine;
    float planar;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    planar = Sqrt(1.0f - out->z * out->z);
    out->x = cosine;
    out->y = sine;
    ScaleXY(out, planar);
}

static inline void Set(Vec4 *const d, float x, float y, float z, float w)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

static inline void Copy(Vec3 *const d, const Vec3 *const s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Copy4(Vec4 *const d, const Vec4 *const s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Negate(Vec3 *const d, const Vec3 *const s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void Sub(Vec3 *const d, const Vec3 *const a, const Vec3 *const b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec3 *const d, const Vec3 *const a, const Vec3 *const b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(Vec3 *const d, const Vec3 *const s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void AddScaled(Vec3 *const d, const Vec3 *const a, const Vec3 *const b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void AddScaled(Vec3 *const d, const Vec3 *const v, float k)
{
    d->x += v->x * k;
    d->y += v->y * k;
    d->z += v->z * k;
}

static inline void FlatSub(Vec3 *const d, const Vec3 *const a, const Vec3 *const b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static inline void FlatSub(Vec2 *const d, const Vec3 *const a, const Vec3 *const b)
{
    d->x = a->x - b->x;
    d->y = a->z - b->z;
}

static inline void FlatAdd(Vec3 *const d, const Vec3 *const v)
{
    d->x += v->x;
    d->z += v->z;
}

static inline float FlatDot(const Vec3 *const a, const Vec3 *const b)
{
    return a->x * b->x + a->z * b->z;
}

static inline float LengthSquared(const Vec3 *const v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Cross(Vec3 *const r, const Vec3 *const a, const Vec3 *const b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *const v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.3841858e-07f)
        return;
    k = 1.0f / Sqrt(square);
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static inline float NormalizeLength(Vec3 *const v)
{
    float length;

    if (IsZero(v->x) && IsZero(v->y) && IsZero(v->z)) {
        length = 0.0f;
    } else {
        float k;

        length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
        k = 1.0f / length;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
    return length;
}

static inline void FlatScaleTo(Vec3 *const d, const Vec3 *const s, float length)
{
    float square = s->x * s->x + s->z * s->z;

    if (square < 2.3841858e-07f)
        return;
    square = length / Sqrt(square);
    d->x = square * s->x;
    d->z = square * s->z;
}

static inline void FlatNormalize(Vec3 *const v)
{
    FlatScaleTo(v, v, 1.0f);
}

static inline void ScaleTo(Vec2 *const d, const Vec2 *const s, float length)
{
    float square = s->x * s->x + s->y * s->y;

    if (square < 2.3841858e-07f)
        return;
    square = length / Sqrt(square);
    d->x = square * s->x;
    d->y = square * s->y;
}

static inline void Normalize(Vec2 *const v)
{
    ScaleTo(v, v, 1.0f);
}

/* A smooth step from a to b, held at both ends. */
#define EASE(t, a, b) ((t) <= 0.0001f ? (a) : 0.999f <= (t) ? (b) : ((b) - (a)) * ((t) * (t) * -2.0f * (t) + (t) * (t) * 3.0f) + (a))

static inline float GetTuning(int column)
{
    return D_00232D00.values[D_002336F0 - 1][func_028170()][column];
}

/* Sweeps the player's shape along a direction from a point. */
static inline bool HitsPlayer(const Vec4 *point, const Vec4 *direction, float length)
{
    Object *player = D_0025055C;
    Body *body = player->cls_40->variants_04[player->variant_44].body_10;

    return (unsigned char)func_01FEF0(length, point, direction, body->shapes_04, body->count_00, player);
}

static inline void LookAt(Matrix *m, const Vec3 *target, const Vec3 *up)
{
    Sub(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static inline void ResetColumn(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static inline Turret *GetSelected(Boss *boss)
{
    if (boss->side_9F == 0)
        return boss->turrets_E0[0][boss->selected_9D];
    return boss->turrets_E0[1][boss->selected_9D];
}

static inline bool IsFiled(const Node *node)
{
    return node->id_00 != 0xFFFF;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return ((unsigned int)object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->cls_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->hull_0C ? 0x80 : 0);

    if (variant->body_10)
        flags |= 0x100;
    if (variant->part_14)
        flags |= 0x200;
    if (object->cls_40->kind_3F == 1)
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

/* Files the object again in the grid that fits its size. */
static inline void RefreshNode(Object *object)
{
    Node *node = object->node_58;

    if (IsFiled(node))
        MoveNode(node, GetRegionFlags(object) | 0x1000);
}

/* Marks the entry of an object in its grid; the update does this only while it sweeps the object itself. */
static inline void SetNodeFlag(Node *const node, unsigned int flag)
{
    if (node->id_00 != 0xFFFF) {
        Entry *entry = D_0024A578[node->wide_03].entries_64;

        entry += node->id_00;
        entry->flags_08 |= flag;
    }
}

static inline void ClearNodeFlag(Node *const node, unsigned int flag)
{
    if (node->id_00 != 0xFFFF) {
        Entry *entry = D_0024A578[node->wide_03].entries_64;

        entry += node->id_00;
        entry->flags_08 &= ~flag;
    }
}

extern "C" void func_19CB90(Object *object, float elapsed)
{
    Vec4 hero;
    Boss *boss = object->boss_54;
    Node *node = object->node_58;

    func_01A0B0(&hero);
    func_1A20E0(object);
    if (object->action_45 >= 5 && object->action_45 <= 35) {
        func_0B2080(0x189C, 0x4B, D_002216E0.value, boss->health_4C);
        if ((D_00250920 >> 52) & 1)
            boss->skipped_140++;
        if (D_002216EC.value == 3 && boss->skipped_140 < 300) {
            boss->skipped_140 = 300;
            func_0B3A50(-11);
            func_0B3A20(D_0023F330, -11, 0xFFFFFFFF);
        }
    }
    boss->timer_0C += (1.0f / 25.0f);

    switch (object->action_45) {
    case 0:
        func_19FDD0(object, 1);
        break;
    case 1:
        if (func_084588(boss->volume_7C, &hero)) {
            Vec3 point;

            D_002216EC.value++;
            object->flags_64 = (object->flags_64 & ~0x20) | 0x400;
            func_087C40(0);
            Copy(&point, &object->matrix.pos);
            point.y += 12.5f;
            func_003198((0.013333067f * STEP), &point, 0);
            func_03A098(1);
            func_19FDD0(object, 2);
        }
        break;
    case 2: {
        float rise = elapsed * 2.5f;

        object->timer_70 += rise;
        if (object->timer_70 >= 10.0f) {
            if (boss->voice_3C) {
                func_080918(boss->voice_3C);
                boss->voice_3C = 0;
            }
            boss->lift_80->matrix.pos.y = 16.0f;
            object->matrix.pos.y = 16.2f;
            func_19FDD0(object, 3);
        } else {
            boss->lift_80->matrix.pos.y += rise;
            boss->left_84->matrix.pos.y -= rise;
            boss->right_88->matrix.pos.y -= rise;
            if (boss->cover_B4)
                boss->cover_B4->matrix.pos.y -= rise;
            if (boss->cover_144)
                boss->cover_144->matrix.pos.y -= rise;
            object->matrix.pos.y += rise;
        }
        break;
    }
    case 3:
        if (func_07C8B0(object, 0)) {
            Turret *core;

            boss->core_A4->info_54->ready_20 = 1;
            core = boss->core_A4;
            Copy(&core->matrix.pos, &core->info_54->anchor_0C->positions_04[1]);
            core->action_45 = 2;
            core->timer_70 = 0.0f;
            func_19FDD0(object, 4);
        }
        break;
    case 4:
        if (func_07C8B0(object, 0)) {
            func_087C40(2);
            boss->next_9E = 6;
            func_19FDD0(object, 5);
            object->flags_64 &= ~0x400;
        }
        break;
    case 5:
        func_1A1698(object, &hero);
        if (func_1A1790(object)) {
            if (func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC) >= 0.96f)
                func_19FDD0(object, boss->next_9E);
        }
        break;
    case 6: {
        Vec4 toward;

        FlatSub(&toward, &hero, &object->matrix.pos);
        if (FlatDot(&toward, &toward) <= 50.0f)
            func_19FDD0(object, 9);
        else if (func_07C8B0(object, 0))
            func_19FDD0(object, 7);
        break;
    }
    case 7:
        if (func_07C8B0(object, 0))
            func_19FDD0(object, 9);
        else
            func_1A2218(object, &hero, 50.0f);
        break;
    case 8:
        if (boss->timer_0C >= 6.0f) {
            boss->next_9E = 8;
            func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
            func_19FDD0(object, 35);
            break;
        }
        func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC);
        if (func_07C8B0(object, 0)) {
            func_19FDD0(object, 9);
            break;
        }
        /* The swing already hits while the walk goes on. */
    case 9: {
        Vec4 toward;
        Vec4 tip;
        Vec4 last;

        Sub(&toward, &hero, &object->matrix.pos);
        func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC);
        func_124060(&tip, object, &boss->tip_00);
        func_124060(&last, object, &boss->axis_40);
        if (func_07C888(object) <= 0.5f) {
            Capsule capsule;
            Vec4 sphere;
            Vec4 swing;
            float length;

            Copy(&capsule.start_00, &object->matrix.pos);
            Copy(&capsule.end_0C, &tip);
            Sub(&capsule.axis_18, &capsule.end_0C, &capsule.start_00);
            capsule.start_radius_24 = capsule.end_radius_28 = 1.0f;
            Copy(&sphere, &hero);
            sphere.y += 1.0f;
            sphere.w = 1.0f;
            Sub(&swing, &tip, &last);
            length = NormalizeLength(&swing);
            if (boss->arm_A8)
                func_1A2EB0(1.0f, boss->arm_A8, &tip);
            if (boss->arm_AC)
                func_1A2EB0(1.0f, boss->arm_AC, &tip);
            Vec4 contact = D_0023F340;
            if (func_10E9F0(&capsule, &sphere, &contact, 0))
                func_039E80(GetTuning(1), 2, 2, &contact, object, object);
            else if (!IsZero(length) && HitsPlayer(&tip, &swing, length))
                func_039E80(GetTuning(1), 2, 2, &tip, 0, object);
        }
        if (func_07C8B0(object, 0)) {
            Vec2 heading;
            float k = 1.0f / Sqrt(toward.x * toward.x + toward.z * toward.z);

            heading.x = k * toward.x;
            heading.y = k * toward.z;
            if (object->matrix.forward.x * heading.x + object->matrix.forward.z * heading.y < 0.96f) {
                func_19FDD0(object, 5);
                boss->next_9E = 6;
            } else if (toward.x * toward.x + toward.z * toward.z >= 50.0f) {
                boss->next_9E = 6;
                func_19FDD0(object, 5);
            } else {
                func_19FDD0(object, 8);
            }
        }
        break;
    }
    case 10:
        if (func_07C8B0(object, 0)) {
            object->animator_48->speed_08 = 1.0f;
            func_19FDD0(object, 11);
        }
        break;
    case 11: {
        /* Even steps fire a shot, odd steps wait for the end of the animation. */
        unsigned char step = boss->step_B0 < 2 ? boss->step_B0 : boss->step_B0 % 2;

        if (step == 0) {
            if (func_07C888(object) >= 0.13333334f) {
                func_1A1EB8(object);
                boss->step_B0++;
            }
        } else if (func_07C8B0(object, 0)) {
            boss->step_B0++;
            if (boss->step_B0 >= 6) {
                object->animator_48->speed_08 = 1.0f;
                func_19FDD0(object, boss->next_9E);
            } else {
                func_07CB08(object, 1, 0.2f, 0, 1, 0.0f);
                object->animator_48->speed_08 = boss->pace_98 * 1.5f;
            }
        }
        break;
    }
    case 12:
        if (func_07C8B0(object, 0))
            func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        if (!func_02FF60(D_00226740, &boss->mover_50, object, D_0023F8A0, 0))
            func_19FDD0(object, 13);
        break;
    case 13: {
        Turret *part = boss->parts_B8[boss->part_9C];

        func_013898(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, &part->matrix.forward, D_0023F8AC);
        func_1A1698(object, &part->matrix.forward);
        if (FlatDot(&object->matrix.forward, &part->matrix.forward) >= 0.97f)
            func_19FDD0(object, 14);
        break;
    }
    case 14:
        if (func_07C888(object) >= 2.5f && !boss->held_B2) {
            Turret *part;
            Vec4 front;
            Vec4 back;
            Vec4 direction;
            unsigned int i;

            boss->held_B2 = 1;
            part = boss->parts_B8[boss->part_9C];
            AddScaled(&front, &part->matrix.pos, &part->matrix.right, 3.3f);
            AddScaled(&back, &part->matrix.pos, &part->matrix.right, -3.4f);
            front.y += 1.0f;
            back.y += 1.0f;
            Negate(&direction, &part->matrix.right);
            direction.w = 1.0f;
            for (i = 0; i < D_0023F840.count_00; i++) {
                Vec4 velocity;
                float speed = RandomRange(D_0023F840.speed_min_18, D_0023F840.speed_max_1C);

                RandomDirection(&velocity);
                func_0DC028(0, &front, &velocity, speed, D_0023F840.length_20, D_0023F840.width_24, D_0023F840.color_10, D_0023F840.end_color_14,
                            D_0023F840.shrink_28, D_0023F840.life_2C, D_0023F840.mode_38, D_0023F840.scale_34, D_0023F840.style_39, 0);
            }
            Copy(&direction, &part->matrix.right);
            for (i = 0; i < D_0023F840.count_00; i++) {
                Vec4 velocity;
                float speed = RandomRange(D_0023F840.speed_min_18, D_0023F840.speed_max_1C);

                RandomDirection(&velocity);
                func_0DC028(0, &back, &velocity, speed, D_0023F840.length_20, D_0023F840.width_24, D_0023F840.color_10, D_0023F840.end_color_14,
                            D_0023F840.shrink_28, D_0023F840.life_2C, D_0023F840.mode_38, D_0023F840.scale_34, D_0023F840.style_39, 0);
            }
            node->glow_08 = 75.0f;
            Copy(&node->glow_position_0C, &part->matrix.pos);
        }
        if (func_07C8B0(object, 0))
            func_19FDD0(object, 15);
        break;
    case 15:
        if (func_07C888(object) >= 0.3f && IsZero(object->timer_70))
            object->timer_70 = 1.0f;
        if (func_07C8B0(object, 0))
            func_19FDD0(object, 17);
        else
            func_1A2218(object, &hero, 64.0f);
        break;
    case 16: {
        float time = func_07C888(object);

        if (time >= 0.16666667f && time <= 0.6333333f) {
            if (func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC) > 0.9f)
                func_19FDD0(object, 17);
        }
        break;
    }
    case 17:
        if (boss->timer_0C >= 6.0f) {
            boss->next_9E = 16;
            func_07CB08(object, 17, 0.125f, 0, 1, 0.0f);
            func_19FDD0(object, 35);
        } else {
            Vec4 toward;
            Vec4 offset; /* stored and never read */
            Vec4 sphere;
            Capsule capsule;
            Turret *part;
            float distance;
            float time;

            Sub(&toward, &hero, &object->matrix.pos);
            distance = FlatDot(&toward, &toward);
            func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC);
            part = boss->parts_B8[boss->part_9C];
            FlatSub(&offset, &hero, &boss->muzzle_20);
            Copy(&sphere, &hero);
            sphere.y += 1.0f;
            sphere.w = 1.0f;
            Copy(&capsule.start_00, &boss->muzzle_20);
            AddScaled(&capsule.start_00, &part->matrix.right, -3.5f);
            Scale(&capsule.axis_18, &part->matrix.right, 8.0f);
            Add(&capsule.end_0C, &capsule.start_00, &capsule.axis_18);
            capsule.start_radius_24 = 0.25f;
            capsule.end_radius_28 = 0.25f;
            time = func_07C888(object);
            if (time >= 1.1333333f)
                object->animator_48->speed_08 = boss->pace_98 * 0.75f;
            if (boss->step_B0 == 0 && time >= 0.6f)
                boss->step_B0 = 1;
            if (time >= 0.76666665f && time <= 1.1333333f) {
                if (boss->arm_A8)
                    func_1A2F68(boss->arm_A8, &capsule);
                if (boss->arm_AC)
                    func_1A2F68(boss->arm_AC, &capsule);
                Vec4 contact = D_0023F340;
                if (func_10E9F0(&capsule, &sphere, &contact, 0))
                    func_039E80(GetTuning(1), 2, 3, &contact, object, object);
            }
            if (time >= 0.8666667f && time <= 1.1666666f) {
                Vec4 contact;
                Hit hit;

                if (func_01F680(&contact, &hit, &capsule.end_0C, 0.35f, 0, 0, 0) != 0.0f && hit.kind_14 == 1) {
                    unsigned int i;

                    node->glow_08 = RandomRange(50.0f, 100.0f);
                    Copy(&node->glow_position_0C, &contact);
                    if (boss->step_B0 == 1)
                        boss->step_B0 = 2;
                    for (i = 0; i < 6; i++) {
                        Vec4 velocity;

                        RandomDirection(&velocity);
                        velocity.y = Abs(velocity.y);
                        func_0DC028(0, &contact, &velocity, 0.7f, 3.0f, 0.1f, D_0023F840.color_10, D_0023F840.end_color_14, 0.003f, 0.3f, 0, 1.0f, 3, 0);
                    }
                }
            }
            if (func_07C8B0(object, 0)) {
                object->animator_48->speed_08 = 0.75f;
                if (distance > 64.0f) {
                    func_19FDD0(object, 15);
                } else {
                    Vec4 heading;

                    func_01A0B0(&heading);
                    FlatSub(&heading, &heading, &object->matrix.pos);
                    FlatNormalize(&heading);
                    if (FlatDot(&heading, &object->matrix.forward) < 0.9f)
                        func_19FDD0(object, 16);
                    else
                        boss->step_B0 = 1;
                }
            }
        }
        break;
    case 18:
        if (func_07C888(object) >= 0.76666665f) {
            Vec4 target;
            Segment segment;
            Turret *part = boss->parts_B8[boss->part_9C];

            Copy(&target, &hero);
            target.y += 2.0f;
            Sub(&boss->axis_40, &target, &part->matrix.pos);
            Normalize(&boss->axis_40);
            boss->flown_90 = 1.0f;
            Copy(&segment.start_00, &part->matrix.pos);
            Scale(&segment.axis_18, &boss->axis_40, 80.0f);
            Add(&segment.end_0C, &segment.start_00, &segment.axis_18);
            func_10FA38(&segment, &boss->range_94);
            boss->range_94 *= 80.0f;
            boss->held_B2 = 0;
            boss->next_9E = 20;
            func_19FDD0(object, 10);
            func_1A1FF0(object);
        }
        break;
    case 19:
        if (!func_1A25C0(object)) {
            float time = func_07C888(object);

            if (boss->step_B0 && time >= 1.35f)
                boss->step_B0 = 0;
            if (func_07C8B0(object, 0)) {
                if (object->phase_46 == 3 && func_1A1F98(object)) {
                    func_19FDD0(object, 11);
                    break;
                }
                func_19FDD0(object, boss->next_9E);
            }
            func_1A1D18(object);
        }
        break;
    case 27:
        if (func_07C8B0(object, 0))
            func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        if (!func_02FF60(D_00226740, &boss->mover_50, object, D_0023F8A0, 0))
            func_19FDD0(object, 28);
        break;
    case 28:
        if (func_1A1790(object))
            func_013898(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, &D_0023F7A8[boss->side_9F], D_0023F8AC);
        func_1A1698(object, &D_0023F7A8[boss->side_9F]);
        if (IsZero(FlatDot(&object->matrix.forward, &D_0023F7A8[boss->side_9F]) - 1.0f))
            func_19FDD0(object, 29);
        break;
    case 29: {
        float time = func_07C888(object);

        if (time >= 0.43333334f) {
            float phase = time - 0.43333334f;

            if (phase != 0.0f)
                phase /= func_07C808(object, 10) - 0.43333334f;
            object->matrix.pos.y = EASE(phase, 16.2f, 20.0f);
        }
        if (func_07C8B0(object, 0))
            func_19FDD0(object, 30);
        break;
    }
    case 30: {
        float step;
        float time;

        if (func_07C8B0(object, 0)) {
            boss->step_B0++;
            if (boss->step_B0 == 2) {
                object->flags_64 &= ~0x400;
                func_19FDD0(object, 31);
            }
        }
        step = 0.0f;
        time = func_07C888(object);
        if (time >= 0.0f && time <= 0.43333334f)
            step = boss->flown_90 - boss->tip_00.z;
        else if (time >= 0.8333333f && time <= 1.3666667f)
            step = boss->range_94 - boss->point_10.z;
        if (step != 0.0f) {
            Vec4 move;

            FlatScaleTo(&move, &object->matrix.forward, step);
            FlatAdd(&object->matrix.pos, &move);
        }
        boss->flown_90 = boss->tip_00.z;
        boss->range_94 = boss->point_10.z;
        break;
    }
    case 31: {
        float phase;

        object->timer_70 += elapsed;
        if (object->timer_70 >= 0.1f)
            func_19FDD0(object, 32);
        phase = object->timer_70 / 0.1f;
        object->matrix.pos.y = phase * (16.2f - 20.0f) + 20.0f;
        break;
    }
    case 32:
        if (func_07C8B0(object, 0)) {
            func_19FDD0(object, 20);
            func_1A1C28(object);
        }
        break;
    case 20: {
        Vec4 target;

        if (func_07C8B0(object, 0))
            func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        Set(&target, boss->mover_50.target.x, 0.0f, boss->mover_50.target.y, 1.0f);
        if (func_1A2218(object, &target, 0.1f))
            func_19FDD0(object, 21);
        func_1A25C0(object);
        break;
    }
    case 21:
        if (!func_1A25C0(object)) {
            func_013898(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, &D_0023F7A8[boss->side_9F], D_0023F8DC);
            if (FlatDot(&object->matrix.forward, &D_0023F7A8[boss->side_9F]) > 0.99f) {
                func_19FDD0(object, 22);
            } else {
                func_1A1698(object, &D_0023F7A8[boss->side_9F]);
                func_1A1D18(object);
            }
        }
        break;
    case 22:
        if (!func_1A25C0(object)) {
            Vec4 muzzle;
            Turret *turret;

            func_124060(&muzzle, object, &boss->muzzle_20);
            turret = GetSelected(boss);
            if (!boss->arrived_B1) {
                Vec4 offset;

                Sub(&offset, &turret->matrix.pos, &muzzle);
                if (LengthSquared(&offset) < 3.0f) {
                    func_1A62A8(turret);
                    boss->arrived_B1 = 1;
                }
            }
            if (func_07C8B0(object, 0)) {
                Vec4 heading;

                func_01A0B0(&heading);
                FlatSub(&heading, &heading, &object->matrix.pos);
                FlatNormalize(&heading);
                if (FlatDot(&heading, &object->matrix.forward) > 0.9f) {
                    object->animator_48->speed_08 = 1.0f;
                    func_19FDD0(object, 24);
                } else {
                    object->animator_48->speed_08 = 1.0f;
                    func_19FDD0(object, 23);
                }
                break;
            }
            func_1A1D18(object);
        }
        break;
    case 23:
        if (!func_1A1D18(object)) {
            float time = func_07C888(object);

            if (time >= 0.16666667f && time <= 0.6333333f) {
                if (func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC) > 0.9f)
                    func_19FDD0(object, 24);
            }
        }
        break;
    case 24: {
        Turret *turret = GetSelected(boss);

        if (boss->arrived_B1 && func_07C888(object) >= 0.13333334f) {
            func_1A62E0(turret);
            func_1A5B68(turret);
            boss->arrived_B1 = 0;
            func_1A1C28(object);
        }
        if (func_07C8B0(object, 0)) {
            if (object->phase_46 == 3 && func_1A1F98(object))
                break;
            func_19FDD0(object, 25);
            break;
        }
        func_1A1D18(object);
        break;
    }
    case 25:
        object->timer_70 += elapsed;
        if (object->timer_70 >= 4.0f - boss->pace_98 * 4.0f) {
            Vec2 heading;

            if (object->phase_46 == 3 && func_1A1F98(object))
                break;
            FlatSub(&heading, &D_0023F7A8[boss->side_9F], &object->matrix.pos);
            Normalize(&heading);
            if (heading.x * object->matrix.forward.x + heading.y * object->matrix.forward.z > 0.9f)
                func_19FDD0(object, 22);
            else
                func_19FDD0(object, 21);
            break;
        }
        func_1A1D18(object);
        break;
    case 34: {
        Vec4 heading;

        Copy4(&heading, &D_00230D68);
        heading.x = boss->mover_50.target.x - object->matrix.pos.x;
        heading.z = boss->mover_50.target.y - object->matrix.pos.z;
        Normalize(&heading);
        func_1A1698(object, &heading);
        func_013898(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, &heading, D_0023F8DC);
        if (FlatDot(&object->matrix.forward, &heading) > 0.99f)
            func_19FDD0(object, 22);
        break;
    }
    case 36: {
        Vec4 target;
        float time;

        func_03A3C0(0);
        if (boss->held_B2)
            boss->parts_B8[boss->part_9C]->shown_53 &= ~1;
        SetNodeFlag(node, 8);
        if (object->matrix.pos.y > 16.2f && boss->step_B0) {
            if (func_014000(&object->matrix.pos, &boss->axis_40, 0x38, 0, 0.5f, 0.003f)) {
                boss->step_B0 = 0;
                object->matrix.pos.y = 16.2f;
            }
        }
        ClearNodeFlag(node, 8);
        object->timer_70 += elapsed;
        time = object->timer_70 / 0.6666667f;
        if (time <= 1.0f) {
            float height = EASE(time, 5.9f, 15.99f);

            boss->right_88->matrix.pos.y = height;
            if (boss->cover_B4)
                boss->cover_B4->matrix.pos.y = boss->right_88->matrix.pos.y + 1.0f;
            if (boss->cover_144)
                boss->cover_144->matrix.pos.y = boss->right_88->matrix.pos.y + 1.0f;
        }
        Copy4(&target, &object->matrix.pos);
        target.y += 2.0f;
        LookAt(&D_003B1FD8, &target, &D_00230D88);
        ResetColumn(&D_003B1FD8);
        if (func_07C8B0(object, 0)) {
            Turret *core;
            Matrix *camera = &D_003B1FD8;
            unsigned int i;

            object->action_45 = 38;
            func_087C40(2);
            object->timer_70 = 0.0f;
            core = boss->core_A4;
            Copy(&core->matrix.pos, &core->info_54->anchor_0C->positions_04[0]);
            core->action_45 = 1;
            core->timer_70 = 0.0f;
            Copy(&camera->pos, &boss->lift_80->matrix.pos);
            camera->pos.y += 5.0f;
            camera->pos.z -= 10.0f;
            Negate(&camera->right, &D_00230DA8);
            Copy(&camera->up, &D_00230D88);
            Negate(&camera->forward, &D_00230D98);
            for (i = 0; i < 6; i++) {
                func_1A6288(boss->turrets_E0[0][i]);
                func_1A6288(boss->turrets_E0[1][i]);
            }
        }
        break;
    }
    case 26: {
        Vec4 toward;
        Vec4 tip;
        Vec4 last;

        Sub(&toward, &hero, &object->matrix.pos);
        func_013728(object, &boss->mover_50.velocity.x, &boss->mover_50.velocity.y, D_0023F8DC);
        func_124060(&tip, object, &boss->tip_00);
        func_124060(&last, object, &boss->axis_40);
        if (func_07C888(object) <= 0.5f) {
            Capsule capsule;
            Vec4 sphere;
            Vec4 swing;
            float length;

            Copy(&capsule.start_00, &object->matrix.pos);
            Copy(&capsule.end_0C, &tip);
            Sub(&capsule.axis_18, &capsule.end_0C, &capsule.start_00);
            capsule.start_radius_24 = capsule.end_radius_28 = 1.0f;
            Copy(&sphere, &hero);
            sphere.y += 1.0f;
            sphere.w = 1.0f;
            Sub(&swing, &tip, &last);
            length = NormalizeLength(&swing);
            if (func_10E9F0(&capsule, &sphere, 0, 0) || (!IsZero(length) && HitsPlayer(&tip, &swing, length)))
                func_039E80(GetTuning(1), 2, 2, boss, object, object);
        }
        if (!func_1A1D18(object)) {
            if (func_07C8B0(object, 0)) {
                func_1A1C28(object);
                func_19FDD0(object, 21);
            }
        }
        break;
    }
    case 35: {
        Vec4 *side = func_01A0F0();
        float offset = boss->mirrored_B3 ? -5.0f : 5.0f;
        Vec4 target;

        AddScaled(&target, &hero, side, offset); /* the point is computed and not used */
        if (func_1A2218(object, &boss->point_10, 0.1f))
            func_19FDD0(object, boss->next_9E);
        break;
    }
    case 37:
        func_073D68(object, D_00228298);
        return;
    case 38:
        object->timer_70 += (1.0f / 25.0f);
        if (object->timer_70 >= 2.0f) {
            func_03A360(1);
            func_001088(0, D_00003030, 0);
            func_073D08(object);
            func_0741B8(object);
            func_074E18(object);
            object->animator_48->pose_update_DC = D_001A2908;
            object->action_45 = 37;
        }
        return;
    }

    func_1A0DE8(object);
    RefreshNode(object);
    if (node->glow_08 >= 0.001f) {
        func_08C940(&node->glow_position_0C, 0xFF7FCCFF, node->glow_08);
        node->glow_08 -= 14.4f;
    }
    boss->pace_98 = func_1A26B8(object);
}
