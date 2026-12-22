/* RAC5 role
 * Symbol: func_0FDEA0
 * Name: FireGunByKind
 * Kind: descriptive
 * Subsystem: Giant Clank / Mounted guns
 * Confidence: medium
 * Behavior: Starts the muzzle effect of one of twelve gun kinds at a
 *   position and direction. Kinds 0, 1 and 8 and kinds 2, 3 and 11 emit a
 *   flash particle and then a shot particle from two style tables, kinds 4, 5,
 *   9 and 10 start a light and a beam emitter, kind 7 starts a light and a
 *   shell emitter, and kind 6 starts nothing. Every kind then plays its sound
 *   when the listener is within the range of the sound group. Returns nothing.
 * Evidence: func_07B5A8 emits a particle, func_122DC0 and func_123FA0 emit
 *   one with a velocity, func_120490 and func_0FCAE0 emit from the two emitter
 *   arrays that LEVEL_15:0FE260 sets up, and func_12B2C0 starts a positional
 *   sound. LEVEL_15:0FEB88 calls it with the muzzle position and direction.
 *   The weapon names of the kinds are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FDEA0, LEVEL_21.REL + 0x0FDEA0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FDEA0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int particle;
    float params[6];
    int flash;
    float flash_params[18];
} BurstStyle;

typedef struct {
    int particle;
    float params[24];
    int flash;
    float flash_params[18];
} StreakStyle;

typedef struct {
    int unk_00;
    unsigned int light;
    char pad_08[0x78];
} BeamStyle;

typedef struct {
    int unk_00;
    unsigned int light;
    float light_size;
    char pad_0C[0x148];
} ShellStyle;

typedef struct {
    char bytes[0x60];
} Emitter;

typedef struct {
    float alpha;
    Vec3 position;
    const float *params;
} Flash;

typedef struct {
    char pad_00[0x20];
    int handles[1];
} ParticleHandles;

typedef struct {
    void *sound;
    void *next;
    void *prev;
    int count;
    float range;
} SoundGroup;

typedef struct {
    char pad_00[8];
    float pitch;
    float inner_range;
    float outer_range;
    char pad_14[0x14];
    float volume;
} SoundInfo;

typedef struct {
    float axes[12];
    Vec3 position;
} Listener;

extern int D_0016F938[12];
extern int D_0016F968[12];
extern int D_0016F998[12];
extern int D_0016F9C8[12];
extern BurstStyle D_0015BA90[];
extern StreakStyle D_0015BBC8[];
extern BeamStyle D_0016F838[];
extern ShellStyle D_0015BD28[];
extern Emitter D_002ECDD8[];
extern Emitter D_002ECE98[];
extern ParticleHandles D_002A8B58;
extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;

extern Flash *func_07B5A8(int *count, int handle, int number);
extern void func_122DC0(int handle, const Vec3 *position, const Vec3 *direction, const float *params);
extern void func_123FA0(int handle, const Vec3 *position, const Vec3 *direction, const float *params);
extern void func_114BB0(unsigned int index, const Vec3 *position);
extern void func_114D40(unsigned int index, const Vec3 *position, const Vec3 *direction, float size);
extern void func_120490(Emitter *emitter, const Vec3 *position, const Vec3 *direction);
extern void func_0FCAE0(Emitter *emitter, const Vec3 *position, const Vec3 *direction);
extern void *func_12B2C0(int sound, SoundGroup *group, const Vec3 *position, void **voice, float inner_range, float outer_range, float volume,
                         float pitch);
extern void func_12B488(void **voice, int sound);

static __inline__ int GetHandle(int index)
{
    return D_002A8B58.handles[index];
}

static __inline__ void EmitFlash(int handle, const Vec3 *position, const float *params)
{
    int count;
    Flash *flash = func_07B5A8(&count, handle, 1);

    if (count != 0) {
        flash->alpha = 1.0f;
        flash->position = *position;
        flash->params = params;
    }
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void PlayNear(int sound, const Vec3 *position, void **voice)
{
    Listener *listener;
    SoundGroup *group;
    SoundInfo *info;

    if (voice != 0 && *voice != 0)
        func_12B488(voice, sound);
    listener = &D_00177D78;
    group = &D_002F2FE0[sound];
    if (DistanceSquared(&listener->position, position) > group->range)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, position, voice, info->inner_range, info->outer_range, info->volume, info->pitch);
}

void func_0FDEA0(int kind, const Vec3 *position, const Vec3 *direction)
{
    switch (kind) {
    case 0:
    case 1:
    case 8: {
        BurstStyle *style = &D_0015BA90[D_0016F938[kind]];

        EmitFlash(GetHandle(style->flash), position, style->flash_params);
        func_122DC0(GetHandle(style->particle), position, direction, style->params);
        break;
    }
    case 2:
    case 3:
    case 11: {
        StreakStyle *style = &D_0015BBC8[D_0016F968[kind]];

        EmitFlash(GetHandle(style->flash), position, style->flash_params);
        func_123FA0(GetHandle(style->particle), position, direction, style->params);
        break;
    }
    case 4:
    case 5:
    case 9:
    case 10: {
        int beam = D_0016F998[kind];

        func_114BB0(D_0016F838[beam].light, position);
        func_120490(&D_002ECDD8[beam], position, direction);
        break;
    }
    case 7: {
        int shell = kind - 7;

        func_114D40(D_0015BD28[shell].light, position, direction, D_0015BD28[shell].light_size);
        func_0FCAE0(&D_002ECE98[shell], position, direction);
        break;
    }
    case 6:
        break;
    }
    {
        int sound = D_0016F9C8[kind];

        if (sound != -1)
            PlayNear(sound, position, 0);
    }
}
