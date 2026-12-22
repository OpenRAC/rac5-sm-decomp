/* RAC5 role
 * Symbol: func_1982C8
 * Name: SpawnFadingEffectEnd
 * Kind: inferred
 * Subsystem: Effects / Particle burst
 * Confidence: medium
 * Behavior: Runs when a moving effect object ends. At a point 0.2 of its
 *   velocity ahead of its position it starts an indexed effect, plays sound 2
 *   at the object when it is loaded, and emits two bursts of eight particles
 *   that use different parameter records.
 * Evidence: The accepted caller runs it immediately before it removes the
 *   object, either after a timeout or when the followed target is gone.
 *   func_081000 starts a positional sound for an object and func_023BA0
 *   returns an entry of the sound table. The number 8 is taken as the particle
 *   count and is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1982C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1982C8 */
typedef struct Voice Voice;
typedef struct BurstParameters BurstParameters;

typedef struct {
    float pos[3];
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    const BurstParameters *parameters;
} Burst;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

typedef struct {
    char pad_00[0x10];
    float vel[3];
    char pad_1C[0x14];
    float pos[3];
} Obj;

extern int D_002117CC;
extern int D_002117D0;
extern const BurstParameters D_0022D9E0;
extern const BurstParameters D_0022DA08;

extern void func_0EF270(unsigned int index, float *pos);
extern unsigned int func_023BA0(unsigned int index);
extern void func_081000(Obj *o, int sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_1E9740(int a, int b, Burst *burst, int count, float f0, float f1);

static __inline__ void AddScaled(float *d, const float *p, const float *v, float k)
{
    d[0] = p[0] + v[0] * k;
    d[1] = p[1] + v[1] * k;
    d[2] = p[2] + v[2] * k;
}

void func_1982C8(Obj *o)
{
    Burst burst;
    const Sound *sound;

    AddScaled(burst.pos, o->pos, o->vel, 0.2f);
    burst.parameters = &D_0022D9E0;
    burst.f_0C = 0.05f;
    burst.f_18 = 0.5f;
    burst.f_10 = 0.3f;
    burst.f_14 = 0.2f;
    func_0EF270(0x1D, burst.pos);
    sound = (const Sound *)func_023BA0(2);
    if (sound != 0) {
        func_081000(o, (int)sound, 0, 0, 0, 0, 0, 1, sound->f_14, sound->f_18, sound->f_1C, sound->f_20);
    }
    func_1E9740(D_002117CC, D_002117D0, &burst, 8, 0.0f, 0.0f);
    burst.f_10 = 0.3f;
    burst.f_14 = 0.2f;
    burst.f_18 = 0.0f;
    burst.parameters = &D_0022DA08;
    burst.f_0C = 0.1f;
    func_1E9740(D_002117CC, D_002117D0, &burst, 8, 0.0f, 0.0f);
}
