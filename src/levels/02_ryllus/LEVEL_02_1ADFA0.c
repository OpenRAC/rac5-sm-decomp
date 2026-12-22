/* RAC5 role
 * Symbol: func_1ADFA0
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
 *   func_0872A0 starts a positional sound for an object and func_024B98
 *   returns an entry of the sound table. The number 8 is taken as the particle
 *   count and is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1ADFA0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1ADFA0 */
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

extern int D_0021D93C;
extern int D_0021D940;
extern const BurstParameters D_0023CA80;
extern const BurstParameters D_0023CAA8;

extern void func_0F5AE0(unsigned int index, float *pos);
extern unsigned int func_024B98(unsigned int index);
extern void func_0872A0(Obj *o, int sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_1F6A80(int a, int b, Burst *burst, int count, float f0, float f1);

static __inline__ void AddScaled(float *d, const float *p, const float *v, float k)
{
    d[0] = p[0] + v[0] * k;
    d[1] = p[1] + v[1] * k;
    d[2] = p[2] + v[2] * k;
}

void func_1ADFA0(Obj *o)
{
    Burst burst;
    const Sound *sound;

    AddScaled(burst.pos, o->pos, o->vel, 0.2f);
    burst.parameters = &D_0023CA80;
    burst.f_0C = 0.05f;
    burst.f_18 = 0.5f;
    burst.f_10 = 0.3f;
    burst.f_14 = 0.2f;
    func_0F5AE0(0x1D, burst.pos);
    sound = (const Sound *)func_024B98(2);
    if (sound != 0) {
        func_0872A0(o, (int)sound, 0, 0, 0, 0, 0, 1, sound->f_14, sound->f_18, sound->f_1C, sound->f_20);
    }
    func_1F6A80(D_0021D93C, D_0021D940, &burst, 8, 0.0f, 0.0f);
    burst.f_10 = 0.3f;
    burst.f_14 = 0.2f;
    burst.f_18 = 0.0f;
    burst.parameters = &D_0023CAA8;
    burst.f_0C = 0.1f;
    func_1F6A80(D_0021D93C, D_0021D940, &burst, 8, 0.0f, 0.0f);
}
