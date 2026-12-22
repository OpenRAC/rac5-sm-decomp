/* RAC5 role
 * Symbol: func_182F60
 * Name: BuildSwayingAttachmentMatrix
 * Kind: descriptive
 * Subsystem: Effects / Swaying attachments
 * Confidence: medium
 * Behavior: Builds the matrix of one attachment of an object. It starts from
 *   an identity matrix, mirrored when the settings ask for it. When both the
 *   sway sizes and the sway speeds are set, it computes three wrapped angles
 *   from the attachment's packed speeds and phases and the object's time, and
 *   turns them into small sine offsets. It adds these to the attachment's
 *   position, applies the object's matrix, and scales the result by a fade
 *   factor that depends on the position along the length; that factor is
 *   returned.
 * Evidence: Packed bytes are expanded linearly to the ranges 0 to 1, 0.7 to
 *   1 and minus pi to pi. func_016DF0 writes a fade factor with ramps at both
 *   ends of the zero to one range, func_131570 multiplies matrices and
 *   func_134F28 scales one. The constant factor of 1 over 32768 suggests
 *   packed model coordinates, which is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x182F60; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x182F60 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
} Mat43;

typedef struct {
    int w_00;
    float length_04;
    float falloff_08;
    unsigned char b_0C;
    unsigned char mirrored_0D;
    char pad_0E[0x18 - 0xE];
    Vec3 amplitude_18;
    Vec3 degrees_24;
    float scale_30;
} Config;

typedef struct {
    float matrix_00[16];
    char pad_40[0x14];
    Config *config_54;
    char pad_58[0x18];
    float time_70;
} Object;

typedef struct {
    Object *object_00;
    int w_04;
    Vec3 offset_08;
    unsigned char speed_14[3];
    unsigned char phase_17[3];
    unsigned char amplitude_x_1A;
    unsigned char amplitude_z_1B;
} Attachment;

extern void func_12FAD8(void *out);
extern void func_131570(Mat43 *out, Mat43 *a, float *b);
extern void func_016DF0(float *out, float position, float falloff);
extern void func_134F28(Mat43 *out, Mat43 *in, int a2, float sx, float sy, float sz);
extern float fmodf(float x, float y);
extern float sinf(float x);

static __inline__ float Unpack(unsigned char value, float low, float high)
{
    return (float)value * ((high - low) / 255.0f) + low;
}

static __inline__ void ToRadians(Vec3 *d, Vec3 *s)
{
    d->x = s->x * 3.1415927410125732f / 180.0f;
    d->y = s->y * 3.1415927410125732f / 180.0f;
    d->z = s->z * 3.1415927410125732f / 180.0f;
}

static __inline__ void Multiply(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x * b->x;
    d->y = a->y * b->y;
    d->z = a->z * b->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ float WrapAngle(float a)
{
    a = fmodf(a, 6.2831854820251465f);
    if (a < -3.1415927410125732f) {
        a += 6.2831854820251465f;
    } else if (a >= 3.1415927410125732f) {
        a -= 6.2831854820251465f;
    }
    return a;
}

static __inline__ void GetFade(float *fade, float position, float *falloff)
{
    *fade = 1.0f;
    func_016DF0(fade, position, *falloff);
}

float func_182F60(Attachment *attachment, Mat43 *out)
{
    Object *object;
    Config *config;
    Vec3 sway;
    Vec3 amplitude;
    Vec3 speed;
    Vec3 angle;
    Vec3 rate;
    float fade;
    float scale;

    object = attachment->object_00;
    config = object->config_54;
    func_12FAD8(out);
    if (config->mirrored_0D) {
        out->right.x = -1.0f;
        out->forward.z = -1.0f;
    }
    if ((config->amplitude_18.x != 0.0f || config->amplitude_18.y != 0.0f || config->amplitude_18.z != 0.0f)
        && (config->degrees_24.x != 0.0f || config->degrees_24.y != 0.0f || config->degrees_24.z != 0.0f)) {
        amplitude.x = Unpack(attachment->amplitude_x_1A, 0.0f, 1.0f);
        amplitude.y = 1.0f;
        amplitude.z = Unpack(attachment->amplitude_z_1B, 0.0f, 1.0f);
        speed.x = Unpack(attachment->speed_14[0], 0.7f, 1.0f);
        speed.y = Unpack(attachment->speed_14[1], 0.7f, 1.0f);
        speed.z = Unpack(attachment->speed_14[2], 0.7f, 1.0f);
        angle.x = Unpack(attachment->phase_17[0], -3.1415927410125732f, 3.1415927410125732f);
        angle.y = Unpack(attachment->phase_17[1], -3.1415927410125732f, 3.1415927410125732f);
        angle.z = Unpack(attachment->phase_17[2], -3.1415927410125732f, 3.1415927410125732f);
        ToRadians(&rate, &config->degrees_24);
        Multiply(&speed, &speed, &rate);
        Scale(&speed, object->time_70 * 0.03333333507180214f);
        Add(&angle, &angle, &speed);
        angle.x = WrapAngle(angle.x);
        angle.y = WrapAngle(angle.y);
        angle.z = WrapAngle(angle.z);
        sway.x = sinf(angle.x);
        sway.y = sinf(angle.y);
        sway.z = sinf(angle.z);
        Multiply(&sway, &sway, &amplitude);
    } else {
        sway.x = 0.0f;
        sway.y = 0.0f;
        sway.z = 0.0f;
    }
    out->pos.y = attachment->offset_08.y + sway.y;
    out->pos.x = attachment->offset_08.x + sway.x;
    out->pos.z = sway.z + attachment->offset_08.z;
    func_131570(out, out, object->matrix_00);
    GetFade(&fade, attachment->offset_08.z / config->length_04, &config->falloff_08);
    scale = fade * config->scale_30 * 0.000030517578125f;
    func_134F28(out, out, 0, scale, scale, scale);
    return fade;
}
