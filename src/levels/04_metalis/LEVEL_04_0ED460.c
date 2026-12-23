/* RAC5 role
 * Symbol: func_0ED460
 * Name: SpawnSurfaceParticleFromDef
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Emits one particle at a position and direction from a definition
 *   record. The start size, the end size, the life and the grow time are drawn
 *   at random between the two limits of the record, and the fade time is a
 *   fixed part of the life. The kind, color, flag and index of the record are
 *   passed on unchanged.
 * Evidence: func_0EE220 looks up the emitter for the kind, index and flag
 *   and emits one particle; its parameters give the names of the fields.
 *   func_204438 converts a float to an unsigned integer. That the record is a
 *   definition shared by several effects is inferred.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0ED460; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0ED460 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int kind;
    float start_min;
    float start_max;
    float end_min;
    float end_max;
    unsigned int life_min;
    unsigned int life_max;
    unsigned int grow_min;
    unsigned int grow_max;
    float fade_part;
    unsigned int color;
    unsigned int flag;
    int index;
} ParticleDef;

extern int rand(void);

extern unsigned int func_204438(float value);
extern void func_0EE220(int kind, const Vec3 *position, const Vec3 *direction, float start, float end,
                        unsigned int life, unsigned int grow, unsigned int fade, unsigned int color,
                        unsigned int flag, int index);

static __inline__ int RandomInt(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ int RandomIntRange(int low, int high)
{
    return low + RandomInt(high - low);
}

static __inline__ float RandomFloat(float limit)
{
    return limit * (rand() * 4.6566129e-10f);
}

static __inline__ float RandomFloatRange(float low, float high)
{
    return low + RandomFloat(high - low);
}

void func_0ED460(const Vec3 *position, const Vec3 *direction, const ParticleDef *def)
{
    unsigned int life = RandomIntRange(def->life_min, def->life_max);
    float start = RandomFloatRange(def->start_min, def->start_max);
    float end = RandomFloatRange(def->end_min, def->end_max);
    unsigned int grow = RandomIntRange(def->grow_min, def->grow_max);

    func_0EE220(def->kind, position, direction, start, end, life, grow, func_204438(def->fade_part * life),
                def->color, def->flag, def->index);
}
