/* USA LEVEL_01.REL:0x1979D0, 388 bytes. Start an indexed effect and an
 * optional positional sound, then emit two bursts from the same record.
 * Locally exact at LEVEL_01 with gnu-ee-trial. The other eleven placements
 * first differ at +0x14 after applying the reviewed call and data bindings.
 * Reopen when the two burst parameter records have independent
 * placement-local bindings accepted by the linker gate.
 */
typedef struct Voice Voice;
typedef struct BurstParameters BurstParameters;

typedef struct {
    float pos[3];
    float f_0c;
    float f_10;
    float f_14;
    float f_18;
    const BurstParameters *parameters;
} Burst;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
} SoundPreset;

typedef struct {
    char pad_00[0x10];
    float vel[3];
    char pad_1c[0x14];
    float pos[3];
} Obj;

extern int D_002088FC;
extern int D_00208900;
extern const BurstParameters D_00224CB0;
extern const BurstParameters D_00224CD8;

extern void func_0EF930(unsigned int index, float *pos);
extern unsigned int func_024238(unsigned int index);
extern void func_0809D0(Obj *obj, int sound, Voice **handle, int loop,
                        int mode, int option, unsigned char priority, int spatial,
                        float f0, float f1, float f2, float f3);
extern void func_1E1DE8(int a, int b, Burst *burst, int count, float f0, float f1);

static __inline__ void AddScaled(float *out, const float *pos, const float *vel, float scale)
{
    out[0] = pos[0] + vel[0] * scale;
    out[1] = pos[1] + vel[1] * scale;
    out[2] = pos[2] + vel[2] * scale;
}

void func_1979D0(Obj *obj)
{
    Burst burst;
    const SoundPreset *preset;
    float zero;

    AddScaled(burst.pos, obj->pos, obj->vel, 0.2f);
    burst.parameters = &D_00224CB0;
    burst.f_0c = 0.05f;
    burst.f_18 = 0.5f;
    burst.f_10 = 0.3f;
    burst.f_14 = 0.2f;
    func_0EF930(0x1D, burst.pos);

    preset = (const SoundPreset *)func_024238(2);
    if (preset != 0) {
        func_0809D0(obj, (int)preset, 0, 0, 0, 0, 0, 1,
                    preset->f_14, preset->f_18, preset->f_1c, preset->f_20);
    }

    zero = 0.0f;
    func_1E1DE8(D_002088FC, D_00208900, &burst, 8, zero, zero);
    burst.f_10 = 0.3f;
    burst.f_14 = 0.2f;
    burst.f_18 = zero;
    burst.parameters = &D_00224CD8;
    burst.f_0c = 0.1f;
    func_1E1DE8(D_002088FC, D_00208900, &burst, 8, zero, zero);
}
