/* RAC5 role
 * Symbol: func_1D02F0
 * Name: PlaceRatchetContactMarks
 * Kind: inferred
 * Subsystem: Player / Effects
 * Confidence: medium
 * Behavior: Handles two animation events of the player object. Event 1 tests
 *   whether the player stands on a surface, takes the joint of the left or
 *   right foot, casts a ray down from it and, when it hits the world or one of
 *   three object kinds, places a mark aligned with the ground under the foot.
 *   Event 2 casts a ray forward from both joints and places a turned mark
 *   where each ray hits. A value in the player state picks one of four mark
 *   types or none, and one of the types needs a minimum speed.
 * Evidence: The function is the entry at 0x2254A4 of the class data of
 *   Ratchet. The two joint numbers are 97 and 104, func_085008 returns a joint
 *   position and func_021658 is the ray test. func_21B648, func_2189F0,
 *   func_215448 and func_212F98 forward to LEVEL_01:0x1D1690, which places an
 *   effect on a contact. The meaning of the value at 0x5D0 of the player (1,
 *   2, 5, 6, 8, 10, 12, 13) is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1D17F0
 */

/* LEVEL_08.REL:0x1D17F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char bytes[0x20];
} Sample;

struct Moby;

typedef struct {
    char pad00[0x2C];
    int (*sample)(int index, Vec4 *point, Sample *sample, struct Moby *moby);
} Surface;

typedef struct {
    char pad00[0x10];
    Surface *surface;
    char pad14[0x2B];
    unsigned char kind;
} Model;

typedef struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    char pad44[0x20];
    int flags;
} Moby;

typedef struct {
    Vec4 normal;
    Moby *object;
    int kind;
    char pad18[8];
} Contact;

typedef struct {
    char pad00[0xC];
    int kind;
    int argument;
} Event;

typedef struct {
    char pad000[0x270];
    float speed;
    char pad274[0x35C];
    int ground;
} Player;

extern Player D_002843D0;
extern const int D_00273100[2];
extern const float D_00273108[2];

extern float sqrtf(float x);
extern void func_085008(void *object, float *position, int joint);
extern int func_021658(float *distance, Contact *contact, const Vec4 *origin, const Vec4 *direction, float length, unsigned int mask, unsigned int value, unsigned int reject);
extern void func_135498(Vec4 *out, const Vec4 *in, const Vec4 *axis, float angle);
extern void func_212F98(Matrix *matrix, Contact *contact, float scale, int mode);
extern void func_215448(Matrix *matrix, Contact *contact, float scale, int mode);
extern void func_2189F0(Matrix *matrix, Contact *contact, float scale, int mode);
extern void func_21B648(Matrix *matrix, Contact *contact, float scale, int mode);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Negate(Vec4 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f) {
        return;
    }
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float Direction(Vec4 *out, const Vec4 *in)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f) {
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return length;
}

static inline void Finish(Matrix *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->forward.w = 0.0f;
    matrix->position.w = 1.0f;
}

int func_1D02F0(Moby *moby, Event *event)
{
    switch (event->kind) {
    case 1: {
        Vec4 point;
        Sample sample;
        Vec4 position;
        Vec4 start;
        Vec4 down;
        Contact contact;
        Vec4 mark;
        Matrix matrix;
        float distance;
        int foot;
        Player *player;

        if (moby->model->surface->sample != 0 && moby->model->surface->sample(0, &point, &sample, moby)) {
            foot = event->argument & 1;
            if (moby->flags & 0x20) {
                break;
            }
            if (moby->model == 0) {
                break;
            }
            player = &D_002843D0;
            switch (player->ground) {
            case 5:
                if (player->speed < (0.050000004f * STEP)) {
                    break;
                }
            case 1:
            case 2:
            case 8:
            case 10:
            case 13:
                func_085008(moby, &position.x, D_00273100[foot]);
                AddScaled(&start, &position, &moby->up, 0.3f);
                Negate(&down, &moby->up);
                distance = 0.0f;
                contact.kind = 0;
                if (!func_021658(&distance, &contact, &start, &down, 1.0f, 0x838, 0, 0)) {
                    break;
                }
                if (contact.kind == 0) {
                    break;
                }
                if (contact.kind == 2) {
                    int kind = contact.object->model->kind;

                    if (kind != 5) {
                        if (kind != 4) {
                            if (kind != 6) {
                                break;
                            }
                        }
                    }
                }
                AddScaled(&mark, &start, &down, distance - 0.02f);
                Copy(&matrix.position, &mark);
                Copy(&matrix.up, &contact.normal);
                Cross(&matrix.forward, &moby->forward, &matrix.up);
                Direction(&matrix.forward, &matrix.forward);
                Cross(&matrix.right, &matrix.up, &matrix.forward);
                if (player->ground == 1 || player->ground == 8 || player->ground == 10) {
                    func_21B648(&matrix, &contact, 1.0f, 0);
                } else if (player->ground == 2 || player->ground == 13) {
                    func_2189F0(&matrix, &contact, 1.0f, 0);
                } else if (player->ground == 5) {
                    func_215448(&matrix, &contact, 1.0f, 0);
                } else if (player->ground == 6 || player->ground == 12) {
                    func_212F98(&matrix, &contact, 1.0f, 0);
                }
                break;
            }
        }
        break;
    }
    case 2: {
        Player *player;

        if (moby->flags & 0x20) {
            break;
        }
        if (moby->model == 0) {
            break;
        }
        player = &D_002843D0;
        switch (player->ground) {
        case 5:
            if (player->speed < (0.050000004f * STEP)) {
                break;
            }
        case 1:
        case 2:
        case 8:
        case 10: {
            Contact contact;
            Matrix matrix;
            float distance = 0.0f;
            unsigned int i;

            for (i = 0; i < 2; i++) {
                Copy(&matrix.forward, &moby->up);
                func_135498(&matrix.forward, &matrix.forward, &moby->forward, D_00273108[i]);
                Cross(&matrix.right, &moby->up, &matrix.forward);
                matrix.right.w = 0.0f;
                Normalize(&matrix.right);
                Cross(&matrix.up, &matrix.forward, &matrix.right);
                matrix.up.w = 0.0f;
                func_085008(moby, &matrix.position.x, D_00273100[i]);
                if (func_021658(&distance, &contact, &matrix.position, &moby->forward, 1.0f, 0x818, 0, 0)) {
                    AddScaled(&matrix.position, &matrix.position, &moby->forward, distance - 0.01f);
                    Finish(&matrix);
                    if (player->ground == 1 || player->ground == 8 || player->ground == 10) {
                        func_21B648(&matrix, &contact, 1.0f, 1);
                    } else if (player->ground == 2) {
                        func_2189F0(&matrix, &contact, 1.0f, 1);
                    } else if (player->ground == 5) {
                        func_215448(&matrix, &contact, 1.0f, 1);
                    }
                }
            }
            break;
        }
        }
        break;
    }
    }
    return 0;
}
