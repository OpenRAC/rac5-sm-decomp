/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x1932A8. 984 of 996 bytes, first differing word at +0xC. Reopen with a measured 64-byte copy and the scalar particle sampling schedule. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 pos; float w; } Vec4;
typedef struct { Vec4 rows[4]; } Matrix;

typedef struct {
    Matrix matrix;
    char pad40[0x30];
    float timer;
} Obj;

typedef struct {
    Matrix *matrix;
    float angle;
    float radius;
    void *data;
} Draw;

extern char D_00396D98[];
extern Vec3 D_00217E68;
extern float D_0020877C;
extern unsigned int func_1EB278(float input);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_0E4C48(int mode, Vec3 *pos, Vec3 *direction, unsigned int color,
                        int a4, int kind, int a6, int a7, int a8, int context,
                        float f0, float f1, float f2, float f3,
                        float f4, float f5, float f6, float f7);
extern void func_0E2318(int *tail, Draw *packet, int count, float a, float b);

void func_1932A8(Obj *object)
{
    Matrix matrix;
    Draw packet;
    int tail[2];
    Vec3 direction;

    if ((func_1EB278(object->timer * 100.0f) & 15u) == 0) {
        Vec3 pos;
        float angle, sine, cosine, radius, fade, spread;

        pos.z = (float)rand() * 9.313226e-10f - 1.0f;
        angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        radius = sqrtf(1.0f - pos.z * pos.z);
        pos.x = cosine * radius + object->matrix.rows[3].pos.x;
        pos.y = sine * radius + object->matrix.rows[3].pos.y + 0.75f;
        pos.z += object->matrix.rows[3].pos.z;
        fade = (float)rand() * 4.656613e-10f * 0.08f + 0.02f;
        spread = ((float)rand() * 4.656613e-10f * 0.02f - 0.01f) * 0.033333335f * 60.0f;
        func_0E4C48(0, &pos, &D_00217E68, 0xFFF8EEC7u, 1, 0x27, 0, 1, 0, -1,
                    fade, 0.00030000001f, 30.0f, 30.0f, spread, 0.0f, 1.0f, 0.0f);
    }

    matrix = object->matrix;
    matrix.rows[3].pos.x += matrix.rows[1].pos.x * 0.25f;
    matrix.rows[3].pos.y += matrix.rows[1].pos.y * 0.25f;
    matrix.rows[3].pos.z += matrix.rows[1].pos.z * 0.25f;
    direction = matrix.rows[2].pos;
    packet.matrix = &matrix;
    packet.angle = 0.0872664675116539f;
    packet.radius = sqrtf(direction.x * direction.x + direction.y * direction.y
                          + direction.z * direction.z) * 1.5f;
    packet.data = D_00396D98;
    tail[0] = (int)D_0020877C;
    tail[1] = 0;
    func_0E2318(tail, &packet, 1, 0.0f, 0.0f);
}
