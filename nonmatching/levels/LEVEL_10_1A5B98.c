/* USA LEVEL_10.REL 0x1A5B98. 348-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 328 linked bytes, 84 differing words, first differing word +0x0.
 * Preserves the position around a matrix product and updates ten records with
 * stride 0x84. Recover the separate position-copy and segment cursor
 * lifetimes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Vec3 origin;
    Vec3 output;
    Vec3 speed;
    float phase;
    char pad_28[0x5C];
} Segment;

typedef struct {
    char pad_00[0x60];
    Segment segment[10];
} State;

typedef struct {
    Matrix matrix;
    char pad_40[0x18];
    State *state;
} Obj;

extern void func_123238(Matrix *dst, Matrix *lhs, Matrix *rhs);
extern void func_123D68(Vec3 *dst, Matrix *m, Vec3 *src);

void func_1A5B98(Obj *o)
{
    float *position = o->matrix.m + 12;
    float saved[4];
    Segment *segment = o->state->segment;
    Vec3 scaled;
    int i;

    saved[0] = position[0];
    saved[1] = position[1];
    saved[2] = position[2];
    saved[3] = position[3];
    func_123238(&o->matrix, &o->matrix, (Matrix *)((char *)o->state + 0x52C));
    position[0] = saved[0];
    position[1] = saved[1];
    position[2] = saved[2];
    position[3] = saved[3];

    for (i = 0; i < 10; ++i, ++segment) {
        float phase = segment->phase + 0.23333334922790527f;
        segment->phase = phase;
        if (1.0f < phase) {
            segment->phase = 1.0f;
        }
        segment->origin.x = position[0];
        scaled.x = segment->speed.x * segment->phase;
        segment->origin.y = position[1];
        segment->origin.z = position[2];
        scaled.y = segment->speed.y * segment->phase;
        scaled.z = segment->speed.z * segment->phase;
        func_123D68(&segment->output, &o->matrix, &scaled);
    }
}
