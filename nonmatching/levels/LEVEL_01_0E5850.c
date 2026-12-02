/* USA LEVEL_01.REL:0x0E5850. Measured with pinned.
 * Linked 444 of 448 bytes with 104 differing words.
 * First difference at +0x0.
 * Reopen after recovering the stack lifetimes around the dimension and particle emission calls.
 */
struct QuadVector {
    float x, y, z;
};

struct TexturedParticle {
    float age;
    float inverse_duration;
    struct QuadVector start, end;
    unsigned int rgb;
    float initial_value;
    float value_delta;
    float field_2c;
    float field_30;
    float intensity;
    unsigned int uv_start, uv_end;
};

extern void *func_097658(char *result, int profile, int enable);
extern int func_0978A8(int profile);
extern void func_099350(unsigned int *width, unsigned int *height, int texture);

void func_0E5850(int profile, const struct QuadVector *start,
                const struct QuadVector *end, unsigned int color, int flip_x,
                int flip_y, float final_value, float initial_value, float field_2c,
                float duration, float fade_time, float field_30)
{
    int ok;
    struct TexturedParticle *p = func_097658((char *)&ok, profile, 1);
    unsigned int width, height, u0, u1, v0, v1;
    float intensity;

    if (ok == 0)
        return;

    func_099350(&width, &height, ((unsigned int)func_0978A8(profile) >> 16) & 0x7ff);
    if (flip_x) {
        u0 = width;
        u1 = 0;
    } else {
        u0 = 0;
        u1 = width;
    }
    if (flip_y) {
        v0 = height;
        v1 = 0;
    } else {
        v0 = 0;
        v1 = height;
    }
    intensity = (duration / fade_time) * 255.9f;
    p->age = 1.0f;
    p->inverse_duration = 1.0f / duration;
    p->start = *start;
    p->end = *end;
    p->uv_end = u1 | (v1 << 16);
    p->rgb = color & 0x00ffffff;
    p->value_delta = final_value - initial_value;
    p->field_2c = field_2c;
    p->field_30 = field_30;
    p->intensity = intensity;
    p->uv_start = u0 | (v0 << 16);
    p->initial_value = initial_value;
}
