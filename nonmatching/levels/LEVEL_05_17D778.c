/* USA LEVEL_05 0x17D778, pinned with gnu-ee-trial.
 * Linked body 1860/1900 bytes, 447 differing words.
 * First differing word at +0x8.
 * Reconcile the return contract at local 019A28 before restoring the retail relocation, then revisit the two phase paths and the camera frame.
 */

typedef struct Actor Actor;
typedef struct Volume Volume;
typedef struct Sound Sound;
typedef struct Voice Voice;
typedef struct Camera Camera;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char unused[0x14];
    float parameter[4];
} Effect;

typedef struct {
    unsigned char unused[0x20];
    void (*spawnEffect)(Actor *, int, int, Vec3 *, Vec3 *, Actor *, float);
} ActorType;

typedef struct {
    unsigned char unused_00[4];
    Volume *effectTrigger;
    int effectObjectId;
    Volume *visibilityVolume;
    Actor *visibilityActor[2];
    Volume *timerStart;
    Volume *timerCancel;
    Volume *eventVolume;
    Actor *spawnOrigin[3];
} Settings;

typedef struct {
    float timer;
    unsigned char unused_04[4];
    Actor *target;
    unsigned char timerState;
    Voice *voice;
} State;

typedef struct {
    unsigned char unused[0x14];
    float delay;
    unsigned char unused_18[5];
    unsigned char enabled;
} SpawnSettings;

