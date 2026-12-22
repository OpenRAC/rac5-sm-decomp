/* RAC5 role
 * Symbol: func_17E888
 * Name: DrawBeamModel
 * Kind: inferred
 * Subsystem: Rendering / Effects
 * Confidence: medium
 * Behavior: Copies the object's transform to a local 4x3 matrix, multiplies
 *   its third axis by the given length and moves its origin 2.5 units along
 *   the object's third axis. It then fills a parameter block with a zero
 *   offset, the scale pair D_00210960 and an opaque white color, and queues
 *   the model D_003829F8 with the texture word D_001F76F4 in the active
 *   display channel after resetting the channel's cached state.
 * Evidence: func_11F8B8 copies four rows into a 4x3 matrix and D_001E57F4 is
 *   the channel mask tested in the accepted display functions. func_095FD0
 *   receives the model, a count of 30, the texture and the parameter block;
 *   that it is a beam is inferred from the length scaling.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17E888; one complete USA placement
 */

/* LEVEL_05.REL:0x17E888 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 axis[4];
} Transform;

typedef struct {
    float u, v;
} Vec2;

typedef struct {
    int kind;
    Vec3 *matrix;
    Vec2 offset;
    Vec2 scale;
    unsigned int color;
} DrawParams;

extern unsigned int D_001E57F4;
extern int D_001F76F4;
extern Vec2 D_00210960;
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];
extern int D_003829F8[];

extern void *memset(void *destination, int value, unsigned int size);
extern void func_11F8B8(Vec3 *out, Vec4 *source);
extern int func_095FD0(int *model, int count, int texture, int d, int e, DrawParams *params, unsigned int channel);

static __inline__ void ScaleBy(Vec3 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void AddScaled(Vec3 *v, Vec4 *direction, float scale)
{
    v->x = v->x + direction->x * scale;
    v->y = v->y + direction->y * scale;
    v->z = v->z + direction->z * scale;
}

static __inline__ void Draw(int *model, int count, int texture, DrawParams *params)
{
    unsigned int i;
    int mask;

    for (i = 0; i < 1; i++) {
        mask = 1 << i;
        if (D_001E57F4 & mask) {
            D_002884E8[i] = 0;
            D_002884F0[i] = 0;
            D_002884F8[i] = -1;
            func_095FD0(model, count, texture, 0, 0, params, i);
        }
    }
}

void func_17E888(Transform *object, float length)
{
    Vec3 matrix[4];
    Vec2 offset;
    Vec2 scale;
    DrawParams params;
    DrawParams *p;

    func_11F8B8(matrix, object->axis);
    ScaleBy(&matrix[2], length);
    AddScaled(&matrix[3], &object->axis[2], 2.5f);
    memset(&offset, 0, sizeof(offset));
    scale = D_00210960;
    params.kind = 15;
    params.matrix = matrix;
    params.offset = offset;
    params.scale = scale;
    p = &params;
    p->color = 0xFFFFFFFF;
    Draw(D_003829F8, 30, D_001F76F4, p);
}
