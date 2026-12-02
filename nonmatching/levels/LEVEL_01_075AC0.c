/* Divpad/block-move GCC and SN link: 708 of 744 bytes, first differing
 * word at +0x00. Retry with a measured 28-byte copy and matching loop
 * liveness around the square-root call.
 */

/* USA Pokitaru particle update and removal from a 28-byte record buffer. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float fade;
    float fade_step;
    float value;
    unsigned char fading;
    unsigned char pad19[3];
} Particle;

typedef struct ParticleNode {
    char pad00[8];
    Particle *particles;
    unsigned short start;
    unsigned short count;
} ParticleNode;

typedef struct {
    char pad00[8];
    float minimum;
    float rate;
    float radius;
} ParticleParams;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x64 - 0x3C];
    unsigned int flags;
} ParticleAnchor;

typedef struct {
    char pad00[0x14];
    ParticleParams *params;
    Vec3 velocity;
    char pad24[0x3C - 0x24];
    ParticleAnchor *anchor;
} ParticleContext;

extern float fabsf(float);
extern float sqrtf(float);

void func_075AC0(ParticleNode *node, ParticleContext *context)
{
    Particle *begin = node->particles + node->start;
    Particle *end = begin + node->count;
    Particle *current = begin;
    ParticleParams *params = context->params;

    do {
        ParticleAnchor *anchor = context->anchor;
        if ((anchor->flags & 6) == 0) {
            float step = params->rate * 0.033333335f;
            Vec3 offset, delta;
            float radius;
            float value;
            int in_range;

            offset.x = step * context->velocity.x;
            offset.y = step * context->velocity.y;
            offset.z = step * context->velocity.z;
            current->position.x += offset.x;
            current->position.y += offset.y;
            current->position.z += offset.z;

            anchor = context->anchor;
            delta.x = current->position.x - anchor->position.x;
            delta.y = current->position.y - anchor->position.y;
            delta.z = current->position.z - anchor->position.z;
            radius = params->radius;
            in_range = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z <= radius * radius;
            value = current->value;
            if (in_range) {
                if (current->fading) {
                    current->fade -= current->fade_step;
                    if (current->fade < 0.0f) {
                        current->fade = 0.0f;
                        current->fading = 0;
                        current++;
                        continue;
                    }
                } else {
                    current->fade += current->fade_step;
                    if (current->fade > 1.0f)
                        goto remove;
                }

                radius = params->radius;
                if (!(fabsf(radius) <= 0.00001f)) {
                    float scaled = current->fade * radius;
                    value = sqrtf(radius * radius - scaled * scaled);
                    if (value < params->minimum)
                        value = params->minimum;
                }
            } else if (!current->fading) {
                goto remove;
            }
            current->value = value;
            current++;
            continue;
        }

remove:
        if (current == begin)
            current = ++begin;
        else
            *current = *--end;
    } while (current != end);

    node->count = end - begin;
    node->start = begin - node->particles;
}
