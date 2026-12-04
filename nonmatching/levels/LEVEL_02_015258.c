/* USA LEVEL_02.REL 0x015258, 384-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 380 bytes, 77 differing words, first at +0xC.
 * The early frame and FP save schedule diverge. Both named sqrtf
 * fallbacks occur at shifted offsets. The representative local calls use
 * address symbols.
 * Reopening requires a liveness hypothesis explaining the two sqrtf
 * fallback paths and the saved FP registers, plus reviewed per-module
 * address bindings.
 */

typedef struct {
    float x, y, z;
} Vector;

extern char *func_08E7A8(int mask);
extern unsigned int func_08EB08(char *record);
extern float func_03BED0(long value);

float func_015258(Vector *out, unsigned short mask)
{
    char *input = func_08E7A8(mask);
    float horizontal = func_03BED0(func_08EB08(input));
    float vertical = func_03BED0((unsigned char)input[9]);
    float zero = 0.0f;
    float vertical_sq;
    float strength;
    float length_sq;
    float scale;

    if (horizontal == zero && vertical == zero) {
        out->z = zero;
        out->x = zero;
        out->y = zero;
        return zero;
    }

    vertical_sq = vertical * vertical;
    strength = __builtin_sqrtf(horizontal * horizontal + vertical_sq);
    if (strength > 1.0f)
        strength = 1.0f;
    out->z = vertical;
    out->y = zero;
    out->x = -horizontal;
    length_sq = out->x * out->x + zero + vertical_sq;
    if (!(length_sq < 2.384185791015625e-7f)) {
        scale = 1.0f / __builtin_sqrtf(length_sq);
        out->x *= scale;
        out->z *= scale;
        out->y *= scale;
    }
    return strength;
}
