/* RAC5 role
 * Symbol: func_21E018
 * Name: EmitExhaustJets
 * Kind: inferred
 * Subsystem: Particles / Exhaust jets
 * Confidence: medium
 * Behavior: Emits the exhaust of a flying object for one frame. It builds a
 *   spray record from the frame of part 25 and streams about 15 particles per
 *   call, then does the same for three side parts at about 5 per call, each
 *   placed slightly behind its part. The particles inherit the forward
 *   direction of the object times its speed. Each jet keeps its fractional
 *   particle count between frames.
 * Evidence: func_084F28 returns the matrix of a numbered part, the part
 *   numbers of the side jets come from D_00279FA0, func_111698 receives the
 *   effect handle D_00253184 with the spray, the whole count and the age step,
 *   and the phases are stored back in the exhaust record. The caller
 *   LEVEL_08_16ED30 passes the state and the object; the kind of vehicle is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x21E018; one complete USA placement
 */

/* LEVEL_08.REL:0x21E018 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix matrix;
} Object;

typedef struct {
    float speed;
    char pad04[0x14];
    float main_phase;
    float side_phase[3];
} Exhaust;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
    float spread;
    float offset;
    float scale;
    char *preset;
    Vec3 acceleration;
} Spray;

extern int D_00253184;
extern int D_00279FA0[3];
extern char D_003EB918[];
extern char D_003EB950[];

extern float floorf(float x);
extern float sqrtf(float x);
extern float func_084F28(Object *object, Matrix *out, int part);
extern void func_111698(int effect, Spray *spray, int count, float first, float interval);

static __inline__ void Copy3(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *v, const Vec3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Stream(const int *handle, Spray *spray, float *phase, float rate)
{
    int effect = *handle;
    float interval = rate == 0.0f ? 0.0f : 1.0f / rate;
    float before = *phase;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        func_111698(effect, spray, (int)whole, (1.0f - before) * interval, interval);
        *phase = total - whole;
    } else {
        *phase = total;
    }
}

void func_21E018(Exhaust *exhaust, Object *object)
{
    Matrix nozzle;
    Spray spray;
    unsigned int i;

    func_084F28(object, &nozzle, 25);
    Copy3(&spray.position, &nozzle.position);
    Copy3(&spray.axis[0], &nozzle.up);
    Copy3(&spray.axis[1], &nozzle.forward);
    Negate(&spray.axis[2], &nozzle.right);
    Scale(&spray.acceleration, &object->matrix.forward, exhaust->speed);
    Normalize(&spray.axis[2]);
    Normalize(&spray.axis[0]);
    Normalize(&spray.axis[1]);
    spray.spread = 0.95f;
    spray.offset = 0.0f;
    spray.scale = 0.0f;
    spray.preset = D_003EB918;
    Stream(&D_00253184, &spray, &exhaust->main_phase, 15.000001f);

    for (i = 0; i < 3; i++) {
        func_084F28(object, &nozzle, D_00279FA0[i]);
        Subtract(&spray.position, &nozzle.position, &spray.acceleration);
        Copy3(&spray.axis[0], &nozzle.right);
        Copy3(&spray.axis[1], &nozzle.up);
        Negate(&spray.axis[2], &nozzle.forward);
        Normalize(&spray.axis[2]);
        Normalize(&spray.axis[0]);
        Normalize(&spray.axis[1]);
        AddScaled(&spray.position, &spray.axis[2], -0.1f);
        Scale(&spray.acceleration, &object->matrix.forward, exhaust->speed);
        spray.spread = 0.95f;
        spray.offset = 0.0f;
        spray.scale = 0.0f;
        spray.preset = D_003EB950;
        Stream(&D_00253184, &spray, &exhaust->side_phase[i], 5.0000005f);
    }
}
