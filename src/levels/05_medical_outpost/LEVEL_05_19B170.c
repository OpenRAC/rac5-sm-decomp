/* Consume the pending event and emit from attachment 0x56. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 position;
} Matrix;

typedef struct {
    unsigned char reserved_00[0x3A];
    unsigned char pending;
} Work;

typedef struct {
    unsigned char reserved_00[0x58];
    Work *work;
} Actor;

typedef struct SpawnedActor SpawnedActor;

extern float D_00206CC0[16];
extern const float D_00212E18[3];
extern float func_07A658(int actor, int matrix, int attachment);
extern void *func_0198F0(void);
extern SpawnedActor *func_1997E0(Matrix *frame, Actor *actor, const Vec4 *direction);
extern float sqrtf(float value);

static __inline__ void normalize(Vec4 *v)
{
    float length_squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length_squared < 2.384185791015625e-7f)
        return;
    inverse = 1.0f / sqrtf(length_squared);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

void func_19B170(char *entry)
{
    Actor *actor = (Actor *)entry;
    Work *work = actor->work;
    Matrix attachment;
    Matrix frame;
    Vec4 direction;
    const Vec4 *view;
    float x, y, z;

    if (!work->pending)
        return;

    func_07A658((int)actor, (int)&attachment, 0x56);
    frame.z.x = D_00206CC0[8];
    frame.z.y = D_00206CC0[9];
    frame.z.z = D_00206CC0[10];
    frame.z.w = D_00206CC0[11];
    frame.y.x = D_00206CC0[4];
    frame.y.y = D_00206CC0[5];
    frame.y.z = D_00206CC0[6];
    frame.y.w = D_00206CC0[7];
    frame.position.x = D_00206CC0[12];
    frame.position.y = D_00206CC0[13];
    frame.position.z = D_00206CC0[14];
    frame.position.w = D_00206CC0[15];
    frame.x.w = attachment.y.w;
    frame.x.x = attachment.y.x;
    frame.x.y = attachment.y.y;
    frame.x.z = attachment.y.z;
    normalize(&frame.x);
    frame.y.x = attachment.z.x;
    frame.y.w = attachment.z.w;
    frame.y.y = attachment.z.y;
    frame.y.z = attachment.z.z;
    normalize(&frame.y);
    frame.z.x = attachment.x.x;
    frame.z.w = attachment.x.w;
    frame.z.y = attachment.x.y;
    frame.z.z = attachment.x.z;
    normalize(&frame.z);

    x = attachment.position.x + frame.x.x * D_00212E18[0];
    y = attachment.position.y + frame.x.y * D_00212E18[0];
    z = attachment.position.z + frame.x.z * D_00212E18[0];
    x += frame.y.x * D_00212E18[1];
    y += frame.y.y * D_00212E18[1];
    z += frame.y.z * D_00212E18[1];
    x += frame.z.x * D_00212E18[2];
    y += frame.z.y * D_00212E18[2];
    z += frame.z.z * D_00212E18[2];
    frame.position.z = z;
    frame.position.x = x;
    frame.position.y = y;

    view = (const Vec4 *)func_0198F0();
    direction.x = view->x;
    direction.y = view->y;
    direction.z = view->z;
    direction.y += 1.2f;
    direction.x -= frame.position.x;
    direction.y -= frame.position.y;
    direction.z -= frame.position.z;
    normalize(&direction);
    func_1997E0(&frame, actor, &direction);
    work->pending = 0;
}

/* USA Medical Outpost, [0x19B170, 0x19B57C).
 * GNU EE trial division padding with -O2 -G0 links 1,036 exact bytes
 * in isolation, including the four sqrtf sites. Promotion requires
 * the initializer's one-argument slot to pass the full program gate. */
