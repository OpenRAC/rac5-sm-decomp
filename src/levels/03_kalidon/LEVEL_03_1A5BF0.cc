/* RAC5 role
 * Symbol: func_1A5BF0
 * Name: UpdateMungoDroneEffects
 * Kind: inferred
 * Subsystem: Enemies / Mungo drone
 * Confidence: medium
 * Behavior: Per-frame handler of a Mungo drone. In state 9 it throws, once,
 *   up to three pieces from three bones in random directions around the
 *   forward vector and sets flag 0x20 of the object. Otherwise, when the
 *   second coordinate of its position is 29 or more and it lies outside the
 *   view planes, it calls func_07C468 and returns. In all other cases it ends
 *   with func_1A5ED0, which starts the tracer effect.
 * Evidence: No direct call exists: LEVEL_03:0x1A30E8, the activate callback
 *   of class MungoDrone, stores this address in the owner record of the
 *   object. func_1BFB10 creates an object from two parameter records and a
 *   key, func_07CC90 and func_123310 give the bone matrix, and func_07B1A0
 *   tests a sphere against the view planes. When the owner calls the handler
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A5BF0; one complete USA placement
 */

/* LEVEL_03.REL:0x1A5BF0 */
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
    char pad00[0x24];
    float radius;
    char pad28[0xC];
} Model;

typedef struct {
    int f00;
    Model *models;
} ModelTable;

typedef struct {
    Matrix matrix;
    ModelTable *table;
    unsigned char model;
    unsigned char state;
    char pad46[0x1E];
    int flags;
    char pad68[8];
    float timer;
} Drone;

extern const int D_0023FCA8[];
extern const int D_0023FCB8[];
extern char D_0023FCC8[];
extern char D_0023FCE0[];

extern "C" {
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_07B1A0(Vec4 *sphere);
extern void func_07C468(Drone *drone, int notify);
extern float func_07CC90(Drone *drone, Matrix *out, int bone);
extern void func_123310(Matrix *out, Matrix *a, Matrix *b);
extern void func_1A5ED0(Drone *drone);
extern void *func_1BFB10(char *config, char *parameters, int key, Matrix *matrix, Vec3 *direction);

void func_1A5BF0(Drone *drone);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.9258361651867267e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static inline void Add(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline int IsVisible(Drone *drone)
{
    Vec4 sphere;

    Copy(&sphere, &drone->matrix.position);
    sphere.w = drone->table->models[drone->model].radius;
    return func_07B1A0(&sphere);
}

void func_1A5BF0(Drone *drone)
{
    if (drone->state == 9 && drone->timer == 0.0f) {
        Matrix matrix;
        Vec3 direction;
        unsigned int i;

        drone->timer = 1.0f;
        for (i = 0; i < 3; i++) {
            func_07CC90(drone, &matrix, D_0023FCB8[i]);
            func_123310(&matrix, &matrix, &drone->matrix);
            RandomDirection(&direction);
            Add(&direction, &direction, (Vec3 *)&drone->matrix.forward);
            if (!func_1BFB10(D_0023FCE0, D_0023FCC8, D_0023FCA8[i], &matrix, &direction))
                break;
        }
        drone->flags |= 0x20;
    } else if (drone->matrix.position.y >= 29.0f && !IsVisible(drone)) {
        func_07C468(drone, 1);
        return;
    }
    func_1A5ED0(drone);
}
