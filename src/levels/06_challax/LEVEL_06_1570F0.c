/* RAC5 role
 * Symbol: func_1570F0
 * Name: StartCameraObject
 * Kind: descriptive
 * Subsystem: Challax / Scripted camera
 * Confidence: medium
 * Behavior: Does nothing when the camera object has already started.
 *   Otherwise it either clears the object at D_00221EC0 and remembers that, or
 *   installs func_001370 as the camera update, and marks itself started. When
 *   it has a marker it takes the position and angles stored there. When
 *   blending is asked for it saves its own direction and position, copies the
 *   current camera matrix and stores the blend rate from the duration in
 *   seconds. Otherwise, when it has a target, it builds an orthonormal matrix
 *   that looks at the target.
 * Evidence: func_001088 is CAMERA_SetSystemUpdate, func_003450 returns the
 *   current camera matrix, and D_00206D08 is used as the up vector in the
 *   cross product. The meaning of the object at D_00221EC0 and of func_080C60
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1570F0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1570F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, pos;
} Mat4;

typedef struct {
    int pad00;
    Mat4 *place;
} Marker;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
} Target;

typedef struct {
    char pad00[8];
    Marker *marker;
    Target *target;
    Vec3 angles;
    char pad1C[2];
    unsigned char blend;
    unsigned char pending;
    char pad20[4];
    float seconds;
} Setup;

typedef struct {
    Vec3 fromDir;
    Vec3 fromPos;
    float rate;
    unsigned char keepUpdate;
} State;

typedef struct {
    Mat4 m;
    char pad40[5];
    unsigned char started;
    unsigned char blending;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[0x14];
    int elapsed;
} Obj;

extern char D_00221EC0[];
extern Vec3 D_00206D08;

extern float sqrtf(float x);
extern int func_067940(char *object);
extern void func_067800(char *object, int flag);
extern void func_001088(int index, void *(*update)(float *scale, float *angle, int system, void *data), void *object);
extern void *func_001370(float *scale, float *angle, int system, void *data);
extern Mat4 *func_003450(void);
extern void func_080C60(unsigned int value);

static __inline__ void Copy3(Vec3 *out, Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CopyMat(float *out, float *m)
{
    out[8] = m[8];
    out[9] = m[9];
    out[10] = m[10];
    out[11] = m[11];
    out[0] = m[0];
    out[1] = m[1];
    out[2] = m[2];
    out[3] = m[3];
    out[4] = m[4];
    out[5] = m[5];
    out[6] = m[6];
    out[7] = m[7];
    out[12] = m[12];
    out[13] = m[13];
    out[14] = m[14];
    out[15] = m[15];
}

static __inline__ void Sub3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize3(Vec4 *v)
{
    float n2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(n2 < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(n2);
        v->x = v->x * inv;
        v->y = v->y * inv;
        v->z = v->z * inv;
    }
}

static __inline__ void Cross3(Vec4 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_1570F0(Obj *o)
{
    Setup *setup;
    State *state;
    Marker *marker;
    Target *target;
    Vec3 *up;

    if (o->started != 0)
        return;
    setup = o->setup;
    state = o->state;
    if (func_067940(D_00221EC0)) {
        func_067800(D_00221EC0, 0);
        state->keepUpdate = 1;
    } else {
        func_001088(0, func_001370, o);
    }
    o->elapsed = 0;
    o->started = 1;
    marker = setup->marker;
    if (marker != 0) {
        Copy3((Vec3 *)&o->m.pos, &marker->place->right);
        Copy3(&setup->angles, &marker->place->up);
        setup->pending = 0;
    }
    if (setup->blend) {
        Copy3(&state->fromDir, &o->m.forward);
        Copy3(&state->fromPos, &o->m.pos);
        CopyMat(&o->m.right.x, &func_003450()->right.x);
        state->rate = 1.0f / (setup->seconds * 30.0f);
        o->blending = 1;
    } else {
        target = setup->target;
        if (target != 0) {
            Sub3(&o->m.forward, &target->pos, &o->m.pos);
            up = &D_00206D08;
            Normalize3(&o->m.forward);
            o->m.forward.w = 0.0f;
            Cross3(&o->m.right, up, (Vec3 *)&o->m.forward);
            o->m.right.w = 0.0f;
            Normalize3(&o->m.right);
            Cross3(&o->m.up, (Vec3 *)&o->m.forward, (Vec3 *)&o->m.right);
            o->m.up.w = 0.0f;
        }
        o->blending = 0;
    }
    func_080C60(0);
}
