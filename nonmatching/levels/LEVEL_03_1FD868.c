/* USA LEVEL_03.REL:0x1FD868. Emits particles along a segment.
 * Pinned GNU EE emits 1352 of 1392 bytes and first differs at the entry.
 * Reopen with the emitter binding at each placement and a measured source form for the float RNG lifetimes.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float life_base;
    float unknown_04;
    float scale_base;
    char unknown_0C[0x10];
    float speed_base;
    float unknown_20;
    float y_velocity;
    float life_range;
    float scale_range;
    char unknown_30[0x14];
    float speed_range;
} ParticleDefinition;

typedef struct {
    Vec3 start;
    Vec3 end;
    float radius;
    float unknown_1C;
    float radius_range;
} Segment;

typedef struct {
    float age;
    Vec3 position;
    ParticleDefinition *definition;
    float inverse_life;
    Vec3 velocity;
    float scale;
} Particle;

/* Local placement of the particle allocator PAR_Emit__FPiii. */
extern void *func_0973B0(char *record, int index, int count);
extern int rand(void);
extern float cosf(float value);
extern float sqrtf(float value);

static __inline__ float next_value(float value)
{
    float quotient = (float)(int)(value * 7.826379260222893e-6f);

    return __builtin_fabsf((value - quotient * 127773.0f) * 16807.0f
                           - quotient * 2836.0f);
}

void func_1FD868(int index, ParticleDefinition *definition,
                 const Segment *segment, const Vec3 *base_velocity,
                 int count, float interpolation, float step)
{
    Vec3 start = segment->start;
    Vec3 delta;
    float radius = segment->radius;
    float radius_range = segment->radius_range;
    float life_base = definition->life_base;
    float life_range = definition->life_range;
    float scale_base = definition->scale_base;
    float scale_range = definition->scale_range;
    float speed_base = definition->speed_base;
    float speed_range = definition->speed_range;
    float value;
    int allocated;

    delta.x = segment->end.x - start.x;
    delta.y = segment->end.y - start.y;
    delta.z = segment->end.z - start.z;
    value = (float)rand();

    while (count > 0) {
        Particle *particle = func_0973B0((char *)&allocated, index, count);
        Particle *end;

        if (allocated == 0) {
            break;
        }
        end = particle + allocated;
        for (; particle != end; particle++) {
            float remainder = 1.0f - interpolation;
            float x = start.x + delta.x * interpolation;
            float y = start.y + delta.y * interpolation;
            float z = start.z;
            float inverse_life;
            float scale;
            float current_radius;
            float polar;
            float azimuth;
            float cosine;
            float sine;
            float horizontal;
            float direction_x;
            float direction_y;
            float speed;
            Vec3 velocity;

            /* The retail loop adds the Z delta to Y. */
            y += delta.z * interpolation;

            value = next_value(value);
            inverse_life = 1.0f / (life_base + life_range * value);
            particle->inverse_life = inverse_life;

            velocity = *base_velocity;
            x += velocity.x * remainder;
            z += velocity.z * remainder;
            y += velocity.y * remainder;
            velocity.y += definition->y_velocity * remainder;

            value = next_value(value);
            scale = scale_base + scale_range * value;
            value = next_value(value);
            current_radius = radius + radius_range * value;
            value = next_value(value);
            polar = value * 9.313225746154785e-10f - 1.0f;
            value = next_value(value);
            azimuth = value * 2.925836239953128e-9f - 3.141592741012573f;

            cosine = cosf(azimuth);
            sine = sqrtf(1.0f - cosine * cosine);
            if (azimuth < 0.0f) {
                sine = -sine;
            }
            horizontal = sqrtf(1.0f - polar * polar);
            direction_x = cosine * horizontal;
            direction_y = sine * horizontal;

            particle->definition = definition;
            particle->scale = scale;
            particle->position.y = y + direction_y * current_radius;
            particle->position.x = x + direction_x * current_radius;
            particle->position.z = z + polar * current_radius;
            particle->age = 1.0f - remainder * inverse_life;
            interpolation += step;

            value = next_value(value);
            speed = speed_base + speed_range * value;
            particle->velocity.z = velocity.z + polar * speed;
            particle->velocity.x = velocity.x + direction_x * speed;
            particle->velocity.y = velocity.y + direction_y * speed;
        }
        count -= allocated;
    }
}