struct Actor {
    unsigned char unused_00[0x20];
    Vec3 forward;
    unsigned char unused_2c[4];
    Vec3 position;
    unsigned char unused_3c[4];
    ActorType *type;
    unsigned char unused_44;
    unsigned char phase;
    unsigned char unused_46[0xe];
    void *settings;
    State *state;
    unsigned char unused_5c[8];
    unsigned int flags;
    unsigned char unused_68[8];
    float phaseTime;
    unsigned char unused_74[0xc];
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

typedef struct {
    unsigned char unused_00[0xc];
    Actor *actors;
    unsigned char unused_10[0x20];
    unsigned int count;
} ActorPool;

extern Sound *D_001F76AC;
extern unsigned int D_001E3338;
extern unsigned char *D_001E332C;
extern ClassTable *D_001F5E10;
extern ActorPool *D_003829D0;
extern unsigned int D_001F76B4;
struct Camera {
    unsigned char unused[0x30];
    Vec3 position;
};

extern Camera D_00220E40;
extern unsigned char D_0021B860[];
extern Effect *D_001F76A8;
extern float D_001F769C, D_001F76A0;
extern char D_00210750[], D_00210760[];
extern int D_002096F0;
extern unsigned char D_001F76A4;
extern void func_17DF20(void);
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;

extern void PlayPositionalSound(Sound *, const Vec3 *, float, Voice **, unsigned int)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern Actor *func_079BE0(ClassEntry *, unsigned int, Actor *, int);
extern int func_17C388(char *);
extern float sqrtf(float);
extern void func_037E10(float *, Camera *);
extern void func_002C50(unsigned int);
extern void func_0018A0(int);
extern void func_001000(unsigned int);
extern int func_082088(void *, const void *);
extern void func_07E070(Actor *, Effect *, void *, int, int, int, int, int,
                        float, float, float, float);
extern void func_02A888(int, int);
extern Actor *func_081FF0(int);
extern void func_0036E8(float, float, int, int);
extern void func_003718(float, float, int, int);
extern void func_0399D8(int);
extern void func_003170(float, Vec3 *, int);
extern void func_003BA0(int);
extern const Vec3 *func_0198F0(void);
extern void func_0B2228(int);
extern void func_0B21F8(char *, int, unsigned int);
extern int func_026268(int, unsigned int);
extern void func_0256B8(int, int, int, int, int, int, int);
extern int func_0263C0(int);
extern int func_0270A8(void);
extern int func_0002D8(int);

void func_17D778(Actor *actor)
{
    State *state = actor->state;
    Settings *settings = actor->settings;
    int followTarget = 0;
    unsigned int i;
    int stage;
    Actor *first;

    if (state->voice == 0) {
        PlayPositionalSound(D_001F76AC, 0, 0.0f, &state->voice, D_001E3338);
    }
    if (D_001E332C[0x10513] != 0 && D_001E332C[0x10512] >= 3 &&
        settings->spawnOrigin[0] != 0) {
        for (i = 0; i < 3; ++i) {
            Actor *origin = settings->spawnOrigin[i];
            ClassTable *classes = D_001F5E10;
            ClassEntry *entry = 0;
            Actor *spawn = 0;
            unsigned int slot;

            for (slot = 0; slot < classes->count; ++slot) {
                if (classes->entries[slot].tag == 0x40e26853U) {
                    entry = &classes->entries[slot];
                    break;
                }
            }
            if (entry != 0) {
                spawn = func_079BE0(entry, 0x40e26853U, origin, 255);
            }
            settings->spawnOrigin[i] = 0;
            if (spawn != 0) {
                SpawnSettings *spawnSettings = spawn->settings;

                spawnSettings->delay = 4.5f;
                spawnSettings->enabled = 1;
            }
        }
    }

    if (actor->phase == 0) {
        Actor *target = D_003829D0->actors;
        Actor *end = target + D_003829D0->count;

        for (; target != end; ++target) {
            if ((target->flags & 1) != 0 && func_17C388((char *)target)) {
                state->target = target;
                actor->phase = 1;
                actor->phaseTime = 0.0f;
                ++D_001F76B4;
                break;
            }
        }
    } else if (actor->phase == 1) {
        actor->phaseTime += 0.033333335f;
        if (actor->phaseTime >= 2.0f) {
            float direction[3];
            float lengthSquared;

            actor->phase = 0;
            direction[0] = state->target->position.x - D_00220E40.position.x;
            direction[1] = state->target->position.y - D_00220E40.position.y;
            direction[2] = state->target->position.z - D_00220E40.position.z;
            lengthSquared = direction[0] * direction[0] + direction[1] * direction[1] +
                            direction[2] * direction[2];
            if (!(lengthSquared < 2.384185791015625e-7f)) {
                float scale = 1.0f / sqrtf(lengthSquared);

                direction[0] *= scale;
                direction[1] *= scale;
                direction[2] *= scale;
            }
            func_037E10(direction, 0);
            for (i = 0; i < 2; ++i) {
                func_002C50(i);
            }
            func_0018A0(0);
            func_001000(0);
        } else {
            followTarget = 1;
        }
    }

    first = settings->visibilityActor[0];
    if ((first->flags & 0x10) == 0 &&
        !func_082088(settings->visibilityVolume, &D_00220E40.position)) {
        settings->visibilityActor[0]->flags |= 0x20;
        settings->visibilityActor[0]->flags |= 0x10;
        settings->visibilityActor[1]->flags |= 0x20;
        settings->visibilityActor[1]->flags |= 0x10;
    } else if ((settings->visibilityActor[0]->flags & 0x10) != 0 &&
               func_082088(settings->visibilityVolume, &D_00220E40.position)) {
        settings->visibilityActor[0]->flags &= ~0x20U;
        settings->visibilityActor[0]->flags &= ~0x10U;
        settings->visibilityActor[1]->flags &= ~0x20U;
        settings->visibilityActor[1]->flags &= ~0x10U;
    }

    /* The local cleanup wrapper forwards this result in v0. */
    if (settings->effectTrigger != 0 && func_082088(settings->effectTrigger, D_0021B860)) {
        Effect *effect = D_001F76A8;
        Actor *effectObject;

        if (effect != 0) {
            func_07E070(actor, effect, 0, 0, 0, 0, 0, 1,
                        effect->parameter[0], effect->parameter[1],
                        effect->parameter[2], effect->parameter[3]);
        }
        func_02A888(settings->effectObjectId, 0);
        effectObject = func_081FF0(settings->effectObjectId);
        effectObject->type->spawnEffect(effectObject, 0, 3, &actor->position,
                                        &actor->forward, actor, 1.0f);
        settings->effectTrigger = 0;
    }

    if (followTarget) {
        func_0399D8(1);
        func_003170(0.0f, &state->target->position, 0);
        func_0036E8(7.0f, 1.0f, 12, 0);
        func_003BA0(0);
    } else {
        func_0036E8(D_001F769C, 1.0f, 12, 0);
        func_003718(D_001F76A0, 1.0f, 12, 0);
    }

    if (state->timerState == 0) {
        state->timer -= 0.033333335f;
        if (func_082088(settings->timerStart, func_0198F0()) && state->timer <= 0.0f) {
            state->timer = 0.0f;
            state->timerState = 1;
        }
    } else if (state->timerState == 1) {
        state->timer += 0.033333335f;
        if (state->timer >= 10.0f) {
            func_0B2228(-40);
            state->timer = 10.0f;
            state->timerState = 0;
            return;
        }
        func_0B21F8(D_00210750, -40, ~0U);
        if (func_082088(settings->timerCancel, func_0198F0())) {
            state->timerState = 3;
        }
    }

    stage = D_002096F0;
    if (stage == 0x16) {
        stage = 3;
    } else if (stage == 0x17) {
        stage = 6;
    }
    if (!func_026268((unsigned int)stage * 2U + 2U, 1) && settings->eventVolume != 0 &&
        func_082088(settings->eventVolume, &D_00220E40.position)) {
        g_RENDEREFFECT_SWIRLY_Active = 0;
        func_0256B8(1, 1, (int)func_17DF20, 0, 0, -1, 1);
        settings->eventVolume = 0;
    }

    if (D_001F76A4 != 0 && !func_0263C0(6) && !func_0270A8() &&
        !func_082088(settings->visibilityVolume, &D_00220E40.position)) {
        if (func_0002D8(2) != 4) {
            func_0B2228(-55);
            func_0B21F8(D_00210760, -55, ~0U);
        }
        D_001F76A4 = 0;
    }
}
