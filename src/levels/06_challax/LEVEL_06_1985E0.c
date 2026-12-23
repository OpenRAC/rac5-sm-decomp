/* RAC5 role
 * Symbol: func_1985E0
 * Name: UpdateSentryTurret
 * Kind: descriptive
 * Subsystem: Enemies / Sentry turret
 * Confidence: high
 * Behavior: Per-frame update of a sentry turret with seven states. It starts
 *   its animation and a tuned delay, shows a pulsing red glow while it aims,
 *   turns by 0.01 per call towards the player, fires two or, when powered,
 *   five shots at fixed times of its animation, and then rests, repeats or
 *   changes state. After 90 calls without the player in its area it stops its
 *   sounds, frees its grid slot and returns to the first state.
 * Evidence: The original class callback table names this slot
 *   SentryTurret01::update; func_199158 changes the state, func_199928 fires
 *   the shots, func_07D818 tests the player position against the area volume
 *   and D_00214180 and D_00214188 hold the shot times. The two pairs of
 *   effects that state 4 deletes are not identified.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1985E0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1985E0 */
typedef struct {
    float x, y, z;
} Vec3;

struct TriggerVolume;

typedef struct {
    char pad_00[0x64];
    int flags;
} Light;

typedef struct {
    void *group;
    const struct TriggerVolume *area;
    int always_awake;
    Light *light;
    unsigned char glows;
} Config;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char set;
    char pad_04[0x11];
    unsigned char fired;
    char pad_16;
    unsigned char idle_frames;
    void *first[2];
    void *second[2];
    int glow_phase;
    float glow_time;
    char *hum;
    char *charge;
    unsigned char powered;
    unsigned char active;
} State;

typedef struct {
    char pad_00[0x28];
    float rate;
    char pad_2C[8];
} AnimationSlot;

typedef struct {
    char pad_00[4];
    AnimationSlot *slots;
} Animations;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
    Animations *animations;
    unsigned char slot;
    unsigned char state;
    unsigned char shot;
    char pad_47[0xD];
    Config *config;
    State *work;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
} Turret;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    float values[10][4][4];
} Tuning;

typedef struct {
    char pad_00[0x68];
} Pool;

extern void *D_001E5298;
extern Sound *D_001F7BB4;
extern Sound *D_001F7BB8;
extern Tuning D_00208C80;
extern int D_00209670;
extern const float D_00214180[2];
extern const float D_00214188[5];
extern Pool D_0021C478[];

