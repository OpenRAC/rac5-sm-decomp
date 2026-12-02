/* LEVEL_10:0x199E10 updates the actor's action and effect states,
   tracking position, spawned objects and the registered collision node.

   The GNU EE trial route with -O2 -G0 -mno-check-zero-division links
   a 2,560-byte body against 2,600 retail bytes. The first difference is
   at +0x04 in the register saves. Both switch tables retain their case
   groups and differ in target addresses. Revisit the temporary-vector
   lifetimes and shared call tails in the first switch before retrying
   register allocation. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 x, y, z, position;
} Mat4;

typedef struct Actor Actor;
typedef struct State State;
struct Res;
struct Ret;
struct O07C670;

typedef struct {
    unsigned char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    unsigned char pad_18[0x1C];
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    ModelEntry *entries;
    unsigned char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    unsigned char pad_00[0x64];
    unsigned int flags;
} TrackedObject;

typedef struct {
    float x, z;
    int field_08;
    int field_0C;
    unsigned char pad_10[0x1C];
    TrackedObject *tracked;
} Tracking;

typedef struct {
    unsigned char data[0x68];
} CollisionPool;

struct State {
    State *next;
    unsigned char pad_04[0x0B];
    unsigned char far;
    Actor *collision_actor;
    State **previous;
    int animation;
    int effect;
    float age;
    float value_24;
    unsigned char pad_28[8];
    float value_30;
    unsigned char pad_34[4];
    float timer;
    unsigned short sequence_index;
    unsigned short sequence;
    struct Res *spawn_40;
    struct Ret *spawn_44;
    Vec3 velocity;
    unsigned char pad_54[0x104];
    float base_height;
    float height;
    float fall_speed;
};

struct Actor {
    Mat4 transform;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    unsigned char action_started;
    unsigned char pad_47[0x0D];
    Tracking *tracking;
    State *state;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[8];
    float timer;
};

extern float D_0022DD30[];
extern float D_0022DD38[];
extern float D_0022DD80[];
extern float D_0022DDB0[];
extern float D_0022DD50[];
extern float D_002167C0;
extern unsigned char *D_002117E0[];
extern Vec3 D_0022DDE0[];
extern Vec3 D_0022DE48;
extern unsigned char D_0023E540[];
extern unsigned int D_001FCFB8;
extern CollisionPool D_00238AF8[];

extern void func_19AB50(Actor *actor);
extern int func_027B98(void);
extern void func_0B33B0(int owner, unsigned char flag, float value, float amount);
extern void func_0B3438(unsigned char mode, float value, float amount);
extern int func_07D0E8(char *actor, int flag);
extern void func_1993F0(Actor *actor, int animation, float amount);
extern float func_0134B0(int actor, int field_08, int field_0C, int params);
extern void func_019938(Vec4 *position);
extern int func_030D70(Tracking *tracking, float *position, int flag);
extern unsigned int func_0199C8(void);
extern void func_02FD88(float amount, char *tracking, char *actor, float *params,
                        unsigned long flags);
extern char *func_1A62B0(int owner, float *position, float scale);
extern struct Res *func_1A6AF8(int key, int value, float scale, int flag);
extern void func_123D68(Vec3 *dst, Mat4 *mat, Vec3 *point);
extern void func_07CCA0(struct O07C670 *object, int notify);
extern struct Ret *func_1A5718(int value, int owner);
extern int func_0823F0(void *start, void *end, void *actor);
extern int func_0958E0(CollisionPool *pool, State *state, Vec4 *start, Vec4 *end,
                        unsigned int flags);
extern void func_0BD728(void);
extern int rand(void);
extern float cosf(float angle);

static __inline__ void detach_collision(State *state)
{
    if (state->previous != 0) {
        *state->previous = state->next;
        if (state->next != 0) {
            state->next->previous = state->previous;
        }
        state->previous = 0;
    }
}

void func_199E10(Actor *actor)
{
    Tracking *tracking = actor->tracking;
    State *state = actor->state;
    Vec4 position, end;

    if (actor->mode >= 2) {
        func_19AB50(actor);
        func_0B33B0(0x65F, 90, D_0022DD30[func_027B98()], state->value_24);
        func_0B3438(90, D_0022DD38[func_027B98()], state->value_30);
    }
    if (state->timer > 0.0f) {
        state->timer -= 1.0f;
    }
    if (actor->timer > 0.0f) {
        actor->timer -= 1.0f;
    }

    switch (actor->mode) {
    case 2:
        if (state->animation == 11 && func_07D0E8((char *)actor, 0)) {
            func_1993F0(actor, 0, 0.0f);
        }
        break;

    case 3:
    case 4: {
        float distance_sq;
        float *params = D_0022DD80 + 3;

        if (func_0134B0((int)actor, (int)&tracking->field_08,
                        (int)&tracking->field_0C, (int)params) > 0.0f) {
            func_019938(&position);
            end.xyz.x = actor->transform.position.xyz.x - position.xyz.x;
            end.xyz.y = actor->transform.position.xyz.y - position.xyz.y;
            end.xyz.z = actor->transform.position.xyz.z - position.xyz.z;
            distance_sq = end.xyz.x * end.xyz.x + end.xyz.z * end.xyz.z;

            if (distance_sq > 144.0f) {
                func_030D70(tracking, &position.xyz.x, 0);
                tracking->x = position.xyz.x;
                tracking->z = position.xyz.z;
                func_02FD88(D_002167C0, (char *)tracking, (char *)actor,
                            params - 3, 0);
            } else if (distance_sq < 100.0f) {
                position.xyz.x += actor->transform.z.xyz.x * -10.0f;
                position.xyz.y += actor->transform.z.xyz.y * -10.0f;
                position.xyz.z += actor->transform.z.xyz.z * -10.0f;
                func_030D70(tracking, &position.xyz.x, 0);
                tracking->x = position.xyz.x;
                tracking->z = position.xyz.z;
                func_02FD88(D_002167C0, (char *)tracking, (char *)actor,
                            D_0022DDB0, 0);
            }
        }
        break;
    }

    case 8:
    case 13: {
        const Mat4 *target = (const Mat4 *)func_0199C8();
        Vec3 offset;
        float side;
        float scale;

        position.xyz = target->position.xyz;
        offset.x = actor->transform.position.xyz.x - position.xyz.x;
        offset.y = actor->transform.position.xyz.y - position.xyz.y;
        offset.z = actor->transform.position.xyz.z - position.xyz.z;
        side = offset.x * target->x.xyz.x + offset.z * target->x.xyz.z;
        scale = side > 0.0f ? 10.0f : -10.0f;
        offset.x = target->x.xyz.x * scale;
        offset.y = target->x.xyz.y * scale;
        offset.z = target->x.xyz.z * scale;
        position.xyz.x = actor->transform.position.xyz.x + offset.x;
        position.xyz.y = actor->transform.position.xyz.y + offset.y;
        position.xyz.z = actor->transform.position.xyz.z + offset.z;
        func_030D70(tracking, &position.xyz.x, 0);
        tracking->x = position.xyz.x;
        tracking->z = position.xyz.z;
        func_02FD88(D_002167C0, (char *)tracking, (char *)actor, D_0022DD50, 0);
        break;
    }

    case 9:
    case 15:
        if (!actor->action_started && actor->timer <= 15.0f) {
            unsigned int sequence = state->sequence;
            unsigned int index;
            Vec3 *point;

            if (actor->mode == 9) {
                sequence = (float)(rand() % 100) < 50.0f;
            }
            index = D_002117E0[sequence][state->sequence_index++];
            point = &D_0022DDE0[index];
            func_1A62B0((int)actor, &point->x, state->base_height + point->y);
            actor->action_started = 1;
        }

        func_0134B0((int)actor, (int)&tracking->field_08, (int)&tracking->field_0C,
                    (int)(D_0022DD80 + 3));
        if (state->animation == 3 && func_07D0E8((char *)actor, 0)) {
            func_1993F0(actor, 4, 0.0f);
        }
        break;

    case 11:
        if (state->spawn_40 == 0 && actor->timer <= 15.0f) {
            state->spawn_40 = func_1A6AF8((int)actor, (int)actor, state->base_height, 0);
        }
        goto update_tracking;

    case 17:
        if (state->spawn_40 == 0 && actor->timer <= 15.0f) {
            state->spawn_40 = func_1A6AF8((int)actor, (int)actor, state->base_height, 1);
        }
        /* Fall through. */
    case 10:
    case 12:
    case 14:
    case 16:
    case 18:
    case 20:
    update_tracking:
        func_0134B0((int)actor, (int)&tracking->field_08, (int)&tracking->field_0C,
                    (int)(D_0022DD80 + 3));
        break;

    case 19:
        if (!actor->action_started && actor->timer <= 15.0f) {
            Mat4 transform;

            transform.z.xyz.x = actor->transform.z.xyz.x;
            transform.z.xyz.y = actor->transform.z.xyz.y;
            transform.z.xyz.z = actor->transform.z.xyz.z;
            transform.z.w = actor->transform.z.w;
            transform.x.xyz.x = actor->transform.x.xyz.x;
            transform.x.xyz.y = actor->transform.x.xyz.y;
            transform.x.xyz.z = actor->transform.x.xyz.z;
            transform.x.w = actor->transform.x.w;
            transform.y.xyz.x = actor->transform.y.xyz.x;
            transform.y.xyz.y = actor->transform.y.xyz.y;
            transform.y.xyz.z = actor->transform.y.xyz.z;
            transform.y.w = actor->transform.y.w;
            transform.position.xyz.x = actor->transform.position.xyz.x;
            transform.position.xyz.y = actor->transform.position.xyz.y;
            transform.position.xyz.z = actor->transform.position.xyz.z;
            transform.position.w = actor->transform.position.w;
            func_123D68(&transform.position.xyz, &transform, &D_0022DE48);
            if (state->spawn_44 != 0) {
                func_07CCA0((struct O07C670 *)state->spawn_44, 1);
            }
            state->spawn_44 = func_1A5718((int)&transform, (int)actor);
            {
                const Vec3 *direction = (const Vec3 *)(D_0023E540 + 0x1B4);

                state->velocity.x = direction->x * 20.0f;
                state->velocity.y = direction->y * 20.0f;
                state->velocity.z = direction->z * 20.0f;
                state->velocity.y = 0.0f;
            }
            actor->action_started = 1;
        }

        func_0134B0((int)actor, (int)&tracking->field_08, (int)&tracking->field_0C,
                    (int)(D_0022DD80 + 3));
        if (state->animation == 13 && func_07D0E8((char *)actor, 0)) {
            func_1993F0(actor, 14, 0.0f);
        }
        break;

    case 23:
        actor->timer -= 1.0f;
        if (actor->timer <= 0.0f && tracking->tracked != 0) {
            tracking->tracked->flags |= 0x200000;
        }
        break;
    }

    switch (state->effect) {
    case 1:
    case 4:
        state->fall_speed += 0.0033333339f;
        if (state->fall_speed > 0.33333334f) {
            state->fall_speed = 0.33333334f;
        }
        state->height -= state->fall_speed;
        if (state->height < 0.0f) {
            state->height = 0.0f;
        }
        break;

    case 2:
    case 3:
    case 5: {
        float limit = 1.0f;
        float phase = (float)D_001FCFB8 / 120.0f * 6.2831855f - 3.1415927f;

        limit += cosf(phase) * 0.2f;
        state->height += 0.033333335f;
        if (state->height > limit) {
            state->height = limit;
        }
        break;
    }
    }

    {
        Model *model;
        ModelEntry *entry;
        unsigned int base_flags;
        unsigned int flags;

        actor->transform.position.xyz.y = state->base_height + state->height;
        base_flags = actor->flags & 0x1420;
        model = actor->model;
        entry = &model->entries[actor->model_index];
        flags = base_flags | 0x81;
        if (entry->flag_0C == 0) {
            flags = base_flags | 1;
        }
        if (entry->flag_10 != 0) {
            flags |= 0x100;
        }
        if (entry->flag_14 != 0) {
            flags |= 0x200;
        }
        if (model->mode == 1) {
            flags |= 0x800;
        }
        if (actor->flags & 8) {
            flags |= 0x400;
        }
        flags |= 0x10;

        if (func_0823F0(&position, &end, state->collision_actor)) {
            float dx = end.xyz.x - position.xyz.x;
            float dz = end.xyz.z - position.xyz.z;
            int far = dx > 8.0f || dz > 8.0f;

            detach_collision(state);
            state->far = far;
            func_0958E0(&D_00238AF8[far], state, &position, &end, flags);
        } else {
            detach_collision(state);
        }
    }

    state->age += 1.0f;
    switch (actor->mode) {
    case 0:
    case 1:
    case 23:
        break;
    default:
        func_0BD728();
        break;
    }
}
