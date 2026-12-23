/* RAC5 role
 * Symbol: func_1D47E0
 * Name: TMRobotTorsoLeavePath
 * Kind: inferred
 * Subsystem: Moby classes / TMRobotTorsoA
 * Confidence: medium
 * Behavior: Path callback of the robot torso. It calls func_1D4230 with key
 *   0, removes the object from the rider list of its path together with the
 *   matching state byte, stores the horizontal position and facing of the
 *   object in its record and sets the step byte to 12. When the up axis is not
 *   vertical, the forward, right and up axes are rebuilt from the fixed
 *   vertical D_00230D88.
 * Evidence: The activation of the torso at LEVEL_03:0x1D1388 registers this
 *   address with its path resource. The path state holds 26 object pointers at
 *   +0x20, their bytes at +0x88 and a count at +0xA4. That the call means the
 *   end of the path and what step 12 does is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D47E0; one complete USA placement
 */

/* LEVEL_03.REL:0x1D47E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
} Matrix;

typedef struct Obj Obj;

typedef struct {
    char pad_00[0x20];
    Obj *riders[26];
    unsigned char states[28];
    unsigned char count;
} PathState;

typedef struct {
    char pad_00[0x54];
    PathState *state;
} Path;

typedef struct {
    char pad_00[0x34];
    Path *path;
} Setup;

typedef struct {
    float x;
    float z;
    float dir_x;
    float dir_z;
} Stop;

typedef struct {
    char pad_00[0x30];
    Stop stop;
    char pad_40[0x38];
    unsigned char step;
} Node;

struct Obj {
    Matrix matrix;
    char pad_3C[0x18];
    Setup *setup;
    Node *node;
};

extern const Vec3 D_00230D88;

extern int func_1D4230(Obj *o, int key);

static __inline__ void Leave(Path *path, Obj *o)
{
    PathState *state = path->state;
    unsigned int i;

    for (i = 0; i < state->count; i++) {
        if (state->riders[i] == o) {
            state->riders[i] = 0;
            state->states[i] = 0;
        }
    }
}

static __inline__ void SetStop(Stop *stop, float x, float z, float dir_x, float dir_z)
{
    stop->x = x;
    stop->z = z;
    stop->dir_x = dir_x;
    stop->dir_z = dir_z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Level(Matrix *m)
{
    if (m->up.y != 1.0f) {
        Cross(&m->forward, &m->right, &D_00230D88);
        Cross(&m->right, &D_00230D88, &m->forward);
        Cross(&m->up, &m->forward, &m->right);
    }
}

void func_1D47E0(Obj *o)
{
    Setup *setup = o->setup;
    Node *node = o->node;

    func_1D4230(o, 0);
    Leave(setup->path, o);
    SetStop(&node->stop, o->matrix.pos.x, o->matrix.pos.z, o->matrix.forward.x, o->matrix.forward.z);
    node->step = 12;
    Level(&o->matrix);
}
