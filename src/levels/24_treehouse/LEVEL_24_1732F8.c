/* RAC5 role
 * Symbol: func_1732F8
 * Name: UpdateMiniTurretRocket
 * Kind: descriptive
 * Subsystem: Weapons / Projectile
 * Confidence: high
 * Behavior: Counts the timer at 0x70 down by one when it is not zero and
 *   removes the rocket when it runs out. Otherwise probes 0.6 along the vector
 *   at 0x20; on a hit it plays sound 3 and removes the rocket, without a hit
 *   it moves the position by 0.6 times that vector.
 * Evidence: The class callback table names this slot
 *   MiniTurretRocket::update; func_076D68 releases the object, func_022010
 *   looks up the sound that func_07B0B0 starts. The layout of the hit record
 *   filled by func_01FC78 is still unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1732F8; one complete USA placement
 */

/* LEVEL_24.REL:0x1732F8 */
typedef struct Sound {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct Obj {
    char pad0[0x20];
    float vel[4];
    float pos[3];
    char pad1[0x70 - 0x3C];
    float timer;
} Obj;

typedef struct Hit {
    char pad0[0x20];
} Hit;

extern unsigned int func_022010(unsigned int index);
extern int func_01FC78(float length, float *distance, Hit *hit, float *pos, float *dir, int mask, int value, int reject);
extern void func_07B0B0(Obj *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_076D68(Obj *o, int notify);

static __inline__ int Probe(Obj *o, float length)
{
    Hit hit;
    float distance;

    return func_01FC78(length, &distance, &hit, o->pos, o->vel, 0x28, 0, 0) & 0xFF;
}

static __inline__ void AddScaled3(float *dst, float *b, float k)
{
    dst[0] = dst[0] + b[0] * k;
    dst[1] = dst[1] + b[1] * k;
    dst[2] = dst[2] + b[2] * k;
}

static __inline__ void PlaySound(Obj *o, unsigned int index)
{
    Sound *s = (Sound *)func_022010(index);

    if (s != 0) {
        func_07B0B0(o, s, 0, 0, 0, 0, 0, 1, s->f14, s->f18, s->f1C, s->f20);
    }
}

void func_1732F8(Obj *o)
{
    if (o->timer != 0.0f) {
        o->timer = o->timer - 1.0f;
        if (o->timer <= 0.0f) {
            func_076D68(o, 1);
            return;
        }
    }
    if (Probe(o, 0.6f)) {
        PlaySound(o, 3);
        func_076D68(o, 1);
    } else {
        AddScaled3(o->pos, o->vel, 0.6f);
    }
}
