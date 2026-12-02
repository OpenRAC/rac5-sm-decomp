/* USA LEVEL_10.REL at 0x1673D0. gnu-ee-trial-divpad linked 364/364 bytes.
 * 22 differing words. First difference +0x24.
 * Compare inline normalization controls to recover the floating-point live ranges before sqrtf.
 */

typedef struct { float x, y, z, w; } Vec4;
typedef struct {
    char pad00[0x30];
    Vec4 position;
} Obj;

extern void func_019938(Vec4 *out);
extern int func_167540(Obj *self, Vec4 *dir, float len);
extern void func_165CA0(Obj *self, int id);
extern float sqrtf(float x);

int func_1673D0(Obj *self)
{
    Vec4 dir;
    const Vec4 *position = &self->position;
    float len2;
    float len;

    func_019938(&dir);
    dir.x -= position->x;
    dir.y -= position->y;
    dir.z -= position->z;
    len2 = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (len2 < 2.384185791015625e-7f) {
        len = 0.0f;
    } else {
        float root = sqrtf(len2);
        float inv = 1.0f / root;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        len = root;
    }

    if (func_167540(self, &dir, len))
        return 1;
    if (len > 5.0f) {
        func_165CA0(self, 7);
        return 1;
    }
    if (len < 2.0f) {
        func_165CA0(self, 6);
        return 1;
    }
    return 0;
}
