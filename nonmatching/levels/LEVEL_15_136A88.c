/* USA LEVEL_15.REL and LEVEL_21.REL at 0x136A88.
 * Linked with pinned, 576 of 596 bytes.
 * 139 differing words by offset, first difference at +0x4.
 * Recover the camera filter state layout and compare the sqrtf fallback under
 * the qualified floating-point routes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float value;
    float rate;
    float target;
} AxisFilter;

typedef struct {
    char pad00[0xC];
    AxisFilter x;
    AxisFilter y;
    char pad24[8];
    float input_x;
    float input_y;
    float gain;
    float input_decay;
} CameraFilter;

typedef struct {
    char pad00[0x14];
    float zoom;
    float elevation;
} CameraParameters;

typedef struct {
    char pad00[0x4405C];
    float zoom_base;
} GameState;

extern CameraFilter D_002F5084;
extern float D_002F4F80;
extern CameraParameters *D_002F4FBC;
extern GameState D_002A8B58;
extern Vec3 D_002F500C;
extern Vec3 D_00171B30;
extern Vec3 D_00171B40;
extern Vec3 D_00171B50;
extern Vec3 D_00171B60;
extern Vec3 D_00171B70;
extern float D_0015D5F0;
extern float D_0015D5D0;

extern float fabsf(float);
extern float sqrtf(float);
extern void func_1368F8(Vec3 *, CameraFilter *, Vec3 *, CameraFilter *,
                        Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern void func_135DE8(Vec3 *);

void func_136A88(void)
{
    CameraFilter *filter = &D_002F5084;
    float input_scale = filter->gain * filter->input_decay;
    float x = filter->input_x * input_scale;
    float y = filter->input_y * input_scale;
    Vec3 scaled;
    Vec3 magnitude;
    Vec3 output;
    float decay;
    float dx, dy;
    float vx, vy;
    float step_x, step_y;
    float distance;
    CameraParameters *camera;

    D_002A8B58.zoom_base = 3.0f;
    scaled.x = D_00171B60.x * x;
    scaled.y = D_00171B60.y * y;
    scaled.z = 0.0f;
    magnitude.x = D_00171B70.x * fabsf(x);
    magnitude.y = D_00171B70.y * fabsf(y);
    magnitude.z = D_00171B70.z;
    func_1368F8(&output, filter, &D_002F500C, filter, &scaled,
                &D_00171B50, &magnitude, &D_00171B30, &D_00171B40);

    filter->x.target = x * 0.3f;
    filter->y.target = y * 0.3f;
    dx = filter->x.value - filter->x.target;
    dy = filter->y.value - filter->y.target;
    decay = D_002F4F80;
    vx = (filter->x.rate + dx * (1.0f / 3.0f)) * decay;
    vy = (filter->y.rate + dy * (1.0f / 3.0f)) * decay;
    step_x = vx + dx * decay;
    step_y = vy + dy * decay;
    x = step_x + filter->x.target;
    y = step_y + filter->y.target;
    filter->x.value = x;
    filter->y.value = y;
    filter->y.rate = vy - step_y * (1.0f / 3.0f);
    filter->x.rate = vx - step_x * (1.0f / 3.0f);

    distance = sqrtf(x * x + y * y) * (1.0f / 0.3f);
    camera = D_002F4FBC;
    if (camera) {
        camera->zoom = D_0015D5F0 * (distance * 0.2f + 0.2f);
    }
    camera = D_002F4FBC;
    if (camera) {
        camera->elevation = D_0015D5D0 * (distance * 0.3f + 0.5f);
    }
    func_135DE8(&output);
}
