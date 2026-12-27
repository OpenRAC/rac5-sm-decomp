/* RAC5 role
 * Symbol: func_0F6590
 * Name: UpdateRailCamera
 * Kind: descriptive
 * Subsystem: Giant Clank / Camera
 * Confidence: high
 * Behavior: Advances the camera walker two units along the rail path unless
 *   one of the two halt fields is set. When the walker has reached the end of
 *   the last segment it writes -1 to the rail field and returns. Otherwise it
 *   samples position and direction from the path, turns the previous view
 *   direction toward the new one, builds the view axes from it and hands
 *   position and matrix to the camera functions.
 * Evidence: func_12FE08 walks the 0x38-byte segments at D_002A8B5C,
 *   func_133040 stores the camera position together with a moved flag, and
 *   func_133138 writes both view matrices at D_002F3D68. The flag passed to
 *   func_133040 is 1 while the walker is halted; its use there is still
 *   unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F77B8
 */

/* LEVEL_15.REL:0x0F77B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Position {
    double x, y, z;
} Position;

typedef struct Matrix {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 origin;
} Matrix;

typedef struct Segment {
    char pad_00[0x2C];
    float length_2C;
    char pad_30[0x38 - 0x30];
} Segment;

typedef struct Path {
    Segment *segments;
    int count;
    int unknown_08;
} Path;

typedef struct Walker {
    int index;
    float distance;
} Walker;

typedef struct Rail {
    Path path;
    Walker walker;
} Rail;

typedef struct Mission {
    char pad_00[0x18];
    int rail_18;
    unsigned char halted_1C;
    char pad_1D[0x44040 - 0x1D];
    int paused_44040;
} Mission;

extern Mission D_002A8B58;
extern Rail D_002A8B5C;
extern char D_002A8B68[];
extern float D_002A8B50;
extern float D_002ECBD8[];
extern Matrix D_002F3D68;
extern void func_12FE08(Walker *walker, Path *path, float distance, int loop, int callbacks);
extern void func_1300D8(void *position, void *forward, void *up, void *path, void *walker);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float response, float damping);
extern void func_0EBEC0(Vec3 *right, Vec3 *up, Vec3 *forward);
extern void func_133040(Position *position, int moved);
extern void func_133138(void *matrix);

static __inline__ int IsHalted(void)
{
    return D_002A8B58.halted_1C != 0 || D_002A8B58.paused_44040 != 0;
}

static __inline__ int AtEnd(Walker *walker, Path *path)
{
    return walker->index == path->count - 2 && path->segments[walker->index].length_2C <= walker->distance;
}

static __inline__ void SetForward(Matrix *matrix, Vec3 *direction)
{
    func_0EBEC0(&matrix->right, &matrix->up, direction);
    matrix->forward.x = direction->x;
    matrix->forward.y = direction->y;
    matrix->forward.z = direction->z;
}

void func_0F6590(void)
{
    Rail *rail;
    float step = (2.0f * STEP);
    float halted = (float)IsHalted();
    Position position;
    Vec3 forward;
    Vec3 up;
    Matrix matrix;
    Vec3 direction;

    if (halted != 0.0f)
        step = 0.0f;
    rail = &D_002A8B5C;
    if (step != 0.0f)
        func_12FE08(&rail->walker, &rail->path, step, 0, 1);
    if (step > 0.0f && (unsigned char)AtEnd(&rail->walker, &rail->path)) {
        D_002A8B58.rail_18 = -1;
        return;
    }
    func_1300D8(&position, &forward, &up, rail, D_002A8B68);
    direction = D_002F3D68.forward;
    func_0E5BB8(&direction, D_002ECBD8, &forward, 0.39999998f, D_002A8B50);
    SetForward(&matrix, &direction);
    func_133040(&position, halted != 0.0f);
    func_133138(&matrix);
}
