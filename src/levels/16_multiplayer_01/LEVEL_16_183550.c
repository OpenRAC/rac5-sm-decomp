/* RAC5 role
 * Symbol: func_183550
 * Name: SpawnObjectParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Plays a sound at an object and spawns two moving particles and
 *   one more particle around it. Each moving particle gets a random speed
 *   along the reference vector, a small upward speed and a start point at
 *   random offsets along the three axes of the object. The last particle
 *   starts half a unit above the object.
 * Evidence: SND_PlayPositionalSound gets the sound D_001BE404 and the object
 *   position, the reference vector comes from func_000DD0 or from D_001CCC80,
 *   func_1043B8 turns the speed into the object frame, and the two spawn calls
 *   use handles of D_002E5C88. What the particles look like is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x183550; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x183550 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Object;

typedef struct {
    int pad_00;
    int effect_04;
    int effect_08;
} Handles;

extern void *D_001BE404;
extern unsigned int D_001A1AE4;
extern Vec4 D_001CCC80;
extern Handles D_002E5C88;
extern char D_002E5C40;
extern char D_001BE408;

extern int rand(void);
extern void *FillMemory(void *p, int value, unsigned int size) __asm__("memset");
extern void SND_PlayPositionalSound(void *sound, Vec4 *pos, float delay, void **handle, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern Vec4 *func_000DD0(void);
extern void func_1043B8(Vec4 *out, Object *m, Vec4 *v);
extern void func_195678(int emitter, char *profile, Vec3 *pos, Vec4 *velocity, int count, float a, float b);
extern void func_1945A8(int emitter, char *profile, Vec3 *pos, int count, float a, float b);

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return Random() * range + lo;
}

static __inline__ int RandomBelow(int n)
{
    return rand() % n;
}

static __inline__ void AddScaled(Vec4 *o, Vec4 *a, Vec4 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static __inline__ void Scale(Vec4 *o, float k, Vec4 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ Vec3 *SetPoint(Vec3 *o, Vec4 *v)
{
    *o = *(Vec3 *)v;
    return o;
}

static __inline__ void Copy(Vec4 *o, Vec4 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
    o->w = v->w;
}

void func_183550(Object *o)
{
    Vec4 drift;
    Vec4 v;
    Vec4 pos;
    Vec3 point;
    Vec4 *wind;
    float t;
    unsigned int i;

    if (D_001BE404 != 0) {
        SND_PlayPositionalSound(D_001BE404, &o->pos, 0.0f, 0, D_001A1AE4);
    }
    wind = func_000DD0() != 0 ? func_000DD0() : &D_001CCC80;
    FillMemory(&v, 0, sizeof(v));
    v.x = wind->x;
    v.z = wind->z;
    drift = v;
    for (i = 0; (float)i < 2.0f; i++) {
        Scale(&v, Random() * 0.060000002f, &drift);
        v.y = RandomRange(0.0f, 0.02f);
        Copy(&pos, &o->pos);
        t = RandomRange(0.0f, 0.4f);
        if (RandomBelow(2)) {
            t = -t;
        }
        AddScaled(&pos, &pos, &o->right, t);
        t = RandomRange(0.3f, 0.7f);
        AddScaled(&pos, &pos, &o->up, t);
        t = RandomRange(0.0f, 0.4f);
        if (RandomBelow(2)) {
            t = -t;
        }
        AddScaled(&pos, &pos, &o->forward, t);
        if (RandomBelow(2)) {
            v.x = -v.x;
            v.z = -v.z;
        }
        func_1043B8(&v, o, &v);
        rand();
        func_195678(D_002E5C88.effect_04, &D_002E5C40, SetPoint(&point, &pos), &v, 1, 0.0f, 0.0f);
    }
    Copy(&v, &o->pos);
    v.y += 0.5f;
    func_1945A8(D_002E5C88.effect_08, &D_001BE408, SetPoint((Vec3 *)&pos, &v), 1, 0.0f, 0.0f);
}