extern int func_014338(const Vec3 *a, const Vec3 *b);
extern void *func_018B60(void);
extern float func_025378(void);
extern int func_026840(void);
extern float func_076688(void *actor);
extern int func_0766B0(void *actor, int mode);
extern void func_076738(Turret *turret, float start, unsigned int animation);
extern void func_07A5B0(void *owner, Sound *sound, char **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_07A718(char *record);
extern int func_07D818(const struct TriggerVolume *volume, const float *point);
extern void func_085960(Vec3 *position, unsigned int color, float size);
extern void func_08E4A8(Pool *pool, unsigned int index);
extern void func_090550(void *effect);
extern void func_11A820(void *out, void *in, float angle);
extern void func_199158(void *turret, int state);
extern void func_199928(Turret *turret);

static __inline__ float GetTuning(int level, int column)
{
    return D_00208C80.values[level - 1][func_026840()][column];
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void PlaySound(Turret *turret, Sound *sound, char **handle)
{
    if (sound != 0) {
        func_07A5B0(turret, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static __inline__ void GetPlayerOffset(Vec3 *offset, const Vec3 *from)
{
    const Vec3 *player;

    offset->y = 0.0f;
    player = func_018B60();
    offset->x = from->x - player->x;
    offset->z = from->z - player->z;
}

static __inline__ int SeesPlayer(Config *config)
{
    return func_07D818(config->area, func_018B60());
}

static __inline__ void DeleteEffect(void *effect)
{
    if (effect == D_001E5298) {
        D_001E5298 = 0;
    } else {
        func_090550(effect);
    }
}

static __inline__ void FreeSlot(Pool *pool, unsigned short *slot)
{
    if (*slot != 0xFFFF) {
        func_08E4A8(pool, *slot);
        *slot = 0xFFFF;
    }
}

static __inline__ float UpdateGlow(State *work)
{
    float size = 0.1f;

    if (work->glow_phase == 0) {
        work->glow_time += 1.0f / 30.0f;
        if (work->glow_time > 1.0f) {
            work->glow_phase = 1;
            work->glow_time = 0.0f;
            size = 10.0f;
        } else {
            size = work->glow_time * 10.0f;
        }
    } else if (work->glow_phase == 1) {
        work->glow_time += 1.0f / 30.0f;
        if (work->glow_time >= 0.2f) {
            work->glow_phase = 2;
            work->glow_time = 1.0f;
        }
        size = 10.0f;
    } else {
        work->glow_time -= 1.0f / 30.0f;
        if (work->glow_time < 0.0f) {
            work->glow_time = 0.0f;
            work->glow_phase = 0;
        } else {
            size = work->glow_time * 10.0f;
        }
    }
    return size;
}

void func_1985E0(Turret *turret)
{
    Config *config = turret->config;
    State *work = turret->work;
    Vec3 position;
    int level;

    if (config->light != 0) {
        config->light->flags &= ~0x10;
    }
    switch (turret->state) {
    case 0:
        func_076738(turret, 0.0f, 0);
        level = D_00209670;
        turret->flags |= 0xC00;
        turret->state = 1;
        if (level == 10) {
            turret->timer = GetTuning(level, 0);
        } else {
            turret->timer = GetTuning(level, 1);
        }
        work->idle_frames = 0;
        turret->animations->slots[turret->slot].rate = 0.3f;
        break;
    case 1:
        break;
    case 2:
        Copy(&position, &turret->position);
        position.y += 1.0f;
        if (config->glows) {
            func_085960(&position, 0xFF0000FF, 10.0f);
        }
        if (func_0766B0(turret, 0)) {
            func_199158(turret, 3);
        }
        break;
    case 3: {
        Vec3 offset;
        float angle;
        float time;
        float next;
        unsigned int count;

        if (config->light != 0) {
            config->light->flags |= 0x10;
        }
        if (work->hum == 0 && D_00209670 == 6) {
            PlaySound(turret, D_001F7BB8, &work->hum);
        }
        if (work->charge == 0 && work->powered) {
            PlaySound(turret, D_001F7BB4, &work->charge);
        }
        Copy(&position, &turret->position);
        position.y += 1.0f;
        if (config->glows) {
            func_085960(&position, 0xFF0000FF, UpdateGlow(work));
        }
        GetPlayerOffset(&offset, &turret->position);
        angle = 0.01f;
        if (func_014338(&turret->forward, &offset)) {
            angle = -angle;
        }
        func_11A820(&turret->forward, &turret->forward, angle);
        turret->right.x = turret->forward.z;
        turret->right.y = 0.0f;
        turret->right.z = -turret->forward.x;
        time = func_076688(turret);
        if (work->powered) {
            count = 5;
            next = D_00214188[turret->shot];
        } else {
            count = 2;
            next = D_00214180[turret->shot];
        }
        if (turret->shot < count) {
            if (time >= next) {
                func_199928(turret);
                turret->shot++;
            }
        } else if (func_0766B0(turret, 1)) {
            if (!SeesPlayer(config)) {
                func_199158(turret, 6);
            } else if (work->fired && work->powered) {
                func_199158(turret, 4);
            } else {
                turret->shot = 0;
                work->fired = 1;
            }
        }
        break;
    }
    case 4:
        turret->timer += 1.0f / 30.0f;
        if (turret->timer >= func_025378()) {
            unsigned int i;

            func_199158(turret, 3);
            turret->flags &= ~0x800;
            for (i = 0; i < 2; i++) {
                if (work->first[i] != 0) {
                    DeleteEffect(work->first[i]);
                    work->first[i] = 0;
                    *(work->first + i) = 0;
                }
                if (work->second[i] != 0) {
                    DeleteEffect(work->second[i]);
                    work->second[i] = 0;
                    *(work->second + i) = 0;
                }
            }
        }
        break;
    case 5:
        if (func_0766B0(turret, 0)) {
            func_199158(turret, 3);
        }
        break;
    case 6:
        if (SeesPlayer(config)) {
            func_199158(turret, 3);
        }
        break;
    }
    if (turret->state >= 3 && work->powered == 0 && config->always_awake == 0) {
        if (!SeesPlayer(config)) {
            work->idle_frames++;
        } else {
            work->idle_frames = 0;
        }
        if (work->idle_frames >= 90.0f) {
            if (work->hum != 0) {
                func_07A718(work->hum);
                work->hum = 0;
            }
            if (work->active) {
                FreeSlot(&D_0021C478[work->set], &work->slot);
                work->active = 0;
            }
            func_199158(turret, 0);
        }
    }
}
