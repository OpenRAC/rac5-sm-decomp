/* RAC5 role
 * Symbol: func_0F64E8
 * Name: RestartRailCamera
 * Kind: descriptive
 * Subsystem: Giant Clank / Camera
 * Confidence: high
 * Behavior: Puts the camera walker at the start of the stored rail segment,
 *   samples the position and direction there, builds the view axes from the
 *   direction and resets the camera to that pose. It also clears one word of
 *   the level state.
 * Evidence: func_12FDF8 sets the walker's index and clears its distance,
 *   func_1300D8 samples the path at the walker, and func_0EBEC0 builds two
 *   axes perpendicular to a direction. func_1324A0 resets the camera state
 *   from a position and three axes. The use of the cleared word at 0x44080 of
 *   D_002A8B58 is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F64E8, LEVEL_21.REL + 0x0F64E8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F64E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    double x;
    double y;
    double z;
} Position;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Axes;

typedef struct {
    void *segments;
    int count;
    int w_08;
} Path;

typedef struct {
    int index;
    float distance;
} Walker;

typedef struct {
    char pad_00[4];
    Path path;
    Walker walker;
    int rail_18;
    char pad_1C[0x44080 - 0x1C];
    int w_44080;
} Mission;

extern Mission D_002A8B58;

extern void func_12FDF8(Walker *walker, int index);
extern void func_1300D8(Position *position, Vec3 *forward, Vec3 *up, Path *path, Walker *walker);
extern void func_0EBEC0(Vec3 *right, Vec3 *up, const Vec3 *forward);
extern void func_1324A0(Position *position, Axes *axes);

static __inline__ void SetForward(Axes *axes, const Vec3 *direction)
{
    func_0EBEC0(&axes->right, &axes->up, direction);
    axes->forward.x = direction->x;
    axes->forward.y = direction->y;
    axes->forward.z = direction->z;
}

void func_0F64E8(void)
{
    Position position;
    Vec3 forward;
    Vec3 up;
    Axes axes;
    Path *path = &D_002A8B58.path;

    func_12FDF8(&D_002A8B58.walker, D_002A8B58.rail_18);
    func_1300D8(&position, &forward, &up, path, &D_002A8B58.walker);
    SetForward(&axes, &forward);
    func_1324A0(&position, &axes);
    D_002A8B58.w_44080 = 0;
}
