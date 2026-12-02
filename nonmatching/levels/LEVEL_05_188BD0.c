/* USA LEVEL_05 0x188BD0, pinned with gnu-ee-trial.
 * Linked body 3780/3652 bytes, 939 differing words.
 * First differing word at +0x0.
 * Check the unused t1 slot around 015198 and the platform setup matrix lifetime before revisiting the larger candidate frame.
 */

typedef struct Actor Actor;
typedef struct Sound Sound;
typedef struct Voice Voice;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Basis;

typedef struct {
    unsigned char unused[0x14];
    float parameter[4];
} Effect;

typedef struct {
    unsigned char unused[0x28];
    void (*updateTransform)(Actor *);
} ActorMethods;

typedef struct {
    unsigned char unused[0x10];
    ActorMethods *methods;
} ActorType;

typedef struct {
    unsigned char unused[4];
    Vec3 *position;
} Waypoint;

typedef struct {
    Actor *base[6];
    Actor *linked[2];
    int movement;
    Actor *soundSource;
    Waypoint *waypoints[3];
    float phaseVelocity;
    int controller;
} Settings;

typedef struct {
    Actor *spawned[3];
    Vec3 savedPosition;
    unsigned char unused_18[0x1c];
    void *effectSlot[3];
} State;

struct Actor {
    unsigned char unused_00[0x20];
    Vec3 forward;
    unsigned char unused_2c[4];
    Vec3 position;
    unsigned char unused_3c[4];
    ActorType *type;
    unsigned char unused_44;
    unsigned char phase;
    unsigned char step;
    unsigned char unused_47[0xd];
    Settings *settings;
    State *state;
    unsigned char unused_5c[5];
    unsigned char renderFlags;
    unsigned char unused_62[2];
    unsigned int flags;
    unsigned int color;
    unsigned char unused_6c[4];
    float phaseTime;
};

typedef struct {
    unsigned char unused_00[0x24];
    unsigned int tag;
    unsigned char unused_28[0x1c];
} ClassEntry;

