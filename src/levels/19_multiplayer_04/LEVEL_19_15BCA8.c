/* RAC5 role
 * Symbol: func_15BCA8
 * Name: UpdateCameraVisibility
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Updates one flag of an object. It transforms the position of the
 *   object by the inverse of the first matrix of the camera and sets the flag
 *   when the point lies in front of the camera, no farther than a range and
 *   within an angle of the view axis; otherwise it clears the flag. The range
 *   and the angle come from the tables D_001D6208 and D_001D6210, selected by
 *   the previous value of the flag. Without a camera or an invertible matrix
 *   the flag keeps its value.
 * Evidence: func_003048 returns the global camera pointer, func_1039C0
 *   inverts a 4x4 matrix and func_104C00 transforms a point. The function lies
 *   between callbacks of the classes MP04CowCrate and MP04Cowverter; which one
 *   owns the flag at 0xB0 is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15BCA8; one complete USA placement
 */

/* LEVEL_19.REL:0x15BCA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad00[0xB0];
    unsigned char visible;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x1C];
    State *state;
} Object;

extern float D_001D6208[2];
extern float D_001D6210[2];

extern float atan2f(float y, float x);
extern float fabsf(float x);

extern unsigned int func_003048(void);
extern int func_1039C0(float *dst, float *m);
extern void func_104C00(Vec3 *dst, const Mat4 *mat, const Vec3 *v);

void func_15BCA8(void *context, Object *object)
{
    Mat4 *camera = (Mat4 *)func_003048();
    Mat4 inverse;

    if (camera != 0 && func_1039C0(inverse.m, camera->m)) {
        State *state = object->state;
        int visible = state->visible;
        float range;
        float angle;
        Vec3 local;

        state->visible = 0;
        range = D_001D6208[visible];
        angle = D_001D6210[visible];
        func_104C00(&local, &inverse, &object->position);
        if (local.z >= 0.0f && local.z <= range && fabsf(atan2f(local.x, local.z)) <= angle)
            state->visible = 1;
    }
}
