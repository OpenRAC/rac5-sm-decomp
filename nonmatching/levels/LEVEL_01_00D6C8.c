/* USA LEVEL_01.REL:0x00D6C8, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 356/396 bytes, 95 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/11 placements.
 * Reopen: Recover the two square-root sites and direction storage lifetimes, then verify both named sqrtf fallback locations and local bindings.
 * No matching credit.
 */
typedef struct {
    float basis[3][4];
    float position[4];
} Orientation;

extern void func_001BF0(float *out, float a, float b, float c, float d);
extern void func_127338(float *right, float *up, float *direction, float *reference);
extern float D_00217E88[];

void func_00D6C8(Orientation *out, const float *origin, float a, float b,
                 float c, float d, float lift)
{
    float direction[3];
    float inv;

    out->basis[0][3] = 0.0f;
    out->basis[1][3] = 0.0f;
    out->basis[2][3] = 0.0f;
    out->position[3] = 1.0f;
    func_001BF0(out->position, a, b, c, d);

    direction[0] = -out->position[0];
    direction[1] = -out->position[1] + lift;
    direction[2] = -out->position[2];
    __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1]
                    + direction[2] * direction[2]);

    inv = 1.0f / __builtin_sqrtf(direction[0] * direction[0] +
                                 direction[1] * direction[1] +
                                 direction[2] * direction[2]);
    out->basis[2][0] = inv * direction[0];
    out->basis[2][1] = inv * direction[1];
    out->basis[2][2] = inv * direction[2];
    func_127338(out->basis[0], out->basis[1], out->basis[2], D_00217E88);

    out->position[0] += origin[0];
    out->position[1] += origin[1];
    out->position[2] += origin[2];
}
