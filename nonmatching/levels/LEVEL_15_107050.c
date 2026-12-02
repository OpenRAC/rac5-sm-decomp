/* USA LEVEL_15 and LEVEL_21 at 0x107050. Measured 2 December 2026.
 * gnu-ee-trial-divpad, gnu-ee-trial assembler, -quiet -O2 -G0.
 * Linked 748 of 756 bytes at each placement.
 * 186 differing words, first at +0x0.
 * Reopen after the following review.
 * Recover the original frame and the lifetime of the axis and event
 * pointers, then compare the two ordered square-root paths against the
 * distinct 10EFC0 initializer.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int f00;
    float f04;
    int f08;
    int f0C;
    char pad10[0xF8];
    int f108;
    int f10C;
} EventQueue;

typedef struct {
    char pad00[0x20];
    unsigned char enabled;
    char pad21[3];
    float start;
    float period;
} EventConfig;

typedef struct {
    char pad00[0xC];
    float speedLimit;
    float acceleration;
    float angle;
    char pad18[0xF8];
    EventConfig event;
} Config;

typedef struct {
    char pad00[0xC];
    float elapsed;
    float invTime;
    float split;
    float invSplit;
    float invTail;
    Vec3 delta;
    unsigned char finished;
    char pad2D[3];
    float rampScale;
    float cruiseScale;
    char pad38[4];
    float basis[9];
    Vec3 origin;
    char pad6C[0xC0];
    EventQueue queue;
    Vec3 start;
    Vec3 end;
    char pad254[0x1DC];
    Config *config;
    char pad434[0x148];
    float f57C;
} Object;

extern Vec3 D_002F3D68[3];

extern float sqrtf(float x);
extern void func_0E5AD8(float *ramp, float *time, float *split, float distance, float speedLimit, float acceleration);
extern void func_0EB9C8(float *right, float *up, Vec3 *forward, Vec3 *upHint, Vec3 *fallback);
extern void func_0E96C8(float *out, float *in);
extern void func_104608(Object *obj, Vec3 *axis, float lo, float hi, float angle);
extern void func_1048B0(Object *obj);
extern int *func_0FCE60(EventQueue *queue, int key);
extern void func_0FD520(int *event, EventConfig *config);
extern void *func_0FD598(void *out, void *event, float step);
extern void func_104B30(Object *obj, int mask, float lo, float hi);

void func_107050(Object *obj)
{
    Config *cfg = obj->config;
    Vec3 delta;
    Vec3 axis;
    float basis[9];
    float lengthSquared;
    float ramp;
    float time;
    float split;
    float invTime;
    float cruiseScale;
    float rampScale;
    int *event;

    delta.x = obj->end.x - obj->start.x;
    delta.y = obj->end.y - obj->start.y;
    delta.z = obj->end.z - obj->start.z;
    lengthSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;

    if (lengthSquared < 2.384185791015625e-07f) {
        axis.x = D_002F3D68[2].x;
        axis.y = D_002F3D68[2].y;
        axis.z = D_002F3D68[2].z;
    } else {
        float invLength = 1.0f / sqrtf(lengthSquared);
        axis.x = invLength * delta.x;
        axis.y = invLength * delta.y;
        axis.z = invLength * delta.z;
    }

    func_0E5AD8(&ramp, &time, &split, sqrtf(lengthSquared), cfg->speedLimit, cfg->acceleration);
    invTime = 1.0f / time;
    ramp *= invTime;
    cruiseScale = 1.0f / (1.0f - ramp);
    rampScale = -ramp * cruiseScale;

    func_0EB9C8(basis, basis + 3, &axis, &D_002F3D68[1], &D_002F3D68[0]);
    basis[6] = axis.x;
    basis[7] = axis.y;
    basis[8] = axis.z;
    obj->invSplit = 1.0f / split;
    obj->invTime = invTime;
    obj->elapsed = 0.0f;
    obj->split = split;
    obj->invTail = 1.0f / (2.0f - split);
    obj->delta = delta;
    obj->rampScale = rampScale;
    obj->cruiseScale = cruiseScale;
    obj->finished = 0;
    func_0E96C8(obj->basis, basis);
    obj->origin.x = obj->start.x;
    obj->origin.y = obj->start.y;
    obj->origin.z = obj->start.z;
    func_104608(obj, &axis, 0.0f, 3.1415927410125732f, cfg->angle);
    func_1048B0(obj);
    event = func_0FCE60(&obj->queue, (int)func_0FD598);
    func_0FD520(event, &cfg->event);
    func_104B30(obj, 0x3C, 0.0f, 1.0f);
    obj->f57C = 1.0f;
}
