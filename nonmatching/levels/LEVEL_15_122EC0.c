/* USA LEVEL_15:0x122EC0. Updates the lifetime and contact state of a particle list and mixes
 * positional sound. The pinned GNU EE profile at -O2 -G0 links 1468 of
 * 1676 bytes at both placements, with 409 differing words from +0x8.
 * Revisit the trace output lifetime, the particle copy and loop audio
 * branching. The retail caller uses the hit time on the gated path after
 * the trace call, regardless of the trace result.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0x0c];
    float maximum_hit_time;
    unsigned char reserved_10[0x18];
    unsigned char effect_parameters[8];
    float time_step;
    unsigned char reserved_34[0x28];
    float trace_length;
} ParticleParameters;

typedef struct {
    float time, hit_time;
    Vec3 position, direction;
    ParticleParameters *parameters;
} Particle;

typedef struct ParticleList {
    struct ParticleList *prev, *next;
    Particle *particles;
    unsigned short first, count;
} ParticleList;

typedef struct {
    unsigned char reserved_00[0x08];
    float parameter_08, parameter_0c, parameter_10;
    unsigned char reserved_14[0x14];
    float gain;
} SoundParameters;

typedef struct SoundObject SoundObject;
typedef struct Voice {
    unsigned char reserved_00[0x14];
    float gain;
    unsigned char reserved_18[0x0c];
    Vec3 position;
} Voice;

typedef struct {
    unsigned char object[0x10];
    float range_squared;
} SoundRange;

extern struct {
    unsigned char reserved_00[0x44050];
    Vec3 center;
    float radius;
} D_002A8B58;
extern Vec3 D_002ECBA8;
extern struct {
    unsigned char reserved_00[0x30];
    Vec3 position;
} D_00177D78;
extern Vec3 D_00177DA8;
extern struct {
    unsigned char reserved_00[0x244];
    SoundRange looping_sound;
    unsigned char reserved_258[0x28];
    SoundRange hit_sound;
} D_002F2FE0;
extern SoundParameters D_0015D5C8[], D_0015DB48;
extern float D_0015DAEC;
extern unsigned char D_0016C5D8[];
extern Voice *D_002F2CFC;

extern int func_0DEAE0(float *time, const Vec3 *position, const Vec3 *direction,
                       const Vec3 *center, float maximum_hit_time, float radius_squared);
extern void func_115318(int type, const Vec3 *position, const void *settings, const Vec3 *direction);
extern void func_137228(const Vec3 *position, const Vec3 *direction, void *effect_parameters);
extern Voice *func_12B2C0(int index, SoundObject *obj, void *position, void **out,
                         float f0, float f1, float gain, float f3);
extern void func_12B488(int *slot, int id);

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Add(Vec3 *out, const Vec3 *base, const Vec3 *delta)
{
    out->x = base->x + delta->x;
    out->y = base->y + delta->y;
    out->z = base->z + delta->z;
}

static __inline__ float DistanceSquared(const Vec3 *first, const Vec3 *second)
{
    float x = first->x - second->x;
    float y = first->y - second->y;
    float z = first->z - second->z;
    return x * x + y * y + z * z;
}

void func_122EC0(ParticleList *head)
{
    Vec3 center;
    float radius_squared = D_002A8B58.radius * D_002A8B58.radius;
    float gain = 0.0f;
    float hit_time;
    ParticleList *list;
    float listener_distance;

    center.x = D_002A8B58.center.x;
    center.y = D_002A8B58.center.y;
    center.z = D_002A8B58.center.z;
    for (list = head->next; list != head; list = list->next) {
        Particle *first = list->particles + list->first;
        Particle *end = first + list->count;
        Particle *particle = first;
        do {
            ParticleParameters *parameters = particle->parameters;
            float time = particle->time - parameters->time_step;
            if (time <= 0.0f) {
                *particle = *--end;
                continue;
            }

            if (particle->hit_time == 0.0f) {
                Vec3 current;
                float distance;
                Scale(&current, &particle->direction, time);
                Add(&current, &particle->position, &current);
                distance = DistanceSquared(&center, &current);
                if (distance < radius_squared) {
                    Vec3 start, trace, contact, direction;
                    Add(&start, &particle->position, &particle->direction);
                    Scale(&trace, &particle->direction, -parameters->trace_length);
                    func_0DEAE0(&hit_time, &start, &trace, &D_002ECBA8,
                                parameters->maximum_hit_time, radius_squared);
                    Scale(&contact, &trace, hit_time);
                    Add(&contact, &start, &contact);
                    Scale(&direction, &trace, -1.0f);
                    time = 1.0f - hit_time * parameters->trace_length;
                    func_115318(2, &contact, D_0016C5D8, &direction);
                    func_137228(&contact, &trace, particle->parameters->effect_parameters);
                    particle->hit_time = time;
                    distance = DistanceSquared(&D_00177DA8, &contact);
                    if (!(D_002F2FE0.hit_sound.range_squared < distance)) {
                        const SoundParameters *sound = &D_0015DB48;
                        func_12B2C0(0x20, (SoundObject *)&D_002F2FE0.hit_sound, &contact, 0,
                                    sound->parameter_0c, sound->parameter_10, sound->gain,
                                    sound->parameter_08);
                    }
                } else if (distance < 400.0f) {
                    float weight = 20.0f - __builtin_sqrtf(distance);
                    weight += __builtin_fabsf(weight);
                    gain += (weight + 26.0f - __builtin_fabsf(26.0f - weight)) * 0.25f;
                }
            }

            particle->time = time;
            ++particle;
        } while (particle != end);
        list->count = end - (list->particles + list->first);
    }

    gain *= 1.0f / 65.0f;
    if (0.02f < gain) {
        SoundRange *range = &D_002F2FE0.looping_sound;
        const SoundParameters *sound = &D_0015D5C8[0x1d];
        Voice **slot = &D_002F2CFC;
        gain = gain < 1.0f ? gain : 1.0f;
        listener_distance = DistanceSquared(&D_00177D78.position, &D_002ECBA8);
        if (*slot != 0) {
            (*slot)->position = D_002ECBA8;
            if (range->range_squared <= listener_distance)
                func_12B488((int *)slot, 0x1d);
        } else if (!(range->range_squared < listener_distance)) {
            func_12B2C0(0x1d, (SoundObject *)range, &D_002ECBA8, (void **)slot,
                        sound->parameter_0c, sound->parameter_10, sound->gain * gain,
                        sound->parameter_08);
        }
        if (*slot != 0)
            (*slot)->gain = D_0015DAEC * gain;
    } else {
        func_12B488((int *)&D_002F2CFC, 0x1d);
    }
}
