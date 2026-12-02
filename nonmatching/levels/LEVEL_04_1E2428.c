/* USA LEVEL_04.REL 0x1E2428, 248 bytes.
 * Measured with gnu-ee-trial-divpad/gnu-ee-trial (-O2 -G0).
 * 248/248 bytes, 19 differing words, first word +0x0.
 * Recover the unsigned conversion scheduling and the two address-selected float bounds.
 */
typedef struct Obj Obj;

typedef struct {
    char pad00[0xCC];
    unsigned int score;
} Score;

typedef struct {
    char pad00[0x30];
    float position[3];
} Origin;

typedef struct {
    char pad00[0xC];
    float low;
    float high;
    float radius;
    unsigned int maximum;
} Settings;

extern Obj *func_1D5470(Obj *, Origin *, float *, int, Obj *,
                        float, float, float, float);

Obj *func_1E2428(const Score *score, Origin *origin, Obj *obj,
                const Settings *settings, Obj *other)
{
    float bounds[2];
    unsigned int amount = score->score;
    float numerator;
    float height;
    const float *bounded;

    bounds[0] = 1.0f;
    if ((int)amount >= 0) {
        numerator = (float)(int)amount;
    } else {
        numerator = (float)(int)((amount >> 1) | (settings->maximum & 1));
        numerator += numerator;
    }
    bounds[1] = numerator / (float)settings->maximum;
    bounded = bounds[0] < bounds[1] ? &bounds[0] : &bounds[1];
    height = (settings->high - settings->low) * *bounded + settings->low;
    return func_1D5470(obj, origin, origin->position, 0, other,
                       0.0f, height * height, settings->radius, 1.0001000165939331f);
}
