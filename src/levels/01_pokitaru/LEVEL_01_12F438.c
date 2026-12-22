/* RAC5 role
 * Symbol: func_12F438
 * Name: DrawAnimationTrail
 * Kind: descriptive
 * Subsystem: Effects / Ribbon trails
 * Confidence: medium
 * Behavior: Draws one frame of a ribbon trail for an animated object. The
 *   animation time is turned into a frame number. While the trail grows, a
 *   table gives the number of segments for each frame and the ribbon is built
 *   as two strips along the outline points. After the last frame both strips
 *   fade out on their own: one within a fixed number of frames, the other
 *   within a random time that is stored for the caller and set to minus one at
 *   the end. The triangles get a material, their centres for sorting and a
 *   draw request for one or two views. A second packet repeats all triangles
 *   with one flat colour, shifted slightly against the view direction and up,
 *   as a shadow or glow.
 * Evidence: func_07CA90 returns the animation time and is multiplied by 30,
 *   func_130FE8 is the builder of a textured strip with a 16-bit colour,
 *   func_08FF60 computes triangle centres and func_08F380 adds a sort batch
 *   per view. func_08FED0 and func_08FF10 are the frame allocators. Which
 *   weapon or attack uses the trail is not established, and neither is the
 *   visual purpose of the second packet.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x12F438; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x12F438 */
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
    Vec4 *points;
    int length;
    unsigned char *segments;
    unsigned int frames;
    unsigned int limit;
    unsigned int first;
    unsigned int fade;
    int lingerMin;
    int lingerMax;
} Trail;

typedef struct {
    short kind;
    short shadowKind;
    short material;
    short shadowMaterial;
    short alpha;
    unsigned short shadowAlpha;
    unsigned short color;
    unsigned short shadowColor;
} Style;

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
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x20];
    Vec3 front;
} View;

extern const Trail D_00218310[];
extern const Style D_00218290[];
extern Material D_003519E0[];
extern const KindEntry D_00297DC0[];
extern View D_00217DC0;

extern int rand(void);
extern float func_07CA90(void *object);
extern unsigned int func_1EB278(float input);
extern void *func_08FED0(unsigned int size);
extern Triangle *func_08FF10(int size);
extern void func_08FF60(Vec4 *centers, Triangle *triangles, int count);
extern void func_130FE8(Triangle *triangles, Vec4 *points, unsigned int segments, unsigned char alpha,
                        float right, float left, unsigned short color);
extern void func_08F380(Matrix *matrix, Packet *packet, unsigned char a, unsigned char b, unsigned char view);
extern unsigned char func_001050(int index);
extern View *func_0011D8(void);

static inline const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline unsigned int ToUnsigned(float value)
{
    return func_1EB278(value);
}

static inline int RandRange(int lo, int hi)
{
    int range = hi - lo;
    int offset = range != 0 ? rand() % range : 0;

    return lo + offset;
}