typedef struct {
    unsigned char unused_00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassTable;

extern unsigned int D_001F7800, D_001F77FC, D_001E3338;
extern Effect *D_001F7810, *D_001F7814, *D_001F7818;
extern ClassTable *D_001F5E10;
extern const Basis D_00206CC0;
extern const Vec3 D_00206D88, D_002112E0, D_002112F0[3];
extern const float D_001FABC8[3];
extern float D_001DE61C;
extern Actor *D_00221174;
extern Vec3 D_002218E4;

extern const Vec3 *func_0198F0(void);
extern void PlayPositionalSound(Sound *, const Vec3 *, float, Voice **, unsigned int)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern Actor *func_079BE0(ClassEntry *, unsigned int, Basis *, int);
extern float sqrtf(float);
extern void func_18A0E8(Actor *, float);
extern void func_07E070(Actor *, Effect *, void *, int, int, int, int, int,
                        float, float, float, float);
extern int func_189DF0(Actor *);
extern int func_189B18(Actor *);
extern void func_19AAC0(Actor *);
extern int func_015198(Vec3 *, Vec3 *, int, int, int, float, float);
extern void func_018760(int, int, int);
extern void func_079CF8(Actor *, int);

static __inline__ void Normalize(Vec3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ Vec3 Cross(Vec3 a, Vec3 b)
{
    Vec3 result;

    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
    return result;
}

static __inline__ void StartEffect(Actor *actor, Effect *effect, void **slot)
{
    if (effect != 0) {
        func_07E070(actor, effect, slot, 0, 0, 0, 0, 1,
                    effect->parameter[0], effect->parameter[1],
                    effect->parameter[2], effect->parameter[3]);
    }
}

static __inline__ void UpdateTransform(Actor *actor)
{
    void (*update)(Actor *) = actor->type->methods->updateTransform;

    if (update != 0) {
        update(actor);
    }
}

void func_188BD0(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;
    unsigned int i;

    if (actor->phase == 0) {
        const Vec3 *player;
        Vec3 origin;
        float dx, dz;
        Basis basis;

        if (actor->step == 0) {
            for (i = 0; i < D_001F7800; ++i) {
                if (settings->linked[i] != 0) {
                    settings->linked[i]->flags |= 0x430U;
                }
            }
            actor->step = 1;
        }

        origin = settings->base[0]->position;
        player = func_0198F0();
        dx = player->x - origin.x;
        dz = player->z - origin.z;
        if (!(dx * dx + dz * dz <= 81.0f)) {
            return;
        }
        PlayPositionalSound((Sound *)D_001F7818, &settings->soundSource->position,
                            0.0f, 0, D_001E3338);
        settings->soundSource->renderFlags &= ~1U;

        basis = D_00206CC0;
        basis.right.w = 0.0f;
        basis.up.w = 0.0f;
        basis.forward.w = 0.0f;
        basis.position.w = 1.0f;
        for (i = 0; i < 3; ++i) {
            ClassTable *classes;
            ClassEntry *entry = 0;
            Actor *spawn = 0;
            unsigned int slot;

            basis.position.xyz = *settings->waypoints[i]->position;
            basis.forward.xyz.x = D_002112F0[i].x - origin.x;
            basis.forward.xyz.y = D_002112F0[i].y - origin.y - 6.0f;
            basis.forward.xyz.z = D_002112F0[i].z - origin.z;
            Normalize(&basis.forward.xyz);
            basis.up.xyz = Cross(basis.forward.xyz, D_00206D88);
            Normalize(&basis.up.xyz);
            basis.right.xyz = Cross(basis.up.xyz, basis.forward.xyz);

            classes = D_001F5E10;
            for (slot = 0; slot < classes->count; ++slot) {
                if (classes->entries[slot].tag == 0xc11d90ffU) {
                    entry = &classes->entries[slot];
                    break;
                }
            }
            if (entry != 0) {
                spawn = func_079BE0(entry, 0xc11d90ffU, &basis, 255);
            }
            if (spawn != 0) {
                spawn->color = 0xffffffU;
                spawn->flags |= 0x50U;
            }
            state->spawned[i] = spawn;
        }
        actor->step = 0;
        actor->phase = 1;
        actor->phaseTime = 0.0f;
    } else if (actor->phase == 1) {
        if (actor->step == 0) {
            unsigned int color;

            actor->phaseTime += 0.033333335f;
            if (actor->phaseTime > 1.0f) {
                actor->phaseTime = 1.0f;
            }
            color = (unsigned int)(int)(actor->phaseTime * 255.0f) << 24 | 0xffffffU;
            for (i = 0; i < 3; ++i) {
                if (state->spawned[i] != 0) {
                    state->spawned[i]->color = color;
                    func_18A0E8(state->spawned[i], actor->phaseTime);
                }
            }
            if (!(actor->phaseTime >= 1.0f)) {
                return;
            }
            for (i = 0; i < 3; ++i) {
                if (state->spawned[i] != 0) {
                    StartEffect(state->spawned[i], D_001F7810, &state->effectSlot[i]);
                }
            }
            actor->step = 1;
        } else if (actor->step == 1) {
            int frames = (int)(D_001DE61C * 59.998802f);
            float acceleration = D_001FABC8[0];
            float damping = D_001FABC8[1];
            float maximum = D_001FABC8[2];

            if (frames > 2) {
                frames = 2;
            }
            for (; frames > 0; --frames) {
                settings->phaseVelocity = (0.13333334f - actor->phaseTime) * acceleration -
                                          settings->phaseVelocity * damping;
                if (settings->phaseVelocity > maximum) {
                    settings->phaseVelocity = maximum;
                } else if (settings->phaseVelocity < -maximum) {
                    settings->phaseVelocity = -maximum;
                }
                actor->phaseTime += settings->phaseVelocity;
            }
            if (func_189DF0(actor)) {
                actor->phaseTime = 0.0f;
                actor->step = 2;
            }
        } else if (actor->step == 2) {
            if (func_189B18(actor)) {
                StartEffect(actor, D_001F7814, 0);
                actor->phaseTime = 0.0f;
                actor->step = 3;
            }
        } else if (actor->step == 3) {
            actor->phaseTime += 0.016666668f;
            if (actor->phaseTime >= 2.5f) {
                actor->phase = 2;
                actor->phaseTime = 0.0f;
                actor->step = 0;
            }
            for (i = 0; i < D_001F77FC; ++i) {
                Actor *base = settings->base[i];
                Vec3 delta;

                delta.x = base->forward.x * -0.016666668f;
                delta.y = base->forward.y * -0.016666668f;
                delta.z = base->forward.z * -0.016666668f;
                if (D_00221174 == base) {
                    D_002218E4.x += delta.x;
                    D_002218E4.y += delta.y;
                    D_002218E4.z += delta.z;
                }
                base->position.x += delta.x;
                base->position.y += delta.y;
                base->position.z += delta.z;
                UpdateTransform(base);
            }
        }
    } else if (actor->phase == 2) {
        if (actor->step == 0) {
            for (i = 0; i < D_001F7800; ++i) {
                Actor *linked = settings->linked[i];

                if (linked != 0) {
                    Actor *base = settings->base[i];

                    linked->position.x = base->position.x + base->forward.x * -5.0f;
                    linked->position.y = base->position.y + base->forward.y * -5.0f;
                    linked->position.z = base->position.z + base->forward.z * -5.0f;
                    linked->flags &= ~0x430U;
                    UpdateTransform(linked);
                    func_19AAC0(linked);
                }
            }
            actor->step = 1;
        } else if (actor->step == 1) {
            int anyLinked = 0;

            for (i = 0; i < D_001F7800; ++i) {
                Actor *linked = settings->linked[i];

                if (linked != 0) {
                    anyLinked = 1;
                    if ((linked->flags & 9) != 1) {
                        settings->linked[i] = 0;
                    }
                }
            }
            if (!anyLinked) {
                actor->step = 2;
                actor->flags = (actor->flags & ~0x20U) | 0x40U;
                actor->color = 0xffffffU;
            }
        } else if (actor->step == 2) {
            actor->phaseTime += 0.033333335f;
            if (actor->phaseTime > 1.0f) {
                actor->phaseTime = 1.0f;
            }
            actor->color = (actor->color & 0xffffffU) |
                           ((unsigned int)(int)(actor->phaseTime * 255.0f) << 24);
            if (actor->phaseTime >= 1.0f) {
                actor->phaseTime = 0.0f;
                actor->step = 3;
            }
        } else if (actor->step == 3) {
            if (D_00221174 != settings->base[0]) {
                return;
            }
            for (i = 1; i < D_001F77FC; ++i) {
                settings->base[i]->flags |= 0x40U;
            }
            actor->phaseTime = 0.0f;
            actor->step = 4;
            StartEffect(actor, D_001F7818, 0);
        } else if (actor->step == 4) {
            unsigned int alpha;

            actor->phaseTime += 0.033333335f;
            if (actor->phaseTime > 1.0f) {
                actor->phaseTime = 1.0f;
            }
            alpha = (unsigned int)((int)(actor->phaseTime * -255.0f) + 255);
            actor->color = (actor->color & 0xffffffU) | (alpha << 24);
            for (i = 1; i < D_001F77FC; ++i) {
                settings->base[i]->color = actor->color;
            }
            if (!(actor->phaseTime >= 1.0f)) {
                return;
            }
            for (i = 1; i < D_001F77FC; ++i) {
                func_079CF8(settings->base[i], 1);
            }
            actor->flags |= 0x20U;
            state->savedPosition = settings->base[0]->position;
            actor->phase = 3;
            func_018760(settings->controller, 5, 1);
        }
    } else if (actor->phase == 3) {
        Actor *base = settings->base[0];
        Vec3 previous = base->position;

        if (func_015198(&base->position, &state->savedPosition, settings->movement,
                        (int)&actor->step, 1, 0.100000009f, 1.2f)) {
            func_079CF8(actor, 1);
            return;
        }
        D_002218E4.x += base->position.x - previous.x;
        D_002218E4.y += base->position.y - previous.y;
        D_002218E4.z += base->position.z - previous.z;
        UpdateTransform(base);
    } else if (actor->phase == 4) {
        Actor *base = settings->base[0];

        base->position = D_002112E0;
        UpdateTransform(base);
        for (i = 0; i < D_001F77FC; ++i) {
            if (i != 0) {
                func_079CF8(settings->base[i], 1);
            }
            if (i < D_001F7800 && settings->linked[i] != 0) {
                func_079CF8(settings->linked[i], 1);
            }
        }
        func_079CF8(actor, 1);
    }
}
