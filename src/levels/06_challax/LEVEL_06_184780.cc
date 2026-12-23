/* RAC5 role
 * Symbol: func_184780
 * Name: MedicBot_Update
 * Kind: descriptive
 * Subsystem: Actors / Medic bot
 * Confidence: high
 * Behavior: Runs one frame of a medic bot. The first five states prepare it
 *   once: it rebases its references, takes a place on its spawn path or its
 *   route, stores a home point and heading and files itself in the collision
 *   grid; in the carrier variant it also finds the handler of the linked
 *   object and spawns a shield around that object. Later states walk a path,
 *   wait, chase the player and fire the beam in three steps, tow the linked
 *   object with the beam, or walk home and turn to the stored heading. The hit
 *   state restores the saved state once its animation ends. A bot that is
 *   still in a trigger list is moved into the collision grid at the end.
 * Evidence: The function is the update slot of the class MedicBot, and
 *   func_1860B0 is its state change function with the same state numbers. The
 *   spawned class 0xE45D493A is MedicBotShield. func_186408 tests whether the
 *   player can be attacked, func_1870E0 and func_186A50 trace and draw the
 *   beam, func_187690 lays the tow beam and func_187558 steps the towed
 *   object. The table D_002122F8 holds a step function, a release function, a
 *   class number and a radius for each kind of object.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x184780; one complete USA placement
 */

/* LEVEL_06.REL:0x184780 */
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

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Matrix {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x34 - 0x18];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x24 - 0x8];
    unsigned int id_24;
    char pad_28[0x3F - 0x28];
    unsigned char kind_3F;
} Class;

typedef struct Path {
    char pad_00[4];
    Vec4 *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct Slot {
    char pad_00[0x18];
    unsigned char flags_18;
    char pad_19[3];
} Slot;

typedef struct Owner {
    char pad_00[0x58];
    Slot *slots_58;
} Owner;

typedef struct TriggerVolume TriggerVolume;

typedef struct Config {
    Vec2 target_00;
    float speed_08;
    float speed_0C;
    TriggerVolume *volume_10;
    char pad_14[0x2C - 0x14];
    Owner *owner_2C;
    char pad_30[8];
    Path *path_38;
    Path *path_3C;
    TriggerVolume *volume_40;
    Object *held_44;
} Config;

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xA];
    unsigned char mode_0E;
    unsigned char region_0F;
    Object *owner_10;
    struct Link *previous_14;
} Link;

typedef struct Beam {
    char pad_00[5];
    unsigned char hidden_05;
} Beam;

typedef struct State {
    Link link_00;
    char pad_18[0x74 - 0x18];
    Vec2 home_74;
    Vec2 heading_7C;
    char pad_84[0x94 - 0x84];
    Beam *beam_94;
    char pad_98[0xA4 - 0x98];
    char *effect_A4;
    float *setting_A8;
    Object *shield_AC;
    float length_B0;
    char pad_B4[0xC0 - 0xB4];
    Vec3 target_C0;
    float elapsed_CC;
    float growth_D0;
    unsigned char next_D4;
    unsigned char resume_D5;
    unsigned char slot_D6;
    unsigned char point_D7;
    char pad_D8;
    signed char kind_D9;
    unsigned char mode_DA;
} State;

typedef struct ShieldState {
    Object *held_00;
    Object *owner_04;
    float radius_08;
} ShieldState;

struct Object {
    Matrix matrix_00;
    Class *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    unsigned char step_46;
    char pad_47[0x54 - 0x47];
    Config *config_54;
    union {
        State *state;
        ShieldState *shield;
    } data_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct Definition {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x44 - 0x28];
} Definition;

typedef struct Catalog {
    char pad_00[0x34];
    Definition *definitions_34;
    unsigned int count_38;
} Catalog;

typedef struct Handler {
    int (*locate_00)(Object *object, float *offset);
    void (*release_04)(Object *object);
    unsigned int id_08;
    float radius_0C;
} Handler;

typedef struct Color {
    unsigned char c[4];
} Color;

