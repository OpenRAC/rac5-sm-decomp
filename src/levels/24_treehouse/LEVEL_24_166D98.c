/* RAC5 role
 * Symbol: func_166D98
 * Name: DrawRingMeshes
 * Kind: descriptive
 * Subsystem: Effects / Mesh rings
 * Confidence: high
 * Behavior: Does nothing when the strength of the effect is zero or less.
 *   Otherwise it walks the rings of a model: each ring gets a copy of the
 *   effect frame moved by its offset and scaled by its size, a colour whose
 *   four bytes are multiplied by the strength, and its own texture offset, and
 *   is submitted for every enabled view.
 * Evidence: D_00360B34 holds the vertex buffer and vertex count that a
 *   neighbouring builder fills for the same rings, func_11E6C0 translates a
 *   frame, func_11EBB8 scales it, and func_0918C8 receives the mesh record and
 *   the view index. The effect that owns the rings is not named by this code.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x166D98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x166D98 */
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

extern MeshData D_00360B34[];
extern unsigned int D_001C70F4;
extern int D_002684E8[];
extern int D_002684F0[];
extern int D_002684F8[];

extern void func_11E6C0(float *destination, void *unused, const float *source, float x, float y, float z);
extern void func_11EBB8(int flag, Frame *frame, float x, float y, float z);
extern int func_0918C8(int vertices, int count, int state, int d, int e, Mesh *mesh, unsigned int view);

static inline void Translate(Frame *out, const Frame *in, const Vec3 *offset)
{
    func_11E6C0(&out->right.x, 0, &in->right.x, offset->x, offset->y, offset->z);
}

static inline void Scale(Frame *frame, const Vec3 *size)
{
    func_11EBB8(0, frame, size->x, size->y, size->z);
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
        if (D_001C70F4 & (1 << view)) {
            D_002684E8[view] = 0;
            D_002684F0[view] = 0;
            D_002684F8[view] = -1;
            func_0918C8(vertices, count, state, 0, 0, mesh, view);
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

void func_166D98(Effect *effect, Model *model)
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
        MeshData *data = &D_00360B34[ring->data];

        size.x = ring->size.x * strength;
        size.y = ring->size.y * strength;
        size.z = ring->size.z;
        Translate(&frame, &effect->frame, &ring->position);
        Scale(&frame, &size);
        DrawMesh(data, ring->state, &frame, offset, &ring->scale, Fade(ring, strength));
    }
}
