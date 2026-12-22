/* RAC5 role
 * Symbol: func_18A060
 * Name: FireBeamAtRandomTarget
 * Kind: descriptive
 * Subsystem: Weapons / Beam attack
 * Confidence: high
 * Behavior: Collects up to 16 objects within 10 units of the actor, picks
 *   one at random and gives up when it is not alive or has no hit method. It
 *   spawns the beam object of class 0x1A18363D, plays one of three random
 *   sounds, stores the owner and the target, and draws the three beam parts
 *   from a point half a unit above the owner to the target; returns 1 on
 *   success, else 0.
 * Evidence: func_18A580 tests the target's state, func_073978 creates an
 *   object from a class entry, func_077DD0 plays a positional sound and
 *   func_077BB0 fills the target point. func_067680 is called once for each of
 *   the three 60-byte parts.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x18A060; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x18A060 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    void *hit;
} ActorMethods;

typedef struct Actor {
    char pad_00[0x10];
    Vec3 axis;
    char pad_1C[0x14];
    Vec3 position;
    char pad_3C[4];
    ActorMethods *methods;
    char pad_44[0x14];
    void *work;
} Actor;

typedef struct {
    char pad_00[0x24];
    unsigned int signature;
    char pad_28[0x44 - 0x28];
} ActorClass;

typedef struct {
    char pad_00[0x34];
    ActorClass *classes;
    unsigned int count;
} Level;

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

typedef struct {
    char pad_00[0x3C];
} BeamPart;

typedef struct {
    Actor *owner;
    Actor *target;
    BeamPart parts[3];
    Vec3 from;
    Vec3 to;
    unsigned char phase;
} Beam;

extern Level *D_001DA190;
extern char D_001DC0C0[];

extern int rand(void);
extern int func_01AEF8(Actor **found, int limit, const Vec3 *position, int include, int exclude, int a5, int a6, float radius);
extern int func_18A580(Actor *actor);
extern Actor *func_073978(ActorClass *cls, int a1, int a2, int a3);
extern SoundPreset *func_000A68(unsigned int index);
extern void func_077DD0(Actor *actor, SoundPreset *sound, void **handle, int loop, int c4, int b1,
                        unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern void func_077BB0(Actor *actor, Vec3 *out, int follow, int drift);
extern void func_067680(BeamPart *part, void *shape, const Vec3 *from, const Vec3 *to, const Vec3 *axis);

static __inline__ ActorClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_001DA190->count; i++) {
        if (D_001DA190->classes[i].signature == signature)
            return &D_001DA190->classes[i];
    }
    return 0;
}

static __inline__ Actor *Spawn(unsigned int signature)
{
    ActorClass *cls = FindClass(signature);

    if (cls == 0)
        return 0;
    return func_073978(cls, 0, 0, 0xFF);
}

static __inline__ int Random(int count)
{
    return rand() % count;
}

static __inline__ void PlayPreset(Actor *actor, SoundPreset *sound)
{
    if (sound)
        func_077DD0(actor, sound, 0, 0, 0, 0, 0, 1,
                    sound->setting[0], sound->setting[1], sound->setting[2], sound->setting[3]);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void UpdateBeam(Beam *beam)
{
    unsigned int i;

    Copy(&beam->from, &beam->owner->position);
    beam->from.y += 0.5f;
    for (i = 0; i < 3; i++) {
        func_067680(&beam->parts[i], D_001DC0C0, &beam->from, &beam->to, &beam->owner->axis);
    }
}

int func_18A060(Actor *actor)
{
    Actor *found[16];
    Actor *owner = *(Actor **)actor->work;
    Actor *target;
    Actor *effect;
    Beam *beam;
    int count;

    count = func_01AEF8(found, 16, &actor->position, 0x169, 0x101, 2, 1, 10.0f);
    if (count == 0)
        return 0;
    target = found[Random(count)];
    if (func_18A580(target) == 0 || target->methods->hit == 0)
        return 0;
    effect = Spawn(0x1A18363D);
    if (effect) {
        beam = (Beam *)effect->work;
        PlayPreset(effect, func_000A68(Random(3) + 3));
        beam->owner = owner;
        beam->target = target;
        beam->phase = 0;
        func_077BB0(target, &beam->to, 0, 0);
        UpdateBeam(beam);
        return 1;
    }
    return 0;
}
