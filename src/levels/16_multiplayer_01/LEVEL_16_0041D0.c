/* RAC5 role
 * Symbol: func_0041D0
 * Name: StepCameraParameters
 * Kind: descriptive
 * Subsystem: Camera / Parameters
 * Confidence: high
 * Behavior: Steps the parameters of the active camera once per frame.
 *   Radius, height, yaw, pitch and zoom move towards their targets, and the
 *   total yaw and pitch turns are updated. The distance and its inverse are
 *   derived from radius and height. A blended distance follows it at once when
 *   the camera moves in, but only after fifteen frames when the distance
 *   grows. With two flag bits set, a second heading follows the yaw within ten
 *   degrees and a spring pulls the yaw towards it; otherwise the heading is
 *   copied.
 * Evidence: func_0015A0 and func_001630 integrate one parameter record of
 *   value, rate, target and mode, sqrtf gives the distance, and D_001DA828 and
 *   D_001DA830 are the decay factors that the start-up code computes with
 *   expf. The field at 0x14C is called heading from its use only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0041D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0041D0 */
typedef struct {
    float value;
    float rate;
    float target;
    float padC;
    int mode;
} Parameter;

typedef struct {
    char pad000[0x40];
    unsigned long flags;
    char pad048[0x30];
    Parameter radius;
    Parameter height;
    Parameter yaw;
    Parameter pitch;
    char pad0C8[4];
    float blended;
    float distance;
    float inverse;
    float blendSpeed;
    float delay;
    char pad0E0[0x6C];
    float heading;
    float headingSpeed;
    char pad154[0x80];
    float step;
    char pad1D8[0xC];
    Parameter zoom;
    char pad1F8[8];
    float zoomCopy;
    char pad204[0x150];
    float yawTotal;
    float pitchTotal;
} Camera;

typedef struct {
    Camera *active;
} CameraSlot;

extern CameraSlot D_0019ACDC;
extern float D_001DA828;
extern float D_001DA830;

extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern void func_0015A0(Parameter *p, float step, float scale, float delta);
extern void func_001630(Parameter *p, float delta);

static __inline__ float Unwind(float a)
{
    if (a > 3.1415927410125732f)
        a -= 6.2831854820251465f;
    else if (a < -3.1415927410125732f)
        a += 6.2831854820251465f;
    return a;
}

static __inline__ float WrapAngle(float a)
{
    return a - floorf(a * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
}

static __inline__ float Length2(float x, float y)
{
    float square = x * x + y * y;

    return sqrtf(square);
}

static __inline__ void StepParameter(Parameter *p, float scale)
{
    func_0015A0(p, D_0019ACDC.active->step, scale, p->target - p->value);
}

static __inline__ void StepAngle(Parameter *p)
{
    func_001630(p, Unwind(p->target - p->value));
}

static __inline__ void StepFree(Parameter *p)
{
    func_001630(p, p->target - p->value);
}

static __inline__ void Spring(float *value, float *speed, float target, float rate, float decay)
{
    float delta = *value - target;
    float v = (*speed + delta * rate) * decay;
    float e = v + delta * decay;

    *value = e + target;
    *speed = v - e * rate;
}

static __inline__ void SpringAngle(float *value, float *speed, float target, float rate, float decay)
{
    float delta = Unwind(*value - target);
    float v = (*speed + delta * rate) * decay;
    float e = v + delta * decay;

    *speed = v - e * rate;
    *value = Unwind(e + target);
}

static __inline__ float Positive(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

void func_0041D0(void)
{
    float old;
    float lag;

    StepParameter(&D_0019ACDC.active->radius, 1.0f);
    StepParameter(&D_0019ACDC.active->height, 1.0f);
    old = D_0019ACDC.active->yaw.value;
    StepAngle(&D_0019ACDC.active->yaw);
    D_0019ACDC.active->yawTotal = Unwind(D_0019ACDC.active->yawTotal + (D_0019ACDC.active->yaw.value - old));
    old = D_0019ACDC.active->pitch.value;
    StepFree(&D_0019ACDC.active->pitch);
    D_0019ACDC.active->pitchTotal += D_0019ACDC.active->pitch.value - old;
    StepParameter(&D_0019ACDC.active->zoom, 0.5f);
    D_0019ACDC.active->zoomCopy = D_0019ACDC.active->zoom.value;
    D_0019ACDC.active->distance = Length2(D_0019ACDC.active->radius.value, D_0019ACDC.active->height.value - 0.30000001192092896f);
    D_0019ACDC.active->inverse = 1.0f / D_0019ACDC.active->distance;
    if (D_0019ACDC.active->blended < D_0019ACDC.active->distance) {
        D_0019ACDC.active->delay -= 1.0f;
        if (D_0019ACDC.active->delay <= 0.0f) {
            Spring(&D_0019ACDC.active->blended, &D_0019ACDC.active->blendSpeed, D_0019ACDC.active->distance, 0.050000004f, D_001DA828);
            D_0019ACDC.active->blendSpeed = Positive(D_0019ACDC.active->blendSpeed);
        }
    } else {
        D_0019ACDC.active->delay = 15.0f;
        D_0019ACDC.active->blendSpeed = 0.0f;
    }
    if ((unsigned char)(D_0019ACDC.active->flags >> 19) & 1) {
        if ((unsigned char)(D_0019ACDC.active->flags >> 20) & 1) {
            lag = WrapAngle(D_0019ACDC.active->heading - D_0019ACDC.active->yaw.value);
            if (lag < -0.1745329350233078f)
                D_0019ACDC.active->heading = WrapAngle(D_0019ACDC.active->yaw.value - 0.1745329350233078f);
            else if (lag > 0.1745329350233078f)
                D_0019ACDC.active->heading = WrapAngle(D_0019ACDC.active->yaw.value + 0.1745329350233078f);
            SpringAngle(&D_0019ACDC.active->yaw.value, &D_0019ACDC.active->headingSpeed, D_0019ACDC.active->heading, 0.2666666805744171f, D_001DA830);
        } else {
            D_0019ACDC.active->headingSpeed = 0.0f;
            D_0019ACDC.active->heading = D_0019ACDC.active->yaw.value;
        }
    } else {
        D_0019ACDC.active->heading = D_0019ACDC.active->yaw.value;
    }
}