typedef struct Hit {
    char pad_00[0x18];
} Hit;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern "C" {
extern Catalog *D_001F5990;
extern char *D_001F5994;
extern float D_001FC6C0;
extern Vec3 D_00206D08;
extern float D_00212260[];
extern float D_0021226C[];
extern float D_00212290[];
extern float D_0021229C[];
extern float D_002122C0[];
extern Color D_002122F0;
extern Handler D_002122F8[2];
extern Grid D_0021C478[];

extern float sqrtf(float value);
extern float fabsf(float value);
extern float func_0135E0(Object *object, float *turn_speed, float *tilt_speed, const Vec4 *target, const float *setting);
extern void func_013930(Object *object, Vec4 *speed, Vec4 *direction, const float *setting, const Vec3 *up);
extern void func_018B30(Vec4 *position);
extern Vec3 *func_018B60(void);
extern int func_02E2E0(float amount, Config *config, Object *object, const float *setting, unsigned int flags);
extern int func_02F648(Config *config, Object *object, const float *setting, Path *path, unsigned char *index, Color color, int flags);
extern Object *func_076150(Definition *definition, unsigned int key, Matrix *matrix, int flags);
extern void func_076268(Object *object, int notify);
extern float func_076688(void *object);
extern int func_0766B0(void *object, int mode);
extern void func_076908(Object *object, unsigned int animation, float blend, int c, int d, float start);
extern int func_076A20(Object *object);
extern void func_07A718(char *record);
extern int func_07B530(Vec4 *low, Vec4 *high, Object *object);
extern int func_07D818(const TriggerVolume *volume, const float *point);
extern void func_08E1C0(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_1860B0(Object *object, int state);
extern int func_186408(Object *object);
extern int func_186998(Object *object);
extern void func_186A50(Object *object, Hit *hit);
extern void func_1870E0(Object *object, Hit *hit);
extern void func_187528(Object *object);
extern int func_187558(Object *object);
extern void func_187690(Object *object);
extern int func_187AE0(Object *object, int resume);
extern float func_187DF8(void);
}

static inline void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Flatten(Vec2 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->z;
}

static inline void CopyFlat(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static inline void SubFlat(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static inline void SubToFlat(Vec2 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->z - b->z;
}

static inline void OffsetFlat(Vec2 *d, const Vec2 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->z;
}

static inline void Set4(Vec4 *d, float x, float y, float z, float w)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

static inline void Sub3(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float Dot3(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float DistanceSquared(const Vec4 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void Cross3(Vec4 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline void Normalize3(Vec4 *v)
{
    float square = Dot3(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void CompleteBasis(Object *object)
{
    Normalize3(&object->matrix_00.forward);
    Cross3(&object->matrix_00.side, &D_00206D08, (Vec3 *)&object->matrix_00.forward);
    object->matrix_00.side.w = 0.0f;
    Normalize3(&object->matrix_00.side);
    Cross3(&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward, (Vec3 *)&object->matrix_00.side);
    object->matrix_00.up.w = 0.0f;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->side.x = s->side.x;
    d->side.y = s->side.y;
    d->side.z = s->side.z;
    d->side.w = s->side.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->position.x = s->position.x;
    d->position.y = s->position.y;
    d->position.z = s->position.z;
    d->position.w = s->position.w;
}

template <class T> static inline int Relocate(T **slot)
{
    int offset = (int)*slot;

    if (offset == 0)
        return 0;
    *slot = (T *)(D_001F5994 + offset);
    return 1;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return ((unsigned int)object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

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

static inline void Insert(Link *link, int region, Vec4 *low, Vec4 *high, unsigned int flags)
{
    link->region_0F = region;
    func_08E1C0(&D_0021C478[region], link, low, high, flags);
}

static inline void InsertLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07B530(&low, &high, link->owner_10))
        Insert(link, SelectGrid(high.x - low.x, high.z - low.z), &low, &high, flags);
}

static inline void Unlink(Link *link)
{
    if (link->previous_14 != 0) {
        link->previous_14->next_00 = link->next_00;
        if (link->next_00 != 0)
            link->next_00->previous_14 = link->previous_14;
        link->previous_14 = 0;
    }
}

static inline void Relink(Link *link, Vec4 *low, Vec4 *high, int region, unsigned int flags)
{
    Unlink(link);
    Insert(link, region, low, high, flags);
}

static inline void MoveLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07B530(&low, &high, link->owner_10)) {
        Relink(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    } else {
        Unlink(link);
    }
}

static inline Definition *FindDefinition(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F5990->count_38; i++) {
        if (D_001F5990->definitions_34[i].id_24 == id)
            return &D_001F5990->definitions_34[i];
    }
    return 0;
}

static inline Object *Spawn(unsigned int id, Matrix *matrix)
{
    Definition *definition = FindDefinition(id);

    if (definition == 0)
        return 0;
    return func_076150(definition, id, matrix, 0xFF);
}

static inline void MarkSlot(Owner *owner, int index)
{
    Slot *slot = owner->slots_58;

    slot += index;
    slot->flags_18 |= 4;
}

static inline void SaveHome(State *state, Object *object)
{
    Flatten(&state->home_74, &object->matrix_00.position);
    Flatten(&state->heading_7C, &object->matrix_00.forward);
}

static inline void ReleaseEffect(char **effect)
{
    if (*effect != 0)
        func_07A718(*effect);
    *effect = 0;
}

extern "C" void func_184780(Object *object, float delta)
{
    State *state = object->data_58.state;
    Config *config = object->config_54;

    state->mode_DA = 0;
    state->elapsed_CC += delta;
    if (object->state_45 < 5)
        func_187AE0(object, config->held_44 == 0);
    switch (object->state_45) {
    case 0:
        SaveHome(state, object);
        InsertLink(&state->link_00, GetRegionFlags(object) | 0x1010);
        func_1860B0(object, 8);
        break;
    case 1: {
        Path *path;

        if (!Relocate(&config->path_38) || !Relocate(&config->volume_40)) {
            func_076268(object, 1);
            return;
        }
        path = config->path_38;
        CopyFlat(&object->matrix_00.position, &path->points_04[0]);
        SubFlat(&object->matrix_00.forward, &path->points_04[1], &path->points_04[0]);
        object->matrix_00.forward.y = object->matrix_00.forward.w = 0.0f;
        CompleteBasis(object);
        Flatten(&state->home_74, &path->points_04[path->count_14 - 1]);
        SubToFlat(&state->heading_7C, &path->points_04[path->count_14 - 1], &path->points_04[path->count_14 - 2]);
        InsertLink(&state->link_00, GetRegionFlags(object) | 0x1010);
        func_1860B0(object, 6);
        break;
    }
    case 2: {
        Path *path = config->path_3C;

        if (path == 0) {
            func_076268(object, 1);
            return;
        }
        CopyFlat(&object->matrix_00.position, &path->points_04[0]);
        SubFlat(&object->matrix_00.forward, &path->points_04[1], &path->points_04[0]);
        object->matrix_00.forward.y = object->matrix_00.forward.w = 0.0f;
        CompleteBasis(object);
        SaveHome(state, object);
        InsertLink(&state->link_00, GetRegionFlags(object) | 0x1010);
        break;
    }
    case 4: {
        Object *held;
        Object *shield;
        ShieldState *shield_state;
        Handler *handler;
        Matrix matrix;
        unsigned int i;

        if (config->owner_2C != 0)
            MarkSlot(config->owner_2C, state->slot_D6);
        held = config->held_44;
        if (held == 0) {
            func_1860B0(object, 9);
            return;
        }
        state->kind_D9 = -1;
        handler = 0;
        for (i = 0; i < 2; i++) {
            if (D_002122F8[i].id_08 == held->class_40->id_24) {
                state->kind_D9 = i;
                handler = &D_002122F8[i];
                break;
            }
        }
        if (state->kind_D9 == -1) {
            func_076268(object, 1);
            return;
        }
        CopyMatrix(&matrix, &held->matrix_00);
        shield = Spawn(0xE45D493A, &matrix);
        if (shield == 0) {
            func_076268(object, 1);
            return;
        }
        shield_state = shield->data_58.shield;
        shield_state->radius_08 = handler->radius_0C;
        shield_state->held_00 = held;
        shield_state->owner_04 = object;
        state->shield_AC = shield;
        SaveHome(state, object);
        if (func_07D818(config->volume_10, &object->matrix_00.position.x) && state->link_00.previous_14 == 0)
            InsertLink(&state->link_00, GetRegionFlags(object) | 0x1010);
        func_1860B0(object, 13);
        break;
    }
    case 3:
    case 5:
        break;
    case 6:
        if (object->step_46 == 0) {
            Vec4 point;

            func_018B30(&point);
            if (config->volume_40 != 0 && func_07D818(config->volume_40, &point.x))
                object->step_46 = 1;
        } else {
            if (func_02F648(config, object, D_00212260, config->path_38, &state->point_D7, D_002122F0, 0x40)) {
                state->point_D7 = 0;
                func_1860B0(object, state->next_D4);
            } else if (config->held_44 == 0) {
                if (DistanceSquared(&object->matrix_00.position, func_018B60()) < 4.0f) {
                    state->point_D7 = 0;
                    func_1860B0(object, state->next_D4);
                }
            }
        }
        break;
    case 7:
        if (func_186408(object)) {
            func_1860B0(object, 9);
        } else if (func_02F648(config, object, D_00212260, config->path_3C, &state->point_D7, D_002122F0, 0)) {
            state->point_D7 = 0;
        }
        break;
    case 8:
        if (func_186408(object))
            func_1860B0(object, 9);
        break;
    case 9:
        if (func_0766B0(object, 0))
            func_1860B0(object, func_186998(object));
        break;
    case 10: {
        Vec4 point;

        func_018B30(&point);
        Flatten(&config->target_00, &point);
        if (func_02E2E0(D_001FC6C0, config, object, D_002122C0, 0) == 2)
            func_1860B0(object, 14);
        else
            func_1860B0(object, func_186998(object));
        break;
    }
    case 11:
        state->mode_DA = 1;
        if (!func_186408(object)) {
            func_1860B0(object, 14);
            return;
        }
        if (object->step_46 == 0) {
            Vec4 point;

            func_018B30(&point);
            if (func_0135E0(object, &config->speed_08, &config->speed_0C, &point, D_0021229C) >= 0.99f) {
                func_076908(object, 3, 0.125f, 0, 1, 0.0f);
                object->step_46 = 1;
            }
        } else if (object->step_46 == 1) {
            float time = func_076688(object);

            if (time >= 0.6f && time <= 1.4333333f) {
                Hit hit;

                func_1870E0(object, &hit);
                func_186A50(object, &hit);
                return;
            }
            func_187528(object);
            if (func_0766B0(object, 1)) {
                Vec4 offset;

                ReleaseEffect(&state->effect_A4);
                state->growth_D0 = 0.0f;
                state->length_B0 = 25.0f;
                Copy3(&state->target_C0, func_018B60());
                state->target_C0.y = object->matrix_00.position.y + 1.2f;
                func_018B30(&offset);
                Sub3(&offset, &offset, &object->matrix_00.position);
                if (Dot3(&offset, &offset) > 100.0f) {
                    func_1860B0(object, 10);
                } else {
                    object->timer_70 = 0.0f;
                    object->step_46 = 2;
                    func_076908(object, 0, 0.125f, 0, 1, object->timer_70);
                }
            }
        } else if (object->step_46 == 2) {
            Vec4 point;
            Vec4 offset;

            object->timer_70 += 0.033333335f;
            func_018B30(&point);
            Sub3(&offset, &point, &object->matrix_00.position);
            func_0135E0(object, &config->speed_08, &config->speed_0C, &point, D_0021229C);
            if (object->timer_70 >= func_187DF8()) {
                Normalize3(&offset);
                if (offset.x * object->matrix_00.forward.x + offset.z * object->matrix_00.forward.z <= 0.99f) {
                    object->step_46 = 0;
                } else {
                    func_076908(object, 3, 0.125f, 0, 1, 0.0f);
                    object->step_46 = 1;
                }
            }
        }
        break;
    case 12:
        if (!func_186408(object)) {
            func_1860B0(object, 14);
            return;
        }
        if (func_0766B0(object, 0))
            func_1860B0(object, func_186998(object));
        break;
    case 13: {
        int outside = 0;

        state->mode_DA = 2;
        config->held_44->flags_64 |= 0x400;
        if (!func_07D818(config->volume_10, &object->matrix_00.position.x)) {
            if (state->link_00.previous_14 == 0)
                InsertLink(&state->link_00, GetRegionFlags(object) | 0x1010);
            outside = 1;
        }
        if (object->step_46 == 0) {
            if (!state->beam_94->hidden_05)
                func_187690(object);
            if (func_186408(object)) {
                object->step_46 = 1;
                func_076908(object, 0, 0.125f, 0, 1, 0.0f);
            }
        } else if (object->step_46 == 1) {
            if (func_187558(object)) {
                if (!state->beam_94->hidden_05)
                    func_187690(object);
                if (func_02E2E0(D_001FC6C0, config, object, D_00212290, outside) == 0) {
                    object->step_46 = 2;
                    state->shield_AC->flags_64 &= ~0x20;
                    state->shield_AC->flags_64 &= ~0x10;
                }
            }
        } else if (object->step_46 == 2) {
            if (func_187558(object)) {
                if (func_02E2E0(D_001FC6C0, config, object, state->setting_A8, outside) == 1) {
                    func_187690(object);
                } else {
                    object->step_46 = 3;
                    func_076908(object, 0, 0.125f, 0, 1, 0.0f);
                }
            }
        } else {
            if (func_187558(object)) {
                Vec2 offset;

                func_0135E0(object, &config->speed_08, &config->speed_0C, &config->held_44->matrix_00.position, D_0021229C);
                OffsetFlat(&offset, &config->target_00, &object->matrix_00.position);
                if (offset.x * offset.x + offset.y * offset.y >= 1.0f) {
                    object->step_46 = 2;
                    func_076908(object, 8, 0.125f, 0, 1, 0.0f);
                } else {
                    func_187690(object);
                }
            }
        }
        break;
    }
    case 14:
        if (func_186408(object)) {
            func_1860B0(object, 9);
        } else if (object->step_46 == 0) {
            object->timer_70 -= delta;
            if (object->timer_70 <= 0.0f) {
                object->step_46 = 1;
                func_076908(object, 5, 0.125f, 0, 1, 0.0f);
                config->target_00.x = state->home_74.x;
                config->target_00.y = state->home_74.y;
            }
        } else if (object->step_46 == 1) {
            if (func_02E2E0(D_001FC6C0, config, object, D_00212290, 0) == 0) {
                object->step_46 = 2;
                func_076908(object, 8, 0.125f, 0, 1, 0.0f);
            }
        } else if (object->step_46 == 2) {
            Vec4 speed;
            Vec4 direction;

            speed.x = config->speed_08;
            speed.z = config->speed_0C;
            speed.y = 0.0f;
            Set4(&direction, state->heading_7C.x, 0.0f, state->heading_7C.y, 0.0f);
            Normalize3(&direction);
            func_013930(object, &speed, &direction, D_0021226C, &D_00206D08);
            if (fabsf(direction.x - object->matrix_00.forward.x) < 0.3f && fabsf(direction.z - object->matrix_00.forward.z) < 0.3f)
                func_1860B0(object, state->next_D4);
        }
        break;
    case 15:
        if (func_076A20(object) == 11 && state->shield_AC != 0) {
            state->mode_DA = 2;
            func_187690(object);
        }
        if (func_0766B0(object, 0)) {
            if (config->held_44 != 0 && state->resume_D5 == 6) {
                func_076908(object, 8, 0.125f, 0, 1, 0.0f);
                object->state_45 = 6;
                object->step_46 = 0;
            }
            func_1860B0(object, state->resume_D5);
        }
        break;
    case 16:
        break;
    }
    if (state->link_00.previous_14 != 0)
        MoveLink(&state->link_00, GetRegionFlags(object) | 0x1010);
}
