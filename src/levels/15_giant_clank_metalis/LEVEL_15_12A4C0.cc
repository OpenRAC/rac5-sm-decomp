/* RAC5 role
 * Symbol: func_12A4C0
 * Name: DrawGiantClankShield
 * Kind: descriptive
 * Subsystem: Giant Clank / Shield effect
 * Confidence: high
 * Behavior: Draws a shield effect. For every point of the shield it writes a
 *   strip of six vertices that faces the camera, with a texture that scrolls
 *   from point to point, and submits all strips in one draw. Then it draws the
 *   shell mesh in two layers, turned toward the camera, each with its own
 *   texture scale and a transparency from the two strength values of the
 *   effect. It does nothing when the vertex buffer has no room.
 * Evidence: D_001B4648 and D_001B4650 are the write position and the free
 *   space of the vertex buffer, func_07C908 adds a draw command, func_0EB9C8
 *   builds two axes from the direction to the camera D_002F3D98 and
 *   func_0ECE10 scales the matrix. The same function in OpenRAC/rac-sac-decomp
 *   is named GCSSHIELD_Draw and has the same four parameters.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12A4C0, LEVEL_21.REL + 0x12A4C0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12A4C0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float u;
    float v;
} Vec2;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Basis;

typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    unsigned int flags;
    Basis *transform;
    Vec2 offset;
    Vec2 scale;
    unsigned int color;
} DrawSettings;

typedef struct {
    Vec3 *points;
    int count;
    char pad008[0x17C];
    int texture;
    float half_width;
    float height;
    char pad190[4];
    float glow_size;
    char pad198[0x28];
    unsigned int color;
    char pad1C4[0xC];
    int inner_texture;
    Vec2 inner_scale;
    char pad1DC[4];
    int outer_texture;
    Vec2 outer_scale;
} ShieldConfig;

typedef struct {
    ShieldConfig *config;
    char pad04[0xC];
    float step;
    void *mesh;
    int mesh_size;
} ShieldType;

typedef struct {
    char pad00[0x68];
    float scroll;
    Vec2 offset;
    float inner_fade;
    float outer_fade;
    float size;
} ShieldEffect;

typedef struct {
    unsigned char on;
} Flag;

extern "C" {
extern int D_0014B0F4;
extern int D_001650F8[];
extern char *D_001B4648[1];
extern int D_001B4650[1];
extern int D_001B4668[1];
extern int D_001B4670[1];
extern int D_001B4678[1];
extern Basis D_002F3D98;

extern float sqrtf(float x);
extern int func_07C908(void *vertices, int count, int texture, int blend, int mode, const DrawSettings *settings, unsigned int view);
extern void func_0EA938(Vec3 *out, const Basis *basis, const Vec3 *in);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, const Vec3 *forward, const Vec3 *reference, const Vec3 *alternate);
extern void func_0ECE10(int unused, Basis *basis, float x, float y, float z);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SubtractScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x - b->x * s;
    out->y = a->y - b->y * s;
    out->z = a->z - b->z * s;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *v)
{
    float squared = Dot(v, v);
    float length = sqrtf(squared);

    Scale(out, v, 1.0f / length);
}

static __inline__ void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Face(Basis *out, Vec3 *forward, const Basis *camera, const Vec3 *position, float size)
{
    func_0EB9C8(&out->right, &out->up, forward, &camera->up, &camera->right);
    Copy(&out->forward, forward);
    out->position = *position;
    func_0ECE10(0, out, size, size, size);
}

static __inline__ Flag TryNormalize(Vec3 *v)
{
    Flag done;
    float squared = Dot(v, v);

    if (squared < 2.3841858e-07f) {
        done.on = 0;
        return done;
    }
    Scale(v, v, 1.0f / sqrtf(squared));
    done.on = 1;
    return done;
}

static __inline__ void NormalizeOr(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float squared = Dot(v, v);

    if (squared < 2.3841858e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        Scale(out, v, 1.0f / sqrtf(squared));
    }
}

static __inline__ void SetVertex(Vertex *vertex, float u, float v, const Vec3 *position)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 137 of 675 words differ */
        vertex->u = u;
        vertex->v = v;
        vertex->q = 1.0f;
        vertex->red = 127.5f;
        vertex->green = 127.5f;
        vertex->blue = 127.5f;
        vertex->alpha = 127.5f;
        vertex->x = position->x;
        vertex->y = position->y;
        vertex->z = position->z;
        vertex->w = 1.0f;
    } while (0);
}

static __inline__ int IsFull(int count, int group, int size)
{
    int need = count * group;

    return D_001B4650[0] < need * size;
}

static __inline__ void ResetState(unsigned int view)
{
    D_001B4668[view] = 0;
    D_001B4670[view] = 0;
    D_001B4678[view] = -1;
}

