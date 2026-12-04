/* Derives the AirRaceSpeedSurface scale and ratio from two vector lengths.
 * USA LEVEL_22.REL at 0x117E28. gnu-ee-trial/gnu-ee-trial with -O2 -G0.
 * LEVEL_22.REL at 0x117E28, 320/356 bytes, 44 differing words, first at
 * +0xB0.
 * The two sqrtf fallback sites agree under the GNU EE route. The first
 * difference is at the first division padding. Reopen on a qualified route
 * with the measured mix of square-root and division spacing.
 * The same linked comparison applies at LEVEL_23 at 0x141180.
 */
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    char pad0[0x30];
    Vector first;
    char pad3C[0xC];
    Vector second;
    char pad54[0x50];
    float scale;
    float ratio;
    float firstRate;
    float secondRate;
} State;

typedef struct {
    char pad0[0x58];
    State *state;
} Object;

extern float sqrtf(float);
extern float floorf(float);

static __inline__ float Length(const Vector *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_117E28(Object *object)
{
    State *state = object->state;
    float first = 2.0f * Length(&state->first);
    float second = 2.0f * Length(&state->second);
    float steps = floorf(first / 3.0f + 0.5f);
    float bounded = steps + 1.0f + __builtin_fabsf(1.0f - steps);
    float scale = (bounded + 40.0f - __builtin_fabsf(40.0f - bounded)) * 0.25f;

    state->secondRate = second / 15.5f;
    state->firstRate = first / 0.75f;
    state->scale = scale;
    state->ratio = second / (first / scale);
}
