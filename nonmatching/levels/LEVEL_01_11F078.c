/* USA LEVEL_01:11F078, 548-byte candidate; measured 11 December 2026.
 * Profile gnu-ee-trial-divpad, assembler gnu-ee-trial; options: default.
 * Compiled 552 bytes, 52 of 137 words. No matching credit.
 * Remaining issue: blocker 09 mixed padding. Retail places one nop before
 * the first division, two before the second and none before the square
 * root; this route places two before the first and shifts every later word.
 * Prologue and register allocation match.
 * Reopen when a padding rule for blocker 09 is qualified.
 */
typedef struct {
    float x, y, z;
} Vec3;

float sqrtf(float x);
float fabsf(float x);

int func_11F078(float *out, Vec3 *p, Vec3 *w, Vec3 *a, Vec3 *v, float max_t, float c)
{
    float pv = p->x * v->x + p->y * v->y + p->z * v->z;
    float wv = w->x * v->x + w->y * v->y + w->z * v->z;
    float av = a->x * v->x + a->y * v->y + a->z * v->z;
    float t;

    if (fabsf(av) < 0.00048828125f) {
        if (wv > -0.00048828125f) {
            return 0;
        }
        t = -(pv + c) / wv;
        if (t >= 0.0f) {
            if (t <= max_t) {
                *out = t;
                return 1;
            }
        }
        return 0;
    } else {
        float k = pv + c;
        float disc = wv * wv - (av + av) * k;
        float root;
        float inv;
        float mid;
        float half;
        float t1;
        float t2;

        if (disc < 0.0f) {
            return 0;
        }
        root = sqrtf(disc);
        inv = 1.0f / av;
        mid = -wv * inv;
        half = root * fabsf(inv);
        t1 = mid - half;
        if (t1 >= 0.0f && t1 <= max_t && wv + av * t1 < 0.0f) {
            *out = t1;
            return 1;
        }
        t2 = mid + half;
        if (t2 >= 0.0f && t2 <= max_t && wv + av * t2 < 0.0f) {
            *out = t2;
            return 1;
        }
        return 0;
    }
}
