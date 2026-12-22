/* RAC5 role
 * Symbol: func_1F0B48
 * Name: UpdateDamageEffects
 * Kind: descriptive
 * Subsystem: Effects / Vehicle damage
 * Confidence: medium
 * Behavior: Turns the missing fraction of a value into a damage stage. At
 *   stage 0 it stops the running sound. At later stages it starts a sound when
 *   none is playing, emits a burst of 5 to 9 particles each time a countdown
 *   reaches zero and restarts the countdown with a random length, and streams
 *   particles at a rate taken from a table by stage. At stage 1 the stream
 *   stops nine calls after each burst.
 * Evidence: func_083F98 and func_083E30 stop and start the sound,
 *   func_109270 and func_0E6E78 receive the particle settings and counts, and
 *   func_1F1188 returns the random delay. That the input is remaining health
 *   is inferred from the stages, and the kind of object is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1F0B48; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1F0B48 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object {
    char pad00[0x30];
    Vec3 position;
} Object;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float min;
    float max;
    float pitch;
} Sound;

typedef struct Damage {
    float pending;
    unsigned short delay;
    unsigned short bursts;
    char *sound;
} Damage;

typedef struct Burst {
    Vec3 position;
    float speed_low;
    float speed_high;
    float size_low;
    float size_high;
    float scale;
    float *colors;
} Burst;

typedef struct Smoke {
    Object *object;
    float angle;
    float *colors;
} Smoke;

typedef struct System {
    int list;
    int flags;
} System;

extern int D_00222D1C;
extern int D_00222D20;
extern Sound *D_00222D24;
extern float D_00245378[4];
extern float D_00245388[];
extern float D_003B42C0[];

extern int rand(void);
extern float floorf(float x);
extern int func_204438(float x);
extern int func_1F1188(float fraction);
extern void func_083F98(char *sound);
extern void func_083E30(Object *o, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume, float min, float max, float pitch);
extern void func_109270(int list, Burst *burst, int count, float a, float b);
extern void func_0E6E78(System *system, Smoke *smoke, int count, float first, float interval);

static __inline__ void PlaySound(Object *o, Sound *sound, char **handle)
{
    if (sound != 0)
        func_083E30(o, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->min, sound->max, sound->pitch);
}

static __inline__ int RandInt(int low, int count)
{
    return rand() % count + low;
}

static __inline__ void Copy(Vec3 *to, Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void EmitBurst(Object *o, float scale)
{
    Burst burst;
    int count;

    Copy(&burst.position, &o->position);
    burst.colors = D_00245388;
    burst.speed_low = 0.1f;
    burst.speed_high = 0.25f;
    burst.scale = scale;
    burst.size_low = 0.2f;
    burst.size_high = 0.5f;
    count = RandInt(5, 5);
    func_109270(D_00222D20, &burst, count, 0.0f, 0.0f);
}

static __inline__ void Stream(int list, Smoke *smoke, float *pending, float rate)
{
    float interval = rate == 0.0f ? 0.0f : 1.0f / rate;
    float before = *pending;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        System system;

        system.list = list;
        system.flags = 0;
        func_0E6E78(&system, smoke, (int)whole, (1.0f - before) * interval, interval);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

static __inline__ void EmitSmoke(Object *o, float *pending, float rate)
{
    Smoke smoke;

    smoke.angle = 0.5235988f;
    smoke.colors = D_003B42C0;
    smoke.object = o;
    Stream(D_00222D1C, &smoke, pending, rate);
}

void func_1F0B48(Damage *damage, Object *o, Object *source, float health, float scale)
{
    float worn = 1.0f - health;
    int stage = func_204438(worn * 4.0f);

    if (stage == 0) {
        if (damage->sound != 0)
            func_083F98(damage->sound);
    } else if (stage == 1) {
        if (damage->sound == 0)
            PlaySound(source, D_00222D24, &damage->sound);
        if (damage->delay == 0) {
            EmitBurst(o, scale);
            damage->delay = func_1F1188(worn);
            damage->bursts = 9;
        }
        damage->delay--;
        if (damage->bursts != 0) {
            EmitSmoke(o, &damage->pending, D_00245378[stage - 1]);
            damage->bursts--;
        }
    } else {
        if (damage->sound == 0)
            PlaySound(source, D_00222D24, &damage->sound);
        if (damage->delay == 0) {
            EmitBurst(o, scale);
            damage->delay = func_1F1188(worn);
        }
        damage->delay--;
        EmitSmoke(o, &damage->pending, D_00245378[stage - 1]);
    }
}
