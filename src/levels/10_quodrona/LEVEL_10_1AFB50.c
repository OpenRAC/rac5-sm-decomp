/* RAC5 role
 * Symbol: func_1AFB50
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
 *   SentryTurret01::update; func_1B03E0 changes the state, func_1B0BB0 fires
 *   the shots, func_084D08 tests the player position against the area volume
 *   and D_00230290 and D_00230298 hold the shot times. The two pairs of
 *   effects that state 4 deletes are not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AFB50; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1AFB50 */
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

extern void *D_001FF398;
extern Sound *D_00211A4C;
extern Sound *D_00211A50;
extern Tuning D_00222D90;
extern int D_00223780;
extern const float D_00230290[2];
extern const float D_00230298[5];
extern Pool D_00238AF8[];

extern int func_014960(const Vec3 *a, const Vec3 *b);
extern void *func_019968(void);
extern float func_0267A8(void);
extern int func_027B98(void);
extern float func_07D0C0(void *actor);
extern int func_07D0E8(void *actor, int mode);
extern void func_07D188(Turret *turret, float start, unsigned int animation);
extern void func_081000(void *owner, Sound *sound, char **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_081168(char *record);
extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_08D080(Vec3 *position, unsigned int color, float size);
extern void func_095BC8(Pool *pool, unsigned int index);
extern void func_097D08(void *effect);
extern void func_122420(void *out, void *in, float angle);
extern void func_1B03E0(void *turret, int state);
extern void func_1B0BB0(Turret *turret);

static __inline__ float GetTuning(int level, int column)
{
    return D_00222D90.values[level - 1][func_027B98()][column];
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
        func_081000(turret, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static __inline__ void GetPlayerOffset(Vec3 *offset, const Vec3 *from)
{
    const Vec3 *player;

    offset->y = 0.0f;
    player = func_019968();
    offset->x = from->x - player->x;
    offset->z = from->z - player->z;
}

static __inline__ int SeesPlayer(Config *config)
{
    return func_084D08(config->area, func_019968());
}

static __inline__ void DeleteEffect(void *effect)
{
    if (effect == D_001FF398) {
        D_001FF398 = 0;
    } else {
        func_097D08(effect);
    }
}

static __inline__ void FreeSlot(Pool *pool, unsigned short *slot)
{
    if (*slot != 0xFFFF) {
        func_095BC8(pool, *slot);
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

void func_1AFB50(Turret *turret)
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
        func_07D188(turret, 0.0f, 0);
        level = D_00223780;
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
            func_08D080(&position, 0xFF0000FF, 10.0f);
        }
        if (func_07D0E8(turret, 0)) {
            func_1B03E0(turret, 3);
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
        if (work->hum == 0 && D_00223780 == 6) {
            PlaySound(turret, D_00211A50, &work->hum);
        }
        if (work->charge == 0 && work->powered) {
            PlaySound(turret, D_00211A4C, &work->charge);
        }
        Copy(&position, &turret->position);
        position.y += 1.0f;
        if (config->glows) {
            func_08D080(&position, 0xFF0000FF, UpdateGlow(work));
        }
        GetPlayerOffset(&offset, &turret->position);
        angle = 0.01f;
        if (func_014960(&turret->forward, &offset)) {
            angle = -angle;
        }
        func_122420(&turret->forward, &turret->forward, angle);
        turret->right.x = turret->forward.z;
        turret->right.y = 0.0f;
        turret->right.z = -turret->forward.x;
        time = func_07D0C0(turret);
        if (work->powered) {
            count = 5;
            next = D_00230298[turret->shot];
        } else {
            count = 2;
            next = D_00230290[turret->shot];
        }
        if (turret->shot < count) {
            if (time >= next) {
                func_1B0BB0(turret);
                turret->shot++;
            }
        } else if (func_07D0E8(turret, 1)) {
            if (!SeesPlayer(config)) {
                func_1B03E0(turret, 6);
            } else if (work->fired && work->powered) {
                func_1B03E0(turret, 4);
            } else {
                turret->shot = 0;
                work->fired = 1;
            }
        }
        break;
    }
    case 4:
        turret->timer += 1.0f / 30.0f;
        if (turret->timer >= func_0267A8()) {
            unsigned int i;

            func_1B03E0(turret, 3);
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
        if (func_07D0E8(turret, 0)) {
            func_1B03E0(turret, 3);
        }
        break;
    case 6:
        if (SeesPlayer(config)) {
            func_1B03E0(turret, 3);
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
                func_081168(work->hum);
                work->hum = 0;
            }
            if (work->active) {
                FreeSlot(&D_00238AF8[work->set], &work->slot);
                work->active = 0;
            }
            func_1B03E0(turret, 0);
        }
    }
}
