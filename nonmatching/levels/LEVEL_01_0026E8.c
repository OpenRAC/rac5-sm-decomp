/* USA LEVEL_01.REL:0x0026E8. Reset and derive camera state.
 * Default GNU EE link: 1340/1384 bytes, first difference +0x8.
 * Recover the camera history overlay and coordinate helper contracts.
 */
typedef struct V3 {
    float x, y, z;
} V3;

struct S {
    float f;
    int b;
    float g;
    int c;
    int d;
};

struct CameraHistory;
struct AngleState;

typedef struct Camera {
    float matrix[16];
    union {
        unsigned long long flags;
        struct {
            unsigned int low;
            V3 axis;
        } basis;
    } orientation;
    int field_50;
    V3 basis_54, basis_60, basis_6c;
    struct S span_78, span_8c, span_a0, span_b4;
    char field_c8[4];
    float radius, radius_copy, inv_radius, field_d8, field_dc;
    int field_e0, field_e4;
    char field_e8[0x24];
    V3 position_10c;
    float field_118;
    V3 position_11c;
    V3 angle_128, angle_134, angle_140;
    float field_14c;
    char field_150[8];
    V3 position_158;
    char history_164[0x20];
    V3 position_184;
    char field_190[8];
    V3 position_198, position_1a4;
    char field_1b0[0x34];
    struct S span_1e4;
    V3 position_1f8, position_204, position_210, position_21c, position_228;
    V3 position_234;
    float field_240;
    V3 position_244;
    char field_250[0x14];
    int field_264, field_268, field_26c, field_270;
    char field_274[0x14];
    int field_288, field_28c;
    char field_290[0x1c];
    int field_2ac, field_2b0;
    char field_2b4[0x3c];
    V3 position_2f0;
    float field_2fc;
    V3 position_300, position_30c, position_318, position_324, position_330;
    char field_33c[0x18];
    float field_354, field_358;
    V3 position_35c, position_368;
    char field_374[0x12c];
    V3 position_4a0;
    char field_4ac[0x1804];
    int field_1cb0, field_1cb4;
} Camera;

extern Camera *D_001EF254[1];
extern V3 D_00217E58;
extern V3 D_00217E78;

extern void func_1277C8(V3 *out1, V3 *out2, V3 *dir, V3 *up, V3 *alt);
extern void func_001920(struct S *span);
extern float sqrtf(float value);
extern void func_002318(struct AngleState *state, float *angle, float *length,
                        float a, float b, float c, float d);
extern void func_0018C0(struct CameraHistory *history);
extern void func_0025C8(V3 *point, V3 *out, V3 *base, float x, float y, float distance);

