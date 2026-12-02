/*
 * USA LEVEL_22:0x147198. Emits and initializes batches of trail particles.
 * GNU EE trial divpad -O2 -G0 produces a 1920-byte body against 1996 retail bytes.
 * The stack adjustment differs at +0x00. Reopen with evidence for the batch-loop lifetimes and the
 * four-argument rotation contract across its callers.
 */

typedef struct {
    float x, y, z;
} TrailVec3;

typedef struct {
    unsigned char pad_00[0x30];
    TrailVec3 position;
} TrailAnchor;

typedef struct {
    unsigned char pad_00[0x90];
    float fade, width, lifetime;
} TrailSettings;

typedef struct {
    TrailVec3 *points;
    TrailAnchor **anchors;
    unsigned int point_count;
    float offset_min, offset_max;
    float turn_min, turn_max;
    float speed_min, speed_max;
    float tilt_min, tilt_max;
    unsigned char random_point;
    unsigned char pad_2D[0x0B];
    TrailSettings *settings;
} TrailEmitter;

typedef struct {
    TrailVec3 history[6];
    TrailVec3 next_position;
    TrailVec3 direction;
    unsigned char pad_60[0x48];
    unsigned int history_fade[6];
    float fade;
    int width;
    unsigned int inverse_lifetime;
    unsigned char pad_CC[8];
    unsigned int next_point;
    unsigned char pad_D8[8];
    TrailSettings *settings;
    TrailEmitter *emitter;
    unsigned char pad_E8[8];
} TrailParticle;

extern const TrailVec3 D_00175308;
extern const TrailVec3 D_00175328;

extern int rand(void);
extern float fabsf(float);
extern float sqrtf(float);
extern void func_146010(TrailParticle *particle, TrailSettings *settings);
/* The angle stays live in the first floating-point argument register. */
extern void func_0FD3B8(TrailVec3 *out, const TrailVec3 *in, const TrailVec3 *axis, float angle);
extern unsigned int func_14A630(float value);
extern TrailParticle *func_088318(int *emitted, int index, int requested);

void func_147198(int index, TrailEmitter *emitter, int remaining)
{
    TrailParticle *first, *particle, *end;
    int emitted;

    while (remaining > 0) {
        first = func_088318(&emitted, index, remaining);
        if (emitted == 0)
            return;

        end = first + emitted;
        for (particle = first; particle != end; ++particle) {
            TrailVec3 direction, axis;
            TrailAnchor *anchor;
            float base, range, speed, turn, tilt, offset, length_squared, scale;
            float min_fade = 0.01f, max_fade = 1.0f;
            float min_width = 0.01f, max_width = 1.9f;
            const float *setting;
            unsigned int point;
            unsigned char i;

            func_146010(particle, emitter->settings);
            particle->emitter = emitter;
            particle->settings = emitter->settings;

            base = emitter->speed_min;
            range = emitter->speed_max - base;
            speed = base + range * ((float)rand() * 4.656612873077392578125e-10f);
            base = emitter->turn_min;
            range = emitter->turn_max - base;
            turn = base + range * ((float)rand() * 4.656612873077392578125e-10f);
            turn *= (float)(rand() % 2) * 2.0f - 1.0f;
            base = emitter->tilt_min;
            range = emitter->tilt_max - base;
            tilt = base + range * ((float)rand() * 4.656612873077392578125e-10f);
            base = emitter->offset_min;
            range = emitter->offset_max - base;
            offset = base + range * ((float)rand() * 4.656612873077392578125e-10f);

            point = 0;
            if (emitter->random_point && particle->emitter->point_count != 0)
                point = rand() % (int)particle->emitter->point_count;

            /* Retail wraps by the descriptor's count after choosing the start. */
            particle->next_point = (point + 1) % particle->emitter->point_count;
            particle->history[0] = particle->emitter->points[point];
            anchor = particle->emitter->anchors[point];
            if (anchor != 0) {
                particle->history[0].x += anchor->position.x;
                particle->history[0].y += anchor->position.y;
                particle->history[0].z += anchor->position.z;
            }

            particle->next_position = particle->emitter->points[particle->next_point];
            anchor = particle->emitter->anchors[particle->next_point];
            if (anchor != 0) {
                particle->next_position.x += anchor->position.x;
                particle->next_position.y += anchor->position.y;
                particle->next_position.z += anchor->position.z;
            }

            direction.x = particle->next_position.x - particle->history[0].x;
            direction.y = particle->next_position.y - particle->history[0].y;
            direction.z = particle->next_position.z - particle->history[0].z;
            length_squared = direction.x * direction.x + direction.y * direction.y +
                             direction.z * direction.z;
            if (!(length_squared < 2.384185791015625e-7f)) {
                scale = 1.0f / sqrtf(length_squared);
                direction.x *= scale;
                direction.y *= scale;
                direction.z *= scale;
            }

            if (fabsf(direction.x - D_00175328.x) <= 0.00001f &&
                fabsf(direction.y - D_00175328.y) <= 0.00001f &&
                fabsf(direction.z - D_00175328.z) <= 0.00001f) {
                axis = D_00175308;
            } else {
                axis.x = direction.y * D_00175328.z - direction.z * D_00175328.y;
                axis.y = direction.z * D_00175328.x - direction.x * D_00175328.z;
                axis.z = direction.x * D_00175328.y - direction.y * D_00175328.x;
            }

            particle->direction = direction;
            func_0FD3B8(&particle->direction, &particle->direction, &axis, turn);
            func_0FD3B8(&particle->direction, &particle->direction, &direction, tilt);
            particle->history[0].x += particle->direction.x * offset;
            particle->history[0].y += particle->direction.y * offset;
            particle->history[0].z += particle->direction.z * offset;
            for (i = 1; i < 6; ++i)
                particle->history[i] = particle->history[i - 1];

            length_squared = particle->direction.x * particle->direction.x +
                             particle->direction.y * particle->direction.y +
                             particle->direction.z * particle->direction.z;
            if (!(length_squared < 2.384185791015625e-7f)) {
                scale = 1.0f / sqrtf(length_squared);
                particle->direction.x *= scale;
                particle->direction.y *= scale;
                particle->direction.z *= scale;
            }
            particle->direction.x *= speed;
            particle->direction.y *= speed;
            particle->direction.z *= speed;

            setting = &particle->settings->fade;
            if (*setting < min_fade)
                setting = &min_fade;
            else if (max_fade < *setting)
                setting = &max_fade;
            particle->fade = *setting;
            particle->inverse_lifetime = func_14A630(1.0f / particle->settings->lifetime);

            setting = &particle->settings->width;
            if (*setting < min_width)
                setting = &min_width;
            else if (max_width < *setting)
                setting = &max_width;
            particle->width = (int)(*setting * 32768.0f);
            for (i = 0; i < 6; ++i)
                particle->history_fade[i] = func_14A630(particle->fade * 32768.0f * (float)i / 5.0f);
        }
        remaining -= emitted;
    }
}
