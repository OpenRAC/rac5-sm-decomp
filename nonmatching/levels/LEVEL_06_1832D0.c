/* USA LEVEL_06.REL 0x1832D0.
 * Profile pinned linked 1064/1152 bytes.
 * 286 differing words, starting at +0x0.
 * Next trial. Determine the original local vector declaration and lifetime across
 * the two emitters before retesting the frame and import offsets.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern Vec3 D_00206D08;
extern int D_00211C08[];

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_183258(void *, int, int, float);
extern void func_0DF548(int, const Vec3 *, const Vec3 *, unsigned int,
                        float, float, float, float, float, float, float,
                        int, int, float, int, int, int, void *);

void func_1832D0(void *source, const Vec3 *center, const Vec3 *offset)
{
    Vec3 point, acceleration;
    float time = 0.0f;
    unsigned int i;

    (void)source;
    for (i = 0; i < 12; i++) {
        float angle, horizontal, radius, scale;
        int effect;

        if ((i & 3) == 0) {
            time += 1.0000001192092896f;
        }
        point.z = (float)rand() * 9.313225746154785e-10f - 1.0f;
        angle = (float)rand() * 2.925836239953128e-9f - 3.1415927410125732f;
        point.x = cosf(angle);
        point.y = sqrtf(1.0f - point.x * point.x);
        if (angle < 0.0f) {
            point.y = -point.y;
        }
        horizontal = sqrtf(1.0f - point.z * point.z);
        point.x *= horizontal;
        point.y *= horizontal;
        radius = (float)rand() * 4.656612873077393e-10f * 0.7f + 0.0f;
        point.x = point.x * radius + center->x + offset->x * 0.1f;
        point.y = point.y * radius + center->y + offset->y * 0.1f;
        point.z = point.z * radius + center->z + offset->z * 0.1f;

        if (i < 4) {
            effect = i == 0 ? 14 : D_00211C08[rand() % 6];
            scale = (float)rand() * 4.656612873077393e-10f * 0.3f + 0.3f;
            func_183258(&point, (int)offset, effect, scale);
        }

        acceleration.x = D_00206D08.x * -0.0010000001639127731f;
        acceleration.y = D_00206D08.y * -0.0010000001639127731f;
        acceleration.z = D_00206D08.z * -0.0010000001639127731f;
        effect = (i & 1) == 0 ? D_00211C08[rand() % 6] : 39;

        point.x += offset->x;
        point.y += offset->y;
        point.z += offset->z;
        func_0DF548(2, &point, &acceleration, 0xFFFFFFCCu,
                    0.001f, 0.001f, 60.0f, 45.0f, 0.10000000894069672f,
                    0.01f, 0.0f, 1, effect, (float)(int)(time * 30.0f),
                    1, 1, 0, (void *)-1);
    }
}
