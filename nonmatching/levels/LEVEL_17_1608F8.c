/* USA LEVEL_17.REL 0x1608F8, 832-byte body.
 * Measured pinned links 584 bytes with 207 differing words.
 * The first differing byte is at +0x0.
 * Identify the original inline vector helper or an alias consuming the earlier stack vectors before pursuing the frame difference.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char prefix[0x10];
    float magnitude;
    char padding14[0xc];
    float fade;
} EffectTuning;

typedef struct {
    Vec3 start, end;
    Vec3 directionStart, directionEnd;
    EffectTuning *tuning;
} Segment;

typedef struct {
    float alpha;
    Vec3 direction;
    void *owner;
    EffectTuning *tuning;
} Particle;

typedef struct {
    int count;
    char padding04[0xc];
} EmitResult;

extern void *func_088C08(char *record, int effect, int count);
extern float sqrtf(float x);

void func_1608F8(float fraction, float step, int effect, Segment *segment,
                 void *owner, int remaining)
{
    EffectTuning *tuning = segment->tuning;
    Vec3 delta, direction, increment;
    float magnitude = tuning->magnitude;
    float fade = tuning->fade;
    float fadeStep = step * fade;
    float alpha = 1.0f - fraction * fade;

    delta.x = segment->directionEnd.x - segment->directionStart.x;
    delta.y = segment->directionEnd.y - segment->directionStart.y;
    delta.z = segment->directionEnd.z - segment->directionStart.z;
    direction.x = segment->directionStart.x + delta.x * fraction;
    direction.y = segment->directionStart.y + delta.y * fraction;
    direction.z = segment->directionStart.z + delta.z * fraction;
    increment.x = delta.x * step;
    increment.y = delta.y * step;
    increment.z = delta.z * step;

    while (remaining > 0) {
        EmitResult result;
        Particle *particle = func_088C08((char *)&result, effect, remaining);
        Particle *end;

        if (!result.count)
            break;
        end = particle + result.count;
        do {
            float lengthSquared = direction.x * direction.x +
                                  direction.y * direction.y +
                                  direction.z * direction.z;
            if (lengthSquared < 2.384185791015625e-7f) {
                particle->direction.x = -magnitude * segment->directionEnd.x;
                particle->direction.y = -magnitude * segment->directionEnd.y;
                particle->direction.z = -magnitude * segment->directionEnd.z;
            } else {
                float scale = -magnitude / sqrtf(lengthSquared);
                particle->direction.x = scale * direction.x;
                particle->direction.y = scale * direction.y;
                particle->direction.z = scale * direction.z;
            }
            particle->alpha = alpha;
            particle->tuning = tuning;
            alpha -= fadeStep;
            particle->owner = owner;
            ++particle;
            direction.x += increment.x;
            direction.y += increment.y;
            direction.z += increment.z;
        } while (particle != end);
        remaining -= result.count;
    }
}