static __inline__ void copy_components(V3 *dst, const V3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void reset_pair(V3 *pair, float value)
{
    pair->z = value;
    pair->x = value;
    pair->y = 0.0f;
}

void func_0026E8(void)
{
    Camera *cam;
    V3 point, base;
    float height, height_squared;

    D_001EF254[0]->orientation.flags &= ~0x10ull;
    D_001EF254[0]->orientation.flags &= ~0x20ull;
    D_001EF254[0]->orientation.flags |= 0x80ull;
    D_001EF254[0]->orientation.flags &= ~0x100ull;
    D_001EF254[0]->orientation.flags |= 0x200ull;
    D_001EF254[0]->orientation.flags &= ~0x20000ull;
    copy_components(&D_001EF254[0]->basis_60, &D_001EF254[0]->orientation.basis.axis);
    cam = D_001EF254[0];
    func_1277C8(&cam->basis_54, &cam->basis_6c, &cam->basis_60, &cam->basis_6c, &cam->basis_54);

    D_001EF254[0]->field_50 = 0;
    func_001920(&D_001EF254[0]->span_a0);
    func_001920(&D_001EF254[0]->span_b4);
    func_001920(&D_001EF254[0]->span_78);
    func_001920(&D_001EF254[0]->span_8c);
    cam = D_001EF254[0];
    height = cam->span_8c.f - 0.3f;
    height_squared = height * height;
    cam->radius = sqrtf(cam->span_78.f * cam->span_78.f + height_squared);
    cam = D_001EF254[0];
    cam->radius_copy = sqrtf(cam->span_78.f * cam->span_78.f + height_squared);
    D_001EF254[0]->inv_radius = 1.0f / D_001EF254[0]->radius_copy;
    D_001EF254[0]->field_e4 = 0;
    D_001EF254[0]->field_14c = D_001EF254[0]->span_a0.f;
    D_001EF254[0]->field_d8 = 0.0f;
    D_001EF254[0]->field_dc = 15.0f;
    copy_components(&D_001EF254[0]->position_11c, &D_001EF254[0]->position_184);
    cam = D_001EF254[0];
    cam->position_10c = cam->position_11c;
    cam->field_118 = 0.0f;
    cam = D_001EF254[0];
    func_002318((struct AngleState *)&cam->angle_128.z, &cam->angle_134.z, &cam->angle_140.z,
                cam->span_a0.g, cam->span_b4.g, cam->span_78.g, cam->span_8c.g);
    cam = D_001EF254[0];
    cam->angle_128.x = cam->angle_128.z;
    cam->angle_128.y = 0.0f;
    cam = D_001EF254[0];
    cam->angle_134.x = cam->angle_134.z;
    cam->angle_134.y = 0.0f;
    cam = D_001EF254[0];
    cam->angle_140.x = cam->angle_140.z;
    cam->angle_140.y = 0.0f;
    reset_pair(&D_001EF254[0]->position_158, 0.0f);

    func_0018C0((struct CameraHistory *)((char *)D_001EF254[0] + 0x16c));
    cam = D_001EF254[0];
    cam->position_198 = *(V3 *)((char *)cam + 0x16c);
    copy_components(&D_001EF254[0]->position_1a4, &D_00217E78);
    func_001920(&D_001EF254[0]->span_1e4);
    reset_pair(&D_001EF254[0]->position_204, 0.0f);
    reset_pair(&D_001EF254[0]->position_1f8, D_001EF254[0]->span_1e4.f);
    reset_pair(&D_001EF254[0]->position_210, 0.0f);
    reset_pair(&D_001EF254[0]->position_21c, D_001EF254[0]->angle_128.z);
    reset_pair(&D_001EF254[0]->position_228, 0.0f);

    cam = D_001EF254[0];
    copy_components(&base, (V3 *)((char *)cam + 0x16c));
    base.x += cam->basis_60.x * 0.3f;
    base.y += cam->basis_60.y * 0.3f;
    base.z += cam->basis_60.z * 0.3f;
    cam->position_244 = base;
    cam->position_234 = cam->position_244;
    cam->field_240 = 0.0f;
    D_001EF254[0]->field_264 = 0;
    D_001EF254[0]->field_268 = 0;
    D_001EF254[0]->field_26c = 0;
    D_001EF254[0]->field_270 = 0;
    D_001EF254[0]->field_288 = 0;
    D_001EF254[0]->field_28c = 0;
    D_001EF254[0]->field_2ac = 0;
    D_001EF254[0]->field_2b0 = 0;
    cam = D_001EF254[0];
    copy_components(&cam->position_300, &cam->position_10c);
    copy_components(&cam->position_2f0, &cam->position_10c);
    cam->field_2fc = 0.0f;
    reset_pair(&D_001EF254[0]->position_30c, D_001EF254[0]->angle_128.x);
    reset_pair(&D_001EF254[0]->position_318, D_001EF254[0]->angle_134.x);
    reset_pair(&D_001EF254[0]->position_324, D_001EF254[0]->angle_140.x);
    reset_pair(&D_001EF254[0]->position_330, 0.0f);
    D_001EF254[0]->field_354 = D_001EF254[0]->span_a0.f;
    D_001EF254[0]->field_358 = D_001EF254[0]->span_b4.f;
    D_001EF254[0]->field_1cb0 = 0;
    D_001EF254[0]->field_1cb4 = 0;
    cam = D_001EF254[0];
    cam->position_4a0.x = cam->position_4a0.z;
    cam->position_4a0.y = 0.0f;
    cam = D_001EF254[0];
    func_0025C8(&point, &cam->position_35c, &base, cam->span_a0.f, cam->span_b4.f, cam->radius);
    D_001EF254[0]->position_368 = D_00217E58;
}
