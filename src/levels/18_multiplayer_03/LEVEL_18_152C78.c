/* RAC5 role
 * Symbol: func_152C78
 * Name: UpdateFogMoby
 * Kind: descriptive
 * Subsystem: Rendering / Fog
 * Confidence: high
 * Behavior: Update function of the fog object for both cameras. For each
 *   camera it changes the position into the space of the fog volume and tests
 *   it against a box, a sphere or a cylinder of unit size. Inside a box it
 *   blends the distances and the color of two fog settings by the position
 *   along the x axis and also passes the volume of the box. Inside a sphere or
 *   cylinder it uses the first setting. The result is set as the fog of that
 *   camera; outside the volume nothing changes.
 * Evidence: The class table names the callback FogMoby::update and the call
 *   FOG_SetProperties__FUiffUif is an imported symbol. func_000BF0 is the
 *   accepted camera selection, func_000E40 returns the current camera record
 *   and func_102DB8 is the accepted matrix by vector product.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x152C78; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x152C78 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row;

typedef struct {
    float near_00;
    float far_04;
    unsigned char r_08;
    unsigned char g_09;
    unsigned char b_0A;
    unsigned char a_0B;
} Fog;

typedef struct {
    int unk_00;
    Row axes_04[4];
    Row inverse_44[4];
    int unk_84;
    unsigned char shape_88;
} Volume;

typedef struct {
    Volume *volume_00;
    Fog start_04;
    Fog end_10;
} Data;

typedef struct {
    char pad_00[0x54];
    Data *data_54;
} FogMoby;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Camera;

extern Vec3 D_001CE2B8;

extern float sqrtf(float x);
extern void func_000BF0(int i);
extern Camera *func_000E40(void);
extern void func_102DB8(Vec3 *d, const Row *m, const Vec3 *v);
extern void FOG_SetProperties__FUiffUif(unsigned int camera, float near, float far, unsigned int color, float density);

static __inline__ const Vec3 *CameraPosition(void)
{
    Camera *camera = func_000E40();

    return camera ? &camera->pos_30 : &D_001CE2B8;
}

static __inline__ int InBox(const Vec3 *p)
{
    int inside = 0;

    if (p->x >= -1.0f && p->x <= 1.0f && p->y >= -1.0f && p->y <= 1.0f && p->z >= -1.0f && p->z <= 1.0f)
        inside = 1;
    return inside;
}

static __inline__ int InSphere(const Vec3 *p)
{
    return p->x * p->x + p->y * p->y + p->z * p->z <= 1.0f;
}

static __inline__ int InCylinder(const Vec3 *p)
{
    int inside = 0;

    if (p->y >= -1.0f && p->y <= 1.0f && p->x * p->x + p->z * p->z <= 1.0f)
        inside = 1;
    return inside;
}

static __inline__ float Length(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

static __inline__ unsigned int MakeColor(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

void func_152C78(FogMoby *self)
{
    Data *data = self->data_54;
    Volume *volume = data->volume_00;
    float near = 0.0f;
    float far = 10.0f;
    float density = 0.0f;
    unsigned char r = 0;
    unsigned char g = 0;
    unsigned char b = 0;
    unsigned char a = 0;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        Vec3 p;
        const Vec3 *eye;
        int inside;
        float t;
        float u;

        func_000BF0(i);
        eye = CameraPosition();
        func_102DB8(&p, volume->inverse_44, eye);
        switch (volume->shape_88) {
        case 0:
            inside = InBox(&p);
            if (inside) {
                t = (p.x + 1.0f) * 0.5f;
                u = 1.0f - t;
                density = Length(volume->axes_04[0].v.x, volume->axes_04[0].v.y, volume->axes_04[0].v.z)
                    * Length(volume->axes_04[1].v.x, volume->axes_04[1].v.y, volume->axes_04[1].v.z)
                    * Length(volume->axes_04[2].v.x, volume->axes_04[2].v.y, volume->axes_04[2].v.z);
                near = data->start_04.near_00 * t + data->end_10.near_00 * u;
                far = data->start_04.far_04 * t + data->end_10.far_04 * u;
                r = data->start_04.r_08 * t + data->end_10.r_08 * u;
                g = data->start_04.g_09 * t + data->end_10.g_09 * u;
                b = data->start_04.b_0A * t + data->end_10.b_0A * u;
            }
            break;
        case 1:
            inside = InSphere(&p);
            if (inside) {
                near = data->start_04.near_00 + data->end_10.near_00 * 0.0f;
                far = data->start_04.far_04 + data->end_10.far_04 * 0.0f;
                r = data->start_04.r_08 + data->end_10.r_08 * 0.0f;
                g = data->start_04.g_09 + data->end_10.g_09 * 0.0f;
                b = data->start_04.b_0A + data->end_10.b_0A * 0.0f;
            }
            break;
        case 2:
            inside = InCylinder(&p);
            if (inside) {
                near = data->start_04.near_00 + data->end_10.near_00 * 0.0f;
                far = data->start_04.far_04 + data->end_10.far_04 * 0.0f;
                r = data->start_04.r_08 + data->end_10.r_08 * 0.0f;
                g = data->start_04.g_09 + data->end_10.g_09 * 0.0f;
                b = data->start_04.b_0A + data->end_10.b_0A * 0.0f;
            }
            break;
        default:
            inside = 0;
            break;
        }
        if (inside)
            FOG_SetProperties__FUiffUif(i, near, far, MakeColor(r, g, b, a), density);
    }
}
