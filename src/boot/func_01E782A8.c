/* RAC5 role
 * Symbol: func_01E782A8
 * Name: BuildMaterialPackets
 * Kind: descriptive
 * Subsystem: Graphics / Materials
 * Confidence: medium
 * Behavior: Builds the table of fifteen material packets of a draw context
 *   once, one packet for every combination of the matrix, clamp and color
 *   options. It adds up the sizes, allocates one block for the table and the
 *   packets, and closes each packet with an end tag.
 * Evidence: MEM_malloc receives the source file text at D_01F1E7C8.
 *   SYSTEM_BuildMatrixUploadCallList and SYSTEM_BuildUploadVecs write the
 *   packet parts, and D_01F67E50 is the draw context that DRAW_AllocNextMesh
 *   uses. The name is a description; the boot symbols do not have one.
 * Scope: SCUS_976.15, BOOT 0x01E782A8, one placement
 */

/* USA boot 0x01E782A8, 660 bytes. */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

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

struct Matrix43;

typedef struct {
    unsigned int flags;
    const struct Matrix43 *matrix;
    float offset[2];
    float scale[2];
    unsigned char color[4];
} Material;

typedef struct {
    unsigned char opaque_0[0x1708];
    QWdata **packets;
} DrawContext;

typedef char DrawContext_size[sizeof(DrawContext) == 0x170C ? 1 : -1];

extern const Material D_01F1E890;
extern char D_01F1E7C8[];
extern const Vec4 D_01F1E7D8;
extern const Vec4 D_01F1E7E8;
extern DrawContext D_01F67E50[];

extern void *MEM_malloc__FUi12MEMAssetTypePcUi(unsigned int size, int asset_type, char *file, unsigned int line);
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

static __inline__ QWdata *BuildPacket(QWdata *p, const Material *material, unsigned int flags)
{
    int has_matrix = flags & 1;
    int has_clamp = flags & 6;
    int has_color = flags & 8;

    if (has_matrix)
        p = SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b(p, 2, material->matrix, 0);
    if (has_clamp)
        p = AddClamp(p, material, flags);
    if (has_color)
        p = AddColor(p, material);
    return AddEnd(p);
}

void func_01E782A8(void)
{
    QWdata **packets;
    QWdata *packet;
    QWdata *start;
    int size;
    int flags;
    int i;
    unsigned int k;

    size = 0x3C;
    for (flags = 1; flags < 16; flags++)
        size += PacketSize(flags);
    for (k = 0; k < 1; k++) {
        packets = MEM_malloc__FUi12MEMAssetTypePcUi(size, 0, D_01F1E7C8, 0x516);
        packet = (QWdata *)(packets + 16);
        for (i = 1; i < 16; i++) {
            start = packet;
            packet = BuildPacket(packet, &D_01F1E890, i);
            packets[i - 1] = start;
        }
        D_01F67E50[k].packets = packets;
    }
}
