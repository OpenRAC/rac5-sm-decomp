/* RAC5 role
 * Symbol: func_1847F8
 * Name: SpawnTrackedMarker
 * Kind: inferred
 * Subsystem: Medical Outpost / Objects
 * Confidence: medium
 * Behavior: Copies the frame D_00206CC0 with a cleared fourth column, looks
 *   up the class with key 0x42C4BC74 in the level table and creates an object
 *   from it; it returns 0 when the class or the object is missing. It then
 *   claims a slot number with func_1850A8, stores the owner and the slot in
 *   the object state, starts the sound D_001F7730 when it is set and
 *   initializes the state block at 0x1C with func_0747F0. Returns the new
 *   object.
 * Evidence: func_1850A8 records the object in a four-entry table and returns
 *   its index, and func_07E070 takes an object, a sound, a voice handle and
 *   four floats. What kind of object the key names and what the block set by
 *   func_0747F0 controls are unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1847F8; one complete USA placement
 */

/* LEVEL_05.REL:0x1847F8 */
typedef struct Mod {
    char pad00[0x24];
    unsigned int hash;
    char pad28[0x1C];
} Mod;

typedef struct Mgr {
    char pad00[0x34];
    Mod *mods;
    unsigned int count;
} Mgr;

typedef struct Sound {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct Voice Voice;

typedef struct State {
    char pad00[0x1C];
    char blend[0x30];
    void *owner;
    int pad50;
    Voice *voice;
    unsigned char slot;
    unsigned char b59;
} State;

typedef struct Obj {
    char pad00[0x58];
    State *state;
    char pad5C[0xC];
    unsigned int mask;
} Obj;

extern float D_00206CC0[16];
extern Mgr *D_001F5E10;
extern Sound *D_001F7730[1];
extern char D_001F7738[];

extern Obj *func_079BE0(Mod *mod, int a, float *frame, int b);
extern void func_1850A8(void *a0, int *a1);
extern void func_07E070(Obj *o, int sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);
extern int func_0747F0(char *dst, int a, int b, int c, char *table);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10->count; i++) {
        if (D_001F5E10->mods[i].hash == hash)
            return &D_001F5E10->mods[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int hash, int a, float *frame, int b)
{
    Mod *mod = FindMod(hash);

    if (mod == 0)
        return 0;
    return func_079BE0(mod, a, frame, b);
}

static __inline__ void CopyFrame(float *out, const float *m)
{
    out[8] = m[8];
    out[9] = m[9];
    out[10] = m[10];
    out[0] = m[0];
    out[1] = m[1];
    out[2] = m[2];
    out[4] = m[4];
    out[5] = m[5];
    out[6] = m[6];
    out[12] = m[12];
    out[13] = m[13];
    out[14] = m[14];
    out[15] = 1.0f;
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
}

static __inline__ void Play(Obj *o, const Sound *sound, Voice **handle)
{
    if (sound != 0)
        func_07E070(o, (int)sound, handle, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

Obj *func_1847F8(void *owner, void *target)
{
    float frame[16];
    int slot;
    Obj *o;
    State *s;

    CopyFrame(frame, D_00206CC0);
    o = Spawn(0x42C4BC74, 0, frame, 1);
    if (o == 0)
        return 0;
    s = o->state;
    o->mask = 0xFFFFFFFF;
    slot = -1;
    func_1850A8(o, &slot);
    s->slot = slot;
    s->owner = owner;
    s->b59 = 0;
    s->voice = 0;
    Play(o, D_001F7730[0], &s->voice);
    func_0747F0(s->blend, 4, 0x47, 0x48, D_001F7738);
    return o;
}
