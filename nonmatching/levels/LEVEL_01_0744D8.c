/* Divpad/block-move GCC and SN link: 1372 of 1488 bytes, first differing
 * word at +0x00. Retry when the retained remainder and aggregate-copy
 * sequences can be tested against qualified controls.
 */

/* USA Pokitaru timed emission along two sampled model positions. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 columns[4];
} Matrix4;

typedef struct {
    char pad00[0x10];
    float scale;
} ModelScale;

typedef struct {
    char pad00[0x1C];
    ModelScale *dimensions;
} Model;

typedef struct {
    char pad00[4];
    Model *model;
    char pad08[0x34 - 8];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x24 - 8];
    unsigned int id;
} ModelSet;

typedef struct {
    Matrix4 transform;
    ModelSet *models;
    unsigned char model_index;
} EffectOwner;

extern Vec3 D_00217E88;
extern unsigned int func_08BCB8(void);
extern char *func_08BCC8(unsigned int, int);
extern void *func_08BD00(unsigned int, int);
extern void func_126100(Vec4 *, Matrix4 *, Vec4 *);
extern int rand(void);
extern void *memset(void *, int, unsigned int);
extern void func_0E4C48(int, const Vec3 *, const Vec3 *, unsigned int,
                        float, float, float, float, float, float, float,
                        int, int, float, int, int, int, void *);

void func_0744D8(EffectOwner *owner, float *accumulator)
{
    *accumulator += 4.0f;
    while (1.0f <= *accumulator) {
        int count = func_08BCB8();
        unsigned int index = count ? (unsigned int)(rand() % count) : 0;
        const Matrix4 *start = (const Matrix4 *)func_08BCC8(index, 0);
        const Matrix4 *end = func_08BD00(index, 0);
        Vec4 point;
        Vec3 direction;
        float scale;
        float direction_scale;
        float size;

        point.w = 1.0f;
        point.xyz.x = start->columns[3].xyz.x - end->columns[3].xyz.x;
        point.xyz.y = start->columns[3].xyz.y - end->columns[3].xyz.y;
        point.xyz.z = start->columns[3].xyz.z - end->columns[3].xyz.z;
        scale = (float)rand() * 0.0000000004656612873f;
        point.xyz.x *= scale;
        point.xyz.y *= scale;
        point.xyz.z *= scale;
        point.xyz.x += end->columns[3].xyz.x;
        point.xyz.y += end->columns[3].xyz.y;
        point.xyz.z += end->columns[3].xyz.z;
        scale = owner->models->entries[owner->model_index].model->dimensions->scale;
        point.xyz.x *= scale;
        point.xyz.y *= scale;
        point.xyz.z *= scale;
        func_126100(&point, &owner->transform, &point);

        direction_scale = ((float)rand() * 0.0000000004656612873f) * 0.026666669f
                          + 0.026666669f;
        rand();
        size = ((float)rand() * 0.0000000004656612873f) * 0.100000009f + 0.05f;
        if (owner->models->id == 0xB9CDB17Cu) {
            direction_scale += direction_scale;
            size *= 4.0f;
        }

        direction.x = direction_scale * D_00217E88.x;
        direction.y = direction_scale * D_00217E88.y;
        direction.z = direction_scale * D_00217E88.z;
        func_0E4C48(0, &point.xyz, &direction, 0xFF4080FFu,
                    0.15f, 0.0f, 15.0002985f, 7.50014925f, -0.100000009f, -0.02f, 1.0f,
                    1, 23, 0.0f, 1, 0, 0, (void *)-1);

        if (rand() % 5 == 0) {
            unsigned int time_bonus = (unsigned int)(rand() % 12);
            float time = (float)time_bonus + 15.0002985f;
            Vec4 offset;
            Vec4 jittered;

            func_0E4C48(2, &point.xyz, &direction, 0xFF808080u,
                        size, 0.0f, time, 10.0001993f, -0.100000009f, 0.010000001f, 1.0f,
                        3, 0, 0.0f, 1, 0, 0, (void *)-1);
            memset(&offset, 0, sizeof(offset));
            offset.xyz.x = point.xyz.x + ((float)rand() * 0.0000000004656612873f * 0.1f - 0.05f);
            offset.xyz.y = point.xyz.y + ((float)rand() * 0.0000000004656612873f * 0.1f - 0.05f);
            offset.xyz.z = point.xyz.z + ((float)rand() * 0.0000000004656612873f * 0.1f - 0.05f);
            jittered = offset;
            func_0E4C48(1, &jittered.xyz, &direction, 0x80808080u,
                        size, 0.0f, time, 10.0001993f, 0.050000004f, 0.010000001f, 1.0f,
                        1, 0, 0.0f, 1, 0, 0, (void *)-1);
        }
        *accumulator -= 1.0f;
    }
}
