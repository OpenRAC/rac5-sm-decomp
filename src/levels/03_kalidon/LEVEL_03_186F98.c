/* RAC5 role
 * Symbol: func_186F98
 * Name: DrawMeshInstances
 * Kind: descriptive
 * Subsystem: Effects / Mesh instances
 * Confidence: high
 * Behavior: Walks the instance groups of an effect. For each instance it
 *   computes a size from the base size and the stretch of the style times the
 *   factor of the instance, skips the instance when a sphere of that size lies
 *   outside one of five view planes, and otherwise submits the mesh with the
 *   scaled frame, the texture offset of the instance and a colour whose four
 *   bytes are multiplied by the factor.
 * Evidence: func_127130 scales a frame by three factors, D_0020E7C0 holds
 *   the view planes tested in the loop, and func_0986F8 receives the mesh
 *   record for every enabled view. The effect that owns the instances is not
 *   named by this code.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x186F98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x186F98 */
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
    float x;
    float y;
    float z;
    float w;
} Plane;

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
    float factor;
    int unk_04;
    Uv offset;
    Frame frame;
} Instance;

typedef struct Group {
    struct Group *next;
    char pad_04[8];
    Instance *instances;
    int count;
} Group;

typedef struct {
    char pad_00[0x14];
    Vec3 size;
    unsigned int color;
    Uv scale;
    char pad_2C[4];
    Vec3 stretch;
} Style;

typedef struct {
    char pad_00[8];
    Group *groups;
    char pad_0C[0x10];
    Style *style;
    int state;
    int vertices;
    int count;
} Effect;

typedef struct {
    char pad_00[0x60];
    Plane planes[5];
} View;

typedef struct {
    unsigned char on;
} Flag;

extern View *D_0020E7C0;
extern unsigned int D_0020EAF4;
extern int D_002B74A8[];
extern int D_002B74B0[];
extern int D_002B74B8[];

extern float sqrtf(float x);
extern void func_127130(Frame *out, void *unused, const Frame *in, float x, float y, float z);
extern int func_0986F8(int vertices, int count, int state, int d, int e, Mesh *mesh, unsigned int view);

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline unsigned char IsVisible(const View *view, const Vec3 *center, float radius)
{
    float x = center->x;
    float y = center->y;
    float z = center->z;
    const Plane *plane = view->planes;
    const Plane *end = plane + 5;

    do {
        if (x * plane->x + y * plane->y + z * plane->z + plane->w < -radius)
            return 0;
        plane++;
    } while (plane != end);
    return 1;
}

static inline void Scale(Frame *out, const Frame *in, const Vec3 *size)
{
    func_127130(out, 0, in, size->x, size->y, size->z);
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

static inline void DrawMesh(int vertices, int count, int state, Frame *frame, const Uv *offset, const Uv *scale, unsigned int color)
{
    Mesh mesh;

    mesh.kind = 0xF;
    mesh.frame = frame;
    mesh.offset = *offset;
    mesh.scale = *scale;
    mesh.color = color;
    Submit(vertices, count, state, &mesh);
}

void func_186F98(Effect *effect)
{
    Style *style = effect->style;
    int vertices = effect->vertices;
    int count = effect->count;
    int state = effect->state;
    float r = style->color & 0xFF;
    float g = (style->color >> 8) & 0xFF;
    float b = (style->color >> 16) & 0xFF;
    float a = (style->color >> 24) & 0xFF;
    Group *group;

    for (group = effect->groups; group != 0; group = group->next) {
        Instance *instance = group->instances;
        Instance *end = instance + group->count;

        for (; instance != end; instance++) {
            float factor = instance->factor;
            Vec3 size;
            Frame frame;

            AddScaled(&size, &style->size, &style->stretch, factor);
            if (IsVisible(D_0020E7C0, &instance->frame.position, Length(&size))) {
                Scale(&frame, &instance->frame, &size);
                DrawMesh(vertices, count, state, &frame, &instance->offset, &style->scale, ((int)(a * factor) << 24) | ((int)(b * factor) << 16) | ((int)(g * factor) << 8) | (int)(r * factor));
            }
        }
    }
}
