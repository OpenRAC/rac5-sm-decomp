/* LEVEL_01:0x1571F0 -- Butterfly initializer. The path field is an offset
   before initialization and holds the relocated address afterward. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad00[0x4c];
    unsigned int path;
    float step;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x14];
    State *state;
} Obj;

extern unsigned char *D_00206D94;
extern Vec4 D_00217E88;
extern float fabsf(float x);
extern float sqrtf(float x);

static __inline__ void Scale(Vec4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

int func_1571F0(Obj *obj)
{
    State *state = obj->state;
    unsigned int offset = state->path;
    Path *path;
    Vec4 *points;
    float length_squared;

    if (offset != 0)
        state->path = (unsigned int)(D_00206D94 + offset);
    if (offset == 0 || fabsf(state->step) <= 0.00001f)
        return 0;

    path = (Path *)state->path;
    points = path->points;
    obj->position.x = points[0].x;
    obj->position.y = points[0].y;
    obj->position.z = points[0].z;

    points = path->points;
    obj->forward.x = points[1].x - points[0].x;
    obj->forward.y = points[1].y - points[0].y;
    obj->forward.z = points[1].z - points[0].z;
    length_squared = obj->forward.x * obj->forward.x + obj->forward.y * obj->forward.y
                   + obj->forward.z * obj->forward.z;
    if (!(length_squared < 2.384185791015625e-7f))
        Scale(&obj->forward, 1.0f / sqrtf(length_squared));

    obj->right.x = D_00217E88.y * obj->forward.z - D_00217E88.z * obj->forward.y;
    obj->right.y = D_00217E88.z * obj->forward.x - D_00217E88.x * obj->forward.z;
    obj->right.w = 0.0f;
    obj->right.z = D_00217E88.x * obj->forward.y - D_00217E88.y * obj->forward.x;
    length_squared = obj->right.x * obj->right.x + obj->right.y * obj->right.y
                   + obj->right.z * obj->right.z;
    if (!(length_squared < 2.384185791015625e-7f))
        Scale(&obj->right, 1.0f / sqrtf(length_squared));

    obj->up.x = obj->forward.y * obj->right.z - obj->forward.z * obj->right.y;
    obj->up.y = obj->forward.z * obj->right.x - obj->forward.x * obj->right.z;
    obj->up.z = obj->forward.x * obj->right.y - obj->forward.y * obj->right.x;
    obj->up.w = 0.0f;
    state->step = state->step * 0.5f * 0.033333335f * 60.0f;
    return 1;
}

/* Isolated link at LEVEL_01.REL 0x1571F0 with gnu-ee-trial-divpad / gnu-ee-trial:
 * 700 of 776 bytes, 188 differing words, first at +0x8.
 * Trace descriptor registration into the runtime class initializer path and
 * recover the sqrt/branch scheduling with independent controls for the two
 * named fallback calls.
 */