static inline void Copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void AddTo(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static inline void UnpackColor(Color *out, unsigned short packed)
{
    out->r = (float)(packed & 0xF) * 16.0f;
    out->g = (float)((packed >> 4) & 0xF) * 16.0f;
    out->b = (float)((packed >> 8) & 0xF) * 16.0f;
    out->a = (float)(packed >> 12) * 8.0f;
}

static inline void SetMaterial(Packet *packet, int material, int kind)
{
    Material *entry = &D_003519E0[material];

    packet->material = entry;
    entry->kind84 = entry->kind = D_00297DC0[kind].kind;
}

static inline void Draw(Matrix *matrix, Packet *packet)
{
    func_08F380(matrix, packet, 0, 0, 0);
    if (func_001050(1))
        func_08F380(matrix, packet, 0, 0, 1);
}

static inline View *CurrentView(void)
{
    return func_0011D8() ? func_0011D8() : &D_00217DC0;
}

void func_12F438(short *linger, void *owner, Matrix *matrix, int trailIndex, int styleIndex)
{
    const Trail *trail = &D_00218310[trailIndex];
    unsigned int total = 0;
    float frame = func_07CA90(matrix) * 30.0f;
    unsigned int last = trail->first + trail->frames - 1;
    Packet *packet;
    Vec4 *centers;
    Triangle *triangles;
    unsigned int count;
    int material;

    if (!((float)trail->first < frame))
        return;
    packet = 0;
    centers = 0;
    triangles = 0;
    if (frame < (float)last) {
        unsigned int whole = ToUnsigned(frame);
        unsigned int step = whole - trail->first;
        float part = frame - (float)whole;
        unsigned int segments;
        unsigned int skipped;

        total = ToUnsigned(part * (float)trail->segments[step + 1] + (1.0f - part) * (float)trail->segments[step] + 0.5f);
        segments = *Min(&total, &trail->limit);
        skipped = total - segments;
        count = segments * 4;
        packet = func_08FED0(sizeof(Packet));
        centers = func_08FED0(count * sizeof(Vec4));
        triangles = func_08FF10(count * sizeof(Triangle));
        if (packet != 0 && centers != 0 && triangles != 0) {
            unsigned char alpha = D_00218290[styleIndex].alpha;
            unsigned short color = D_00218290[styleIndex].color;

            func_130FE8(triangles, trail->points + skipped * 2, segments, alpha, 0.0f, 1.0f, color);
            func_130FE8(triangles + segments * 2, trail->points + skipped * 2, segments, alpha, 1.0f, 0.0f, color);
        }
    } else {
        unsigned int inner;
        unsigned int outer;
        unsigned char innerAlpha;
        unsigned char outerAlpha;
        float left;

        if (*linger < 0)
            *linger = RandRange(trail->lingerMin, trail->lingerMax);
        inner = 0;
        outer = 0;
        innerAlpha = 0;
        outerAlpha = 0;
        left = 1.0f - (frame - (float)last) / (float)trail->fade;
        if (left > 0.0f) {
            innerAlpha = (int)(left * (float)D_00218290[styleIndex].alpha + 0.5f);
            inner = ToUnsigned(left * (float)trail->limit + 0.5f);
        }
        left = 1.0f - (frame - (float)last) / (float)*linger;
        if (left > 0.0f) {
            outerAlpha = (int)(left * (float)D_00218290[styleIndex].alpha + 0.5f);
            outer = ToUnsigned(left * (float)trail->limit + 0.5f);
        }
        count = (inner + outer) * 2;
        if (count != 0) {
            packet = func_08FED0(sizeof(Packet));
            centers = func_08FED0(count * sizeof(Vec4));
            triangles = func_08FF10(count * sizeof(Triangle));
            if (packet != 0 && centers != 0 && triangles != 0) {
                if (inner != 0)
                    func_130FE8(triangles, trail->points + trail->length - (inner + 1) * 2, inner, innerAlpha,
                                0.0f, 1.0f, D_00218290[styleIndex].color);
                if (outer != 0)
                    func_130FE8(triangles + inner * 2, trail->points + trail->length - (outer + 1) * 2, outer, outerAlpha,
                                1.0f, 0.0f, D_00218290[styleIndex].color);
            }
        } else {
            *linger = -1;
        }
    }
    if (centers != 0 && triangles != 0 && packet != 0) {
        Packet *shadow;
        Vec4 *shadowCenters;
        Triangle *shadowTriangles;

        func_08FF60(centers, triangles, count);
        material = D_00218290[styleIndex].material;
        SetMaterial(packet, material, D_00218290[styleIndex].kind);
        packet->origin.x = triangles->vertex[0].pos.x;
        packet->origin.y = triangles->vertex[0].pos.y;
        packet->origin.z = triangles->vertex[0].pos.z;
        packet->count = count;
        packet->triangles = triangles;
        packet->centers = centers;
        packet->scale = 1.0f;
        Draw(matrix, packet);
        shadow = func_08FED0(sizeof(Packet));
        shadowCenters = func_08FED0(count * sizeof(Vec4));
        shadowTriangles = func_08FF10(count * sizeof(Triangle));
        if (shadow != 0 && shadowCenters != 0 && shadowTriangles != 0) {
            Vec3 offset;
            unsigned short color;
            unsigned int i;
            unsigned int j;

            Copy3(&shadow->origin, &packet->origin);
            shadow->flags = packet->flags;
            shadow->count = packet->count;
            Scale(&offset, &CurrentView()->front, -0.05f);
            offset.y += 0.025f;
            color = D_00218290[styleIndex].shadowColor | (D_00218290[styleIndex].shadowAlpha << 12);
            for (i = 0; i < count; i++) {
                Copy3((Vec3 *)&shadowCenters[i], (Vec3 *)&centers[i]);
                for (j = 0; j < 3; j++) {
                    UnpackColor(&shadowTriangles[i].vertex[j].color, color);
                    shadowTriangles[i].vertex[j].pos.x = triangles[i].vertex[j].pos.x + offset.x;
                    shadowTriangles[i].vertex[j].pos.y = triangles[i].vertex[j].pos.y + offset.y;
                    shadowTriangles[i].vertex[j].pos.z = triangles[i].vertex[j].pos.z + offset.z;
                    shadowTriangles[i].vertex[j].s = triangles[i].vertex[j].s;
                    shadowTriangles[i].vertex[j].t = triangles[i].vertex[j].t;
                }
            }
            material = D_00218290[styleIndex].shadowMaterial;
            SetMaterial(shadow, material, D_00218290[styleIndex].shadowKind);
            shadow->count = count;
            shadow->triangles = shadowTriangles;
            shadow->centers = shadowCenters;
            Draw(matrix, shadow);
        }
    }
}
