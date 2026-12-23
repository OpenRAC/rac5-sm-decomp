/* RAC5 role
 * Symbol: func_1CA280
 * Name: TubeController_Draw
 * Kind: descriptive
 * Subsystem: Level objects / TubeController
 * Confidence: high
 * Behavior: Tests the two ends of the tube's path against the five planes of
 *   the camera with the radius of the swirl table. For the first end that is
 *   visible it builds a frame from the shared axes D_00220D40 and the end
 *   position lowered by 0.3 and draws the rotating swirl there; the second end
 *   is then not tested.
 * Evidence: The accepted update slot of TubeController registers this
 *   function as its draw callback. func_1D74C0 draws the elements of the table
 *   D_00211F00 with the rotation and scroll values that the update advances.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1CA280; one complete USA placement
 */

/* LEVEL_10.REL:0x1CA280 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 normal;
    float distance;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane planes[5];
} Camera;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Matrix;

typedef struct {
    char pad[0x14];
} A;

typedef struct {
    char pad[0x10];
} B;

typedef struct {
    float radius;
} S;

typedef struct {
    int field_00;
    Vec4 *points;
} Path;

typedef struct {
    Path *path;
} Parameters;

typedef struct {
    char pad00[0x5C];
    A rotation[2];
    B scroll[2];
} State;

typedef struct {
    char pad00[0x54];
    Parameters *parameters;
    State *state;
} Actor;

extern Camera *D_001FF140;
extern S D_00211F00;
extern Matrix D_00220D40;
extern int D_00220DF8;

extern void func_1D74C0(A *rotation, B *scroll, Frame *frame, S *table, int *state, float x, float y);

static __inline__ unsigned char IsVisible(const Vec3 *position, float radius)
{
    float x = position->x;
    float y = position->y;
    float z = position->z;
    const Plane *plane = D_001FF140->planes;
    const Plane *end = plane + 5;

    do {
        if (x * plane->normal.x + y * plane->normal.y + z * plane->normal.z + plane->distance < -radius)
            return 0;
        plane++;
    } while (plane != end);
    return 1;
}

static __inline__ void CopyAxis(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_1CA280(Actor *actor)
{
    State *state = actor->state;
    Path *path = actor->parameters->path;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (IsVisible((Vec3 *)&path->points[i], D_00211F00.radius)) {
            Frame frame;

            CopyAxis(&frame.right, &D_00220D40.right);
            CopyAxis(&frame.up, &D_00220D40.up);
            CopyAxis(&frame.forward, &D_00220D40.forward);
            CopyAxis(&frame.position, &path->points[i]);
            frame.position.z += -0.3f;
            func_1D74C0(state->rotation, state->scroll, &frame, &D_00211F00, &D_00220DF8, 1.0f, 0.0f);
            break;
        }
    }
}