static __inline__ void Submit(void *vertices, int count, int texture, const DrawSettings *settings, unsigned int view)
{
    D_001B4668[view] = 0;
    D_001B4670[view] = 0;
    D_001B4678[view] = -1;
    func_07C908(vertices, count, texture, 0, 0, settings, view);
}

static __inline__ void DrawVertices(int count, int texture)
{
    int used = count;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int active = D_0014B0F4 & (1 << i);

        if (active) {
            char *vertices = D_001B4648[i];
            int size;

            ResetState(i);
            size = used * D_001650F8[(texture >> 2) & 15];
            D_001B4648[i] += size;
            D_001B4650[i] -= size;
            func_07C908(vertices, count, texture, 0, 0, 0, i);
        }
    }
}

static __inline__ void DrawMesh(void *vertices, int count, int texture, const DrawSettings *settings)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int active = D_0014B0F4 & (1 << i);

        if (active)
            Submit(vertices, count, texture, settings, i);
    }
}

static __inline__ unsigned int SetAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void DrawShellLayer(const ShieldType *type, int texture, Basis *transform, const Vec2 *offset, const Vec2 *scale, unsigned int color)
{
    DrawSettings settings;
    void *mesh = type->mesh;
    int size = type->mesh_size;

    settings.flags = 15;
    settings.transform = transform;
    settings.offset = *offset;
    settings.scale = *scale;
    settings.color = color;
    DrawMesh(mesh, size, texture, &settings);
}

extern "C" void func_12A4C0(const ShieldEffect *effect, const ShieldType *type, const Basis *basis, const Vec3 *extrusion)
{
    const ShieldConfig *config = type->config;
    Vertex *first;
    Vertex *vertex;
    float length;
    float half_width;
    float height;
    float inverse;
    float scroll;
    float step;
    float size;
    float fade;
    float rest;
    float outer;
    const Basis *camera;
    const Vec3 *point;
    const Vec3 *end;
    int count;

    if (IsFull(config->count, 6, sizeof(Vertex)))
        return;
    first = (Vertex *)D_001B4648[0];
    vertex = first;
    length = Length(&basis->forward);
    half_width = config->half_width * length;
    height = config->height * length;
    scroll = effect->scroll;
    camera = &D_002F3D98;
    step = type->step;
    inverse = 1.0f / length;
    point = config->points;
    end = point + config->count;
    for (; point != end; point++) {
        Vec3 offset;
        Vec3 extruded;
        Vec3 normal;
        Vec3 center;
        Vec3 view;
        Vec3 side;
        Vec3 left;
        Vec3 right;
        Vec3 top;
        float rise;
        float low;
        float high;

        func_0EA938(&offset, basis, point);
        func_0EA938(&extruded, basis, extrusion);
        Normalize(&normal, &offset);
        Add(&center, &basis->position, &offset);
        Subtract(&view, &camera->position, &center);
        Cross(&side, &normal, &view);
        if (!TryNormalize(&side).on)
            continue;
        SubtractScaled(&left, &center, &side, half_width);
        AddScaled(&right, &center, &side, half_width);
        rise = height + __builtin_fabsf(Dot(&extruded, &normal)) * inverse;
        AddScaled(&top, &center, &normal, rise);
        low = scroll + 0.0f;
        high = scroll + 1.0f;
        SetVertex(&vertex[0], low, 0.1f, &left);
        SetVertex(&vertex[1], low, 0.1f, &left);
        SetVertex(&vertex[2], low, 1.0f, &center);
        SetVertex(&vertex[3], high, 0.1f, &top);
        SetVertex(&vertex[4], low, 0.1f, &right);
        SetVertex(&vertex[5], low, 0.1f, &right);
        vertex += 6;
        scroll += step;
    }
    count = vertex - first;
    DrawVertices(count, config->texture);
    size = effect->size * config->glow_size * Length(&basis->forward);
    fade = effect->inner_fade;
    outer = effect->outer_fade;
    rest = fade > 0.0f ? 1.0f - fade : 0.0f;
    {
        Vec3 view;
        Vec3 forward;
        Basis transform;
        int inner_alpha;
        int outer_alpha;
        unsigned int color;
        const Basis *camera = &D_002F3D98;

        Subtract(&view, &basis->position, &camera->position);
        NormalizeOr(&forward, &view, &camera->forward);
        Negate(&forward);
        Face(&transform, &forward, camera, &basis->position, size);
        inner_alpha = (int)(fade * 255.9f);
        outer_alpha = (int)(((1.0f - rest) * outer + rest) * 255.9f);
        color = config->color;
        if (inner_alpha > 0)
            DrawShellLayer(type, config->inner_texture, &transform, &effect->offset, &config->inner_scale, SetAlpha(color, inner_alpha));
        if (outer_alpha > 0)
            DrawShellLayer(type, config->outer_texture, &transform, &effect->offset, &config->outer_scale, SetAlpha(color, outer_alpha));
    }
}
