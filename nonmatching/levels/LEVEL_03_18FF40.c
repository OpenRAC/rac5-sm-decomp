/*
 * USA LEVEL_03.REL 18FF40 with GCC -O2 -G0. The isolated representative link
 * is 1132/1176 bytes with 251 word differences, first at +0x0. Review the
 * rotation aggregate and float temporary lifetimes. Both affect the frame and
 * the first sinf relocation, which currently misses +0x74.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float elements[12];
} Basis;

typedef struct {
    Basis basis;
    float translation[4];
} Matrix;

typedef struct {
    Matrix *orientation;
    unsigned char pad04[4];
    float rate;
} Parameters;

typedef struct {
    Matrix orientation;
    unsigned char pad40[0x14];
    Parameters *parameters;
    unsigned char pad58[0x18];
    float phase;
} Object;

extern unsigned int D_0020C638;
extern float D_00230DA8[3];
extern const Vec3 D_00230D88;
extern const Vec3 D_00230D98;
extern const Vec3 D_0023D820[2];

extern int rand(void);
extern float sinf(float angle);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_1223D0(void *out, float *axis, float angle);
extern void func_123BD8(Matrix *out, Matrix *left, Basis *right);
extern void func_124060(Vec3 *out, Matrix *transform, Vec3 *in);
extern void func_0E8F98(void *owner, Vec3 *point, const Vec3 *axis1, const Vec3 *axis2,
                       unsigned int color1, unsigned int color2, int kind, int count,
                       float p0, float p1, float p2, float p3,
                       float p4, float p5, float p6, float p7);

static __inline__ float unit_random(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

void func_18FF40(Object *object)
{
    Parameters *parameters = object->parameters;
    Basis rotation;
    Vec3 point;
    int index;
    float azimuth, cosine, sine, radius, scale;
    float p0, p2, p3, p4, p6, p7;
    float u;

    object->phase += parameters->rate;
    if (object->phase <= 1.0f) {
        func_1223D0(&rotation, D_00230DA8, sinf(object->phase * 6.2831855f) * 0.1f);
        func_123BD8(parameters->orientation, &object->orientation, &rotation);
        if ((D_0020C638 & 0x3F) == 0) {
            point.z = (float)rand() * (1.0f / 1073741824.0f) - 1.0f;
            azimuth = (float)rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
            cosine = cosf(azimuth);
            sine = sqrtf(1.0f - cosine * cosine);
            if (azimuth < 0.0f)
                sine = -sine;
            radius = sqrtf(1.0f - point.z * point.z);
            point.y = sine * radius;
            point.x = cosine * radius;
            scale = unit_random() - 0.5f;
            point.z *= scale;
            point.x *= scale;
            point.y *= scale;
            index = rand() % 2;
            point.x += D_0023D820[index].x;
            point.y += D_0023D820[index].y;
            point.z += D_0023D820[index].z;
            func_124060(&point, &object->orientation, &point);

            p0 = unit_random() * 0.02f - 0.01f + 0.030000001f;
            p2 = unit_random() * 0.2f - 0.1f + 0.2f;
            p3 = unit_random() * 0.2f - 0.1f + 0.4f;
            u = unit_random();
            p4 = u + u - 1.0f + 10.0f;
            p6 = unit_random() * 0.01f - 0.005f + 0.015f;
            u = unit_random();
            p7 = u + u - 1.0f + 12.566371f;
            func_0E8F98(0, &point, &D_00230D88, &D_00230D98,
                        0xFF00BEB0, 0xBEB0, 7, 1,
                        p0, 0.04f, p2, p3, p4, 1.0f, p6, p7);
        }
    } else {
        object->phase = 0.0f;
        parameters->rate = 0.033333335f / (unit_random() + 5.0f);
    }
}
