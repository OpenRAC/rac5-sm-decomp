/* RAC5 role
 * Symbol: func_15AFF0
 * Name: UpdateMeteorController
 * Kind: descriptive
 * Subsystem: Multiplayer / Meteor shower
 * Confidence: high
 * Behavior: Counts the timer of the controller down by one and returns while
 *   it is still positive. Otherwise it picks a random speed and height from
 *   the configured ranges and a random horizontal offset inside the configured
 *   radius, creates an object of class 0x52ADDBE4 and, when that succeeds,
 *   gives it the position and passes the speed to func_15ABF8. The timer is
 *   then reset to the configured interval.
 * Evidence: The function is the update slot of the class MeteorController.
 *   The class is looked up by key in the level table D_001B48A0 and created
 *   with func_06F830, and func_15ABF8 builds a random basis for the new
 *   object. The offset is used as the position itself, so its reference point
 *   is the world origin.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15AFF0; one complete USA placement
 */

/* LEVEL_16.REL:0x15AFF0 */
typedef struct SpawnConfig {
    float heightMin;
    float heightMax;
    float radius;
    float speedMin;
    float speedMax;
    float interval;
} SpawnConfig;

typedef struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x18];
    SpawnConfig *config;
    char pad58[0x18];
    float timer;
} Obj;

typedef struct Mod {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Mod;

typedef struct Mgr {
    char pad00[0x34];
    Mod *mods;
    unsigned int count;
} Mgr;

extern Mgr *D_001B48A0;
extern float D_001CCC80[16];

extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern Obj *func_06F830(Mod *mod, unsigned int key, float *frame, int flags);
extern void func_15ABF8(Obj *o, float v);

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ Mod *FindMod(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001B48A0->count; i++) {
        if (D_001B48A0->mods[i].key == key)
            return &D_001B48A0->mods[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int key, float *frame, int flags)
{
    Mod *mod = FindMod(key);

    if (mod == 0)
        return 0;
    return func_06F830(mod, key, frame, flags);
}

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

void func_15AFF0(Obj *o)
{
    SpawnConfig *config;
    float pos[3];
    float speed;
    float height;
    float angle;
    float radius;
    Obj *meteor;

    o->timer = o->timer - 1.0f;
    if (!(o->timer <= 0.0f))
        return;
    config = o->config;
    speed = RandomRange(config->speedMin, config->speedMax);
    height = RandomRange(config->heightMin, config->heightMax);
    angle = Random() * 2.0f * 3.1415927f;
    pos[0] = cosf(angle);
    pos[2] = sinf(angle);
    radius = config->radius;
    radius = radius * Random();
    pos[1] = height;
    pos[0] = pos[0] * radius;
    pos[2] = pos[2] * radius;
    meteor = Spawn(0x52ADDBE4, D_001CCC80, 0xFF);
    if (meteor != 0) {
        Copy3(meteor->pos, pos);
        func_15ABF8(meteor, speed);
    }
    o->timer = config->interval;
}
