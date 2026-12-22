/* RAC5 role
 * Symbol: func_17F458
 * Name: SetupEyeBeamAssets
 * Kind: inferred
 * Subsystem: Lvl05Eye / Level setup
 * Confidence: medium
 * Behavior: Level setup of the eye class. It creates one resource and stores
 *   its handle, writes an image number into the high bits of five texture
 *   handles, prepares the model block at D_00382FA0, fills a strip of 30
 *   colored vertices that widens from a point along two seven entry tables of
 *   colors and offsets, and stores the result of two lookups by signature.
 * Evidence: The class callback table names the slot level_setup. The strip
 *   at D_003829F8 is the model that LEVEL_05:0x17E888 draws as a beam,
 *   D_002109A8 gives the vertex colors and D_002109C8 the profile. func_1259E0
 *   is the lookup of a sound by its signature. The meaning of the image
 *   numbers in D_00283C80 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17F458; one complete USA placement
 */

/* LEVEL_05.REL:0x17F458 */
typedef unsigned int u32;

typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad00[0x10];
    Vec4 color;
    Vec4 position;
} Vertex;

extern u32 D_001F76EC;
extern u32 D_001F76F0;
extern u32 D_001F76F4;
extern u32 D_001F76F8;
extern u32 D_001F76FC;
extern void *D_001F76C0;
extern void *D_001F76C4;
extern const u32 D_002109A8[];
extern const float D_002109C8[];
extern u32 D_00283C80[];
extern int D_003829F0;
extern Vertex D_003829F8[];
extern char D_00382FA0[];

extern int func_0E9220(u32, u32, u32, u32, u32, u32, u32);
extern void func_09AA18(void *, int, int, u32, u32, float, float);
extern void *func_1259E0(u32);

static inline u32 WithImage(u32 texture, u32 image)
{
    return (texture & 0xF800FFFF) | (image << 16);
}

static inline void SetColor(Vec4 *out, u32 color)
{
    out->x = (color & 0xFF) * 0.5f;
    out->y = ((color & 0xFF00) >> 8) * 0.5f;
    out->z = ((color & 0xFF0000) >> 16) * 0.5f;
    out->w = ((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void SetPoint(Vertex *out, float x, float y, float z)
{
    out->position.x = x;
    out->position.y = y;
    out->position.z = z;
    out->position.w = 1.0f;
}

static inline void SetPosition(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

void func_17F458(void)
{
    float right_x = 1.0f;
    float right_y;
    float right_z;
    float up_x;
    float up_y;
    float up_z;
    float width;
    float length;
    Vertex *vertices;
    Vertex *out;
    u32 i;

    D_003829F0 = func_0E9220(16, D_00283C80[26], 0, 0, 0, 0, 1);
    D_001F76EC = WithImage(D_001F76EC, D_00283C80[13]);
    D_001F76F0 = WithImage(D_001F76F0, D_00283C80[7]);
    D_001F76F4 = WithImage(D_001F76F4, D_00283C80[26]);
    D_001F76F8 = WithImage(D_001F76F8, D_00283C80[152]);
    D_001F76FC = WithImage(D_001F76FC, D_00283C80[7]);
    func_09AA18(D_00382FA0, 34, 16, 0xFF0000AA, 0xFF, 0.2f, 1.0f);

    vertices = D_003829F8;
    right_y = 0.0f;
    right_z = 0.0f;
    up_x = 0.0f;
    up_y = 0.0f;
    up_z = 1.0f;
    length = 15.0f;
    width = 1.5f;
    SetColor(&vertices[0].color, 0xFFFFFFFF);
    SetPosition(&vertices[0].position, 0.0f, 0.0f, 0.0f);
    vertices[1].color = vertices[0].color;
    vertices[1].position = vertices[0].position;
    out = &vertices[2];
    for (i = 0; i < 7; i++) {
        float side = width * D_002109C8[i];
        float along = length * D_002109C8[i];
        float left = -side;
        float x = up_x * along;
        float y = up_y * along;
        float z = up_z * along;

        SetColor(&out->color, D_002109A8[i]);
        SetPoint(out, x + right_x * left, y + right_y * left, z + right_z * left);
        out++;
        out->color = vertices[i * 4].color;
        out->position = vertices[i * 4].position;
        out++;
        SetColor(&out->color, D_002109A8[i]);
        SetPoint(out, x + right_x * side, y + right_y * side, z + right_z * side);
        out++;
        out->color = vertices[i * 4 + 2].color;
        out->position = vertices[i * 4 + 2].position;
        out++;
    }
    D_001F76C0 = func_1259E0(0x8C55B7E7);
    D_001F76C4 = func_1259E0(0xEC58D808);
}
