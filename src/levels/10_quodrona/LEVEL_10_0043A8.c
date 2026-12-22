/* RAC5 role
 * Symbol: func_0043A8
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
 * Evidence: func_001758 and func_0017E8 integrate one parameter record of
 *   value, rate, target and mode, sqrtf gives the distance, and D_00234F28 and
 *   D_00234F30 are the decay factors that the start-up code computes with
 *   expf. The field at 0x14C is called heading from its use only.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0043A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0043A8 */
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

extern CameraSlot D_001F8254;
extern float D_00234F28;
extern float D_00234F30;

extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern void func_001758(Parameter *p, float step, float scale, float delta);
extern void func_0017E8(Parameter *p, float delta);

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
    func_001758(p, D_001F8254.active->step, scale, p->target - p->value);
}

static __inline__ void StepAngle(Parameter *p)
{
    func_0017E8(p, Unwind(p->target - p->value));
}

static __inline__ void StepFree(Parameter *p)
{
    func_0017E8(p, p->target - p->value);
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

void func_0043A8(void)
{
    float old;
    float lag;

    StepParameter(&D_001F8254.active->radius, 1.0f);
    StepParameter(&D_001F8254.active->height, 1.0f);
    old = D_001F8254.active->yaw.value;
    StepAngle(&D_001F8254.active->yaw);
    D_001F8254.active->yawTotal = Unwind(D_001F8254.active->yawTotal + (D_001F8254.active->yaw.value - old));
    old = D_001F8254.active->pitch.value;
    StepFree(&D_001F8254.active->pitch);
    D_001F8254.active->pitchTotal += D_001F8254.active->pitch.value - old;
    StepParameter(&D_001F8254.active->zoom, 0.5f);
    D_001F8254.active->zoomCopy = D_001F8254.active->zoom.value;
    D_001F8254.active->distance = Length2(D_001F8254.active->radius.value, D_001F8254.active->height.value - 0.30000001192092896f);
    D_001F8254.active->inverse = 1.0f / D_001F8254.active->distance;
    if (D_001F8254.active->blended < D_001F8254.active->distance) {
        D_001F8254.active->delay -= 1.0f;
        if (D_001F8254.active->delay <= 0.0f) {
            Spring(&D_001F8254.active->blended, &D_001F8254.active->blendSpeed, D_001F8254.active->distance, 0.050000004f, D_00234F28);
            D_001F8254.active->blendSpeed = Positive(D_001F8254.active->blendSpeed);
        }
    } else {
        D_001F8254.active->delay = 15.0f;
        D_001F8254.active->blendSpeed = 0.0f;
    }
    if ((unsigned char)(D_001F8254.active->flags >> 19) & 1) {
        if ((unsigned char)(D_001F8254.active->flags >> 20) & 1) {
            lag = WrapAngle(D_001F8254.active->heading - D_001F8254.active->yaw.value);
            if (lag < -0.1745329350233078f)
                D_001F8254.active->heading = WrapAngle(D_001F8254.active->yaw.value - 0.1745329350233078f);
            else if (lag > 0.1745329350233078f)
                D_001F8254.active->heading = WrapAngle(D_001F8254.active->yaw.value + 0.1745329350233078f);
            SpringAngle(&D_001F8254.active->yaw.value, &D_001F8254.active->headingSpeed, D_001F8254.active->heading, 0.2666666805744171f, D_00234F30);
        } else {
            D_001F8254.active->headingSpeed = 0.0f;
            D_001F8254.active->heading = D_001F8254.active->yaw.value;
        }
    } else {
        D_001F8254.active->heading = D_001F8254.active->yaw.value;
    }
}
