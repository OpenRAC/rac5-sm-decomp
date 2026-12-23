/* RAC5 role
 * Symbol: func_17D630
 * Name: DrawElectricArcs
 * Kind: descriptive
 * Subsystem: Moby / electric explosion
 * Confidence: medium
 * Behavior: Builds and submits the triangles of an electric explosion for
 *   one frame. Three jagged arcs start at the position of the actor. Each arc
 *   has four points along stored directions that are shaken at random every
 *   frame; around the points it lays a thin white core strip and a wider blue
 *   glow strip, both turned to the view and with texture coordinates that
 *   scroll with the stored angle. The two triangle lists are then drawn with
 *   their own materials.
 * Evidence: It allocates two 24-triangle packets with func_0965A0 and
 *   func_0965E0, fills vertex positions, colors and texture coordinates, and
 *   submits them with func_096630 and func_095A50. The accepted update of the
 *   electric explosion (LEVEL_01:0x16A780, the electricXplo::update callback)
 *   calls it once per frame when the object is in view. The step argument is
 *   not used.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x17D630; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x17D630 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float r, g, b, a;
} Color;

typedef struct {
    float s, t;
    float pad08[2];
    Color color;
    Vec4 pos;
} Vertex;

typedef struct {
    Vertex vertex[3];
} Triangle;

typedef struct {
    char pad00[0x74];
    unsigned short kind;
    char pad76[0xE];
    unsigned short kind84;
    char pad86[0x72];
} Material;

typedef struct {
    unsigned short kind;
    unsigned short pad02;
} KindEntry;

typedef struct {
    Vec3 origin;
    float scale;
    unsigned short count;
    unsigned char flags;
    unsigned char pad13;
    Material *material;
    Vec4 *centers;
    Triangle *triangles;
} Packet;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} View;

typedef struct {
    float lengths[24];
    Vec3 directions[18];
    float life;
    int angle;
    int view;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x1C];
    State *state;
} Actor;

extern Material D_003AD5A8[2];
extern const KindEntry D_002AF2C0[];
extern View D_0022CD40;

extern int rand(void);
extern float sqrtf(float x);
extern View *func_0011D8(void);
extern void func_095A50(View *view, Packet *packet, unsigned char a, unsigned char b, unsigned char c);
extern void *func_0965A0(unsigned int size);
extern Triangle *func_0965E0(int size);
extern void func_096630(Vec4 *centers, Triangle *triangles, int count);

#define COPY_POSITION(out, in)       \
    {                                \
        (out).pos.x = (in).pos.x;    \
        (out).pos.y = (in).pos.y;    \
        (out).pos.z = (in).pos.z;    \
    }

#define SET_POSITION(out, a, sign, b) \
    {                                 \
        (out).pos.x = (a).x sign(b).x; \
        (out).pos.y = (a).y sign(b).y; \
        (out).pos.z = (a).z sign(b).z; \
    }

#define SET_TEXTURE(out, u, v) \
    {                          \
        (out).s = (u);         \
        (out).t = (v);         \
    }

static __inline__ View *CurrentView(void)
{
    return func_0011D8() ? func_0011D8() : &D_0022CD40;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(squared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return range * Random() + low;
}

static __inline__ void Jitter(Vec3 *v, float amount)
{
    v->x += RandomRange(-amount, amount);
    v->y += RandomRange(-amount, amount);
    v->z += RandomRange(-amount, amount);
}

static __inline__ void SetColor(Color *out, unsigned short packed)
{
    out->r = (float)(packed & 0xF) * 16.0f;
    out->g = (float)((packed >> 4) & 0xF) * 16.0f;
    out->b = (float)((packed >> 8) & 0xF) * 16.0f;
    out->a = (float)(packed >> 12) * 8.0f;
}

static __inline__ void SetMaterial(Packet *packet, int material, int kind)
{
    packet->material = &D_003AD5A8[material];
    D_003AD5A8[material].kind84 = D_003AD5A8[material].kind = D_002AF2C0[kind].kind;
}

static __inline__ void Submit(Packet *packet, Vec4 *centers, Triangle *triangles, int count)
{
    packet->origin.x = triangles->vertex[0].pos.x;
    packet->origin.y = triangles->vertex[0].pos.y;
    packet->origin.z = triangles->vertex[0].pos.z;
    packet->count = count;
    packet->scale = 1.0f;
    packet->triangles = triangles;
    packet->centers = centers;
    func_095A50(&D_0022CD40, packet, 0, 0, 0xFF);
}

void func_17D630(Actor *actor, float step)
{
    int coreCount = 24;
    int glowCount = 24;
    View *view;
    Vec3 toView;
    Vec3 side;
    Vec3 offset;
    Vec3 point;
    Vec3 advance;
    Packet *core;
    Vec4 *coreCenters;
    Triangle *coreTriangles;
    Packet *glow;
    Vec4 *glowCenters;
    Triangle *glowTriangles;
    State *state;

    view = CurrentView();
    Subtract(&toView, &view->position, &actor->position);
    state = actor->state;
    Normalize(&toView);
    core = func_0965A0(sizeof(Packet));
    coreCenters = func_0965A0(coreCount * sizeof(Vec4));
    coreTriangles = func_0965E0(coreCount * sizeof(Triangle));
    glow = func_0965A0(sizeof(Packet));
    glowCenters = func_0965A0(glowCount * sizeof(Vec4));
    glowTriangles = func_0965E0(glowCount * sizeof(Triangle));
    if (core != 0 && coreCenters != 0 && coreTriangles != 0 && glow != 0 && glowCenters != 0 && glowTriangles != 0) {
        float turn;
        float near;
        float far;
        int index;
        int glowIndex;
        unsigned int arc;
        unsigned int i;
        unsigned int j;

        turn = (float)state->angle * 0.00048828125f;
        index = 0;
        near = turn;
        if (turn < 0.0f)
            near = turn + 1.0f;
        far = turn + 1.0f;
        if (far < 0.0f)
            far = 1.0f - far;
        for (arc = 0; arc < 3; arc++) {
            Copy(&point, &actor->position);
            for (i = 0; i < 4; i++) {
                glowIndex = index;
                Cross(&side, &toView, &state->directions[arc * 6 + i]);
                Scale(&offset, &side, 0.05f);
                SET_POSITION(coreTriangles[index].vertex[0], point, +, offset);
                SetColor(&coreTriangles[index].vertex[0].color, 0xFFFF);
                SET_TEXTURE(coreTriangles[index].vertex[0], near, 0.0f);
                SET_POSITION(coreTriangles[index].vertex[1], point, -, offset);
                SetColor(&coreTriangles[index].vertex[1].color, 0xFFFF);
                SET_TEXTURE(coreTriangles[index].vertex[1], near, 1.0f);
                index += 2;
                Scale(&offset, &side, 0.1f);
                SET_POSITION(glowTriangles[glowIndex].vertex[0], point, +, offset);
                SetColor(&glowTriangles[glowIndex].vertex[0].color, 0xFF44);
                SET_TEXTURE(glowTriangles[glowIndex].vertex[0], near, 0.0f);
                SET_POSITION(glowTriangles[glowIndex].vertex[1], point, -, offset);
                SetColor(&glowTriangles[glowIndex].vertex[1].color, 0xFF44);
                SET_TEXTURE(glowTriangles[glowIndex].vertex[1], near, 2048.0f);
                state->directions[arc * 6 + i].x += RandomRange(-0.2f, 0.2f);
                state->directions[arc * 6 + i].y += RandomRange(-0.2f, 0.2f);
                state->directions[arc * 6 + i].z += RandomRange(-0.2f, 0.2f);
                Scale(&advance, &state->directions[arc * 6 + i], state->lengths[arc * 6 + i]);
                Add(&point, &point, &advance);
                Jitter(&point, 0.2f);
            }
            index -= 7;
            for (j = 0; j < 3; j++) {
                glowIndex = index;
                COPY_POSITION(coreTriangles[index].vertex[0], coreTriangles[index - 1].vertex[1]);
                SetColor(&coreTriangles[index].vertex[0].color, 0xFFFF);
                SET_TEXTURE(coreTriangles[index].vertex[0], near, 1.0f);
                COPY_POSITION(coreTriangles[index].vertex[1], coreTriangles[index + 1].vertex[0]);
                SetColor(&coreTriangles[index].vertex[1].color, 0xFFFF);
                SET_TEXTURE(coreTriangles[index].vertex[1], far, 0.0f);
                COPY_POSITION(coreTriangles[index].vertex[2], coreTriangles[index + 1].vertex[1]);
                SetColor(&coreTriangles[index].vertex[2].color, 0xFFFF);
                SET_TEXTURE(coreTriangles[index].vertex[2], far, 1.0f);
                index--;
                COPY_POSITION(coreTriangles[index].vertex[2], coreTriangles[index + 1].vertex[1]);
                SetColor(&coreTriangles[index].vertex[2].color, 0xFFFF);
                SET_TEXTURE(coreTriangles[index].vertex[2], far, 0.0f);
                index++;
                COPY_POSITION(glowTriangles[glowIndex].vertex[0], glowTriangles[glowIndex - 1].vertex[1]);
                SetColor(&glowTriangles[glowIndex].vertex[0].color, 0xFF44);
                SET_TEXTURE(glowTriangles[glowIndex].vertex[0], near, 1.0f);
                COPY_POSITION(glowTriangles[glowIndex].vertex[1], glowTriangles[glowIndex + 1].vertex[0]);
                SetColor(&glowTriangles[glowIndex].vertex[1].color, 0xFF44);
                SET_TEXTURE(glowTriangles[glowIndex].vertex[1], far, 0.0f);
                COPY_POSITION(glowTriangles[glowIndex].vertex[2], glowTriangles[glowIndex + 1].vertex[1]);
                SetColor(&glowTriangles[glowIndex].vertex[2].color, 0xFF44);
                SET_TEXTURE(glowTriangles[glowIndex].vertex[2], far, 1.0f);
                glowIndex--;
                COPY_POSITION(glowTriangles[glowIndex].vertex[2], glowTriangles[glowIndex + 1].vertex[1]);
                SetColor(&glowTriangles[glowIndex].vertex[2].color, 0xFF44);
                SET_TEXTURE(glowTriangles[glowIndex].vertex[2], far, 0.0f);
                index += 2;
            }
            glowIndex = index;
            Cross(&side, &toView, &state->directions[arc * 6 + 3]);
            Scale(&offset, &side, 0.05f);
            index--;
            SET_POSITION(coreTriangles[index].vertex[2], point, +, offset);
            SetColor(&coreTriangles[index].vertex[2].color, 0x0FFF);
            SET_TEXTURE(coreTriangles[index].vertex[2], far, 0.0f);
            index++;
            COPY_POSITION(coreTriangles[index].vertex[0], coreTriangles[index - 1].vertex[1]);
            SetColor(&coreTriangles[index].vertex[0].color, 0xFFFF);
            SET_TEXTURE(coreTriangles[index].vertex[0], near, 1.0f);
            COPY_POSITION(coreTriangles[index].vertex[1], coreTriangles[index - 1].vertex[2]);
            SetColor(&coreTriangles[index].vertex[1].color, 0x0FFF);
            SET_TEXTURE(coreTriangles[index].vertex[1], far, 0.0f);
            SET_POSITION(coreTriangles[index].vertex[2], point, -, offset);
            SetColor(&coreTriangles[index].vertex[2].color, 0x0FFF);
            SET_TEXTURE(coreTriangles[index].vertex[2], far, 1.0f);
            Scale(&offset, &side, 0.1f);
            glowIndex--;
            SET_POSITION(glowTriangles[glowIndex].vertex[2], point, +, offset);
            SetColor(&glowTriangles[glowIndex].vertex[2].color, 0x0F44);
            SET_TEXTURE(glowTriangles[glowIndex].vertex[2], far, 0.0f);
            glowIndex++;
            COPY_POSITION(glowTriangles[glowIndex].vertex[0], glowTriangles[glowIndex - 1].vertex[1]);
            SetColor(&glowTriangles[glowIndex].vertex[0].color, 0xFF44);
            SET_TEXTURE(glowTriangles[glowIndex].vertex[0], near, 1.0f);
            COPY_POSITION(glowTriangles[glowIndex].vertex[1], glowTriangles[glowIndex - 1].vertex[2]);
            SetColor(&glowTriangles[glowIndex].vertex[1].color, 0x0F44);
            SET_TEXTURE(glowTriangles[glowIndex].vertex[1], far, 0.0f);
            SET_POSITION(glowTriangles[glowIndex].vertex[2], point, -, offset);
            SetColor(&glowTriangles[glowIndex].vertex[2].color, 0x0F44);
            SET_TEXTURE(glowTriangles[glowIndex].vertex[2], far, 1.0f);
            index++;
        }
        if (coreCenters != 0 && coreTriangles != 0 && core != 0 && glowCenters != 0 && glowTriangles != 0 && glow != 0) {
            func_096630(coreCenters, coreTriangles, coreCount);
            func_096630(glowCenters, glowTriangles, glowCount);
            SetMaterial(core, 0, 0x20);
            SetMaterial(glow, 1, 0x0C);
            Submit(core, coreCenters, coreTriangles, coreCount);
            Submit(glow, glowCenters, glowTriangles, glowCount);
        }
    }
}
