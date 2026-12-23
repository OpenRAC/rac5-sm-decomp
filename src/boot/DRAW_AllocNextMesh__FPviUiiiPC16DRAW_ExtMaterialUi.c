/* RAC5 role
 * Symbol: DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi
 * Name: DRAW_AllocNextMesh
 * Kind: recovered
 * Subsystem: Drawing / Mesh records
 * Confidence: high
 * Behavior: Appends one mesh record to a draw context. When the record table
 *   is full it returns 0. Otherwise the record gets its key, depth, kind,
 *   vertex count, vertex address and index. If a material is given, its flags
 *   are copied and an optional packet with matrix, clamp and color parts is
 *   built in the vertex buffer, provided the remaining space suffices; the
 *   record stores its address or 0. It returns 1.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. g_draw_vertTail, g_draw_vertSpace, g_draw_currentMesh and
 *   g_draw_endMesh are retail names. The field names of the record are read
 *   from their use.
 * Scope: SCUS_976.15, BOOT 0x01E78540, one placement
 */

/* USA boot 0x01E78540, 796 bytes. */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

typedef union {
    u128 quad;
    float f[4];
} QWdata;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned int key;
    short depth;
    unsigned char kind;
    unsigned char material_flags;
    short index;
    short count;
    void *vertices;
    QWdata *packet;
} Mesh;

struct Matrix43;

typedef struct {
    unsigned int flags;
    const struct Matrix43 *matrix;
    float offset[2];
    float scale[2];
    unsigned char color[4];
} Material;

typedef struct {
    char pad0[0x28];
    Mesh *meshes;
    char pad2C[0x16E0];
} Context;

extern QWdata *g_draw_vertTail[];
extern int g_draw_vertSpace[];
extern Mesh *g_draw_currentMesh[];
extern Mesh *g_draw_endMesh[];
extern Context D_01F67E50[];
extern const Vec4 D_01F1E7D8;
extern const Vec4 D_01F1E7E8;
extern QWdata *SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b(QWdata *packet, int slot, const struct Matrix43 *matrix, int end);
extern QWdata *SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(QWdata *packet, unsigned int address, const Vec4 *vectors, unsigned int count);

static __inline__ QWdata *AddClamp(QWdata *p, const Material *material, unsigned int flags)
{
    Vec4 vector = D_01F1E7D8;

    if (flags & 2) {
        vector.z = material->offset[0];
        vector.w = material->offset[1];
        vector.x = material->scale[0];
        vector.y = material->scale[1];
    }
    return SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(p, 0x14, &vector, 1);
}

static __inline__ QWdata *AddColor(QWdata *p, const Material *material)
{
    Vec4 vector = D_01F1E7E8;

    vector.x = material->color[0] * 0.00390625f;
    vector.y = material->color[1] * 0.00390625f;
    vector.z = material->color[2] * 0.00390625f;
    vector.w = material->color[3] * 0.00390625f;
    return SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(p, 0x15, &vector, 1);
}

static __inline__ QWdata *AddEnd(QWdata *p)
{
    p->quad = qpack(0, 0, 0, 0x60000000);
    return p + 1;
}

static __inline__ int PacketSize(unsigned int flags)
{
    int size = 4;

    if (flags & 1)
        size = 0x74;
    if (flags & 6)
        size += 0x40;
    if (flags & 8)
        size += 0x40;
    return size;
}

static __inline__ void Commit(int context, QWdata *p)
{
    QWdata *old = g_draw_vertTail[context];

    g_draw_vertTail[context] = p;
    g_draw_vertSpace[context] -= (char *)p - (char *)old;
}

static __inline__ QWdata *BuildPacket(const Material *material, int context)
{
    unsigned int flags = material->flags;
    int size;
    QWdata *start;
    QWdata *p;
    QWdata *end;

    if (flags == 0)
        return 0;
    size = PacketSize(flags);
    if (g_draw_vertSpace[context] < size)
        return 0;
    start = (QWdata *)(((int)g_draw_vertTail[context] + 3) & ~3);
    p = start;
    if (flags & 1)
        p = SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b(start, 2, material->matrix, 0);
    if (flags & 6)
        p = AddClamp(p, material, flags);
    if (flags & 8)
        p = AddColor(p, material);
    end = AddEnd(p);
    Commit(context, end);
    return start;
}

int DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi(void *vertices, int count, unsigned int key, int kind, int depth, const Material *material, unsigned int context)
{
    Mesh *mesh;
    int index;

    if (g_draw_currentMesh[context] >= g_draw_endMesh[context])
        return 0;
    mesh = ++g_draw_currentMesh[context];
    index = mesh - D_01F67E50[context].meshes;
    mesh->key = key;
    mesh->depth = depth >> 8;
    mesh->kind = kind;
    mesh->count = count;
    mesh->vertices = vertices;
    mesh->index = index;
    if (material) {
        mesh->material_flags = material->flags;
        mesh->packet = BuildPacket(material, context);
    } else {
        mesh->material_flags = 0;
        mesh->packet = 0;
    }
    return 1;
}
