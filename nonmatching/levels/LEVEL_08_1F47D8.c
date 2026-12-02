/* USA LEVEL_08.REL 0x1F47D8. 344-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 340 linked bytes, 82 differing words, first differing word +0xC.
 * The midpoint and half-span feed the local intersection helper before the
 * spawn call. Recover the temporary vector lifetimes and resolve the accepted
 * caller's opaque pointer declarations.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float value[16];
} Mat4;

typedef struct {
    char pad_00[0x30];
    Vec3 offset;
} Params;

extern Params D_002843D0;
extern Vec4 D_00263A80[];
extern int D_00264470;

extern void func_137BB8(Mat4 *dst, Mat4 *src, int mode);
extern void func_137108(Vec3 *dst, Mat4 *mat, Vec3 *src);
extern int func_12B7C0(Vec3 *a, Vec3 *b, Vec3 *c);
extern int func_0288B8(void);
extern void func_040D98(int first, int second, void *third, int fourth, void *fifth, float amount);

void func_1F47D8(Mat4 *matrix, Vec3 *a, Vec3 *b)
{
    Mat4 inverse;
    Vec3 origin;
    union { Vec3 xyz; Vec4 xyzw; } midpoint;
    Vec3 half_span;
    Vec3 *center = &midpoint.xyz;
    int index;

    func_137BB8(&inverse, matrix, 0);
    func_137108(&origin, &inverse, &D_002843D0.offset);
    midpoint.xyzw.x = (a->x + b->x) * 0.5f;
    midpoint.xyzw.y = (a->y + b->y) * 0.5f;
    midpoint.xyzw.z = (a->z + b->z) * 0.5f;
    half_span.x = b->x - midpoint.xyzw.x;
    half_span.y = b->y - midpoint.xyzw.y;
    half_span.z = b->z - midpoint.xyzw.z;
    if ((unsigned char)func_12B7C0(&origin, center, &half_span) != 0) {
        midpoint.xyzw.w = 1.0f;
        origin.x = 0.0f;
        func_137108(center, matrix, &origin);
        index = func_0288B8();
        func_040D98(2, 1, &midpoint, 0, matrix, D_00263A80[4 * (D_00264470 - 1) + index + 2].z);
    }
}
