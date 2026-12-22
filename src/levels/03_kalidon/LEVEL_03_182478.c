/* RAC5 role
 * Symbol: func_182478
 * Name: DrawRingMeshes
 * Kind: descriptive
 * Subsystem: Effects / Mesh rings
 * Confidence: high
 * Behavior: Does nothing when the strength of the effect is zero or less.
 *   Otherwise it walks the rings of a model: each ring gets a copy of the
 *   effect frame moved by its offset and scaled by its size, a colour whose
 *   four bytes are multiplied by the strength, and its own texture offset, and
 *   is submitted for every enabled view.
 * Evidence: D_003B1A14 holds the vertex buffer and vertex count that a
 *   neighbouring builder fills for the same rings, func_126D10 translates a
 *   frame, func_127320 scales it, and func_0986F8 receives the mesh record and
 *   the view index. The effect that owns the rings is not named by this code.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x182478; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x182478 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float u;
    float v;
} Uv;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    int kind;
    Frame *frame;
    Uv offset;
    Uv scale;
    unsigned int color;
} Mesh;

typedef struct {
    int vertices;
    int count;
    int unk_08;
} MeshData;

typedef struct {
    int data;
    unsigned int color;
    Vec3 position;
    Vec3 size;
    Uv scale;
    char pad_28[0xC];
    int state;
} Ring;

typedef struct {
    char pad_000[0x228];
    Ring *rings;
    int count;
} Model;

typedef struct {
    char pad_000[0xB8];
    Frame frame;
    char pad_0E8[0x178];
    float strength;
    char pad_264[8];
    Uv offsets[1];
} Effect;

extern MeshData D_003B1A14[];
extern unsigned int D_0020EAF4;
extern int D_002B74A8[];
extern int D_002B74B0[];
extern int D_002B74B8[];

extern void func_126D10(float *destination, void *unused, const float *source, float x, float y, float z);
extern void func_127320(int flag, Frame *frame, float x, float y, float z);
extern int func_0986F8(int vertices, int count, int state, int d, int e, Mesh *mesh, unsigned int view);

static inline void Translate(Frame *out, const Frame *in, const Vec3 *offset)
{
    func_126D10(&out->right.x, 0, &in->right.x, offset->x, offset->y, offset->z);
}

static inline void Scale(Frame *frame, const Vec3 *size)
{
    func_127320(0, frame, size->x, size->y, size->z);
}

static inline unsigned int Fade(const Ring *ring, float strength)
{
    float r = (ring->color & 0xFF) * strength;
    float g = ((ring->color >> 8) & 0xFF) * strength;
    float b = ((ring->color >> 16) & 0xFF) * strength;
    float a = ((ring->color >> 24) & 0xFF) * strength;

    return ((int)a << 24) | ((int)b << 16) | ((int)g << 8) | (int)r;
}

static inline void Submit(int vertices, int count, int state, Mesh *mesh)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0020EAF4 & (1 << view)) {
            D_002B74A8[view] = 0;
            D_002B74B0[view] = 0;
            D_002B74B8[view] = -1;
            func_0986F8(vertices, count, state, 0, 0, mesh, view);
        }
    }
}

static inline void DrawMesh(MeshData *data, int state, Frame *frame, const Uv *offset, const Uv *scale, unsigned int color)
{
    Mesh mesh;

    mesh.kind = 0xF;
    mesh.frame = frame;
    mesh.offset = *offset;
    mesh.scale = *scale;
    mesh.color = color;
    Submit(data->vertices, data->count, state, &mesh);
}

void func_182478(Effect *effect, Model *model)
{
    float strength = effect->strength;
    Vec3 size;
    Frame frame;
    int count;
    int i;

    if (strength <= 0.0f)
        return;
    count = model->count;
    for (i = 0; i < count; i++) {
        Ring *ring = &model->rings[i];
        Uv *offset = &effect->offsets[i];
        MeshData *data = &D_003B1A14[ring->data];

        size.x = ring->size.x * strength;
        size.y = ring->size.y * strength;
        size.z = ring->size.z;
        Translate(&frame, &effect->frame, &ring->position);
        Scale(&frame, &size);
        DrawMesh(data, ring->state, &frame, offset, &ring->scale, Fade(ring, strength));
    }
}
