/* RAC5 role
 * Symbol: func_089258
 * Name: BuildDefaultMaterialPackets
 * Kind: descriptive
 * Subsystem: Rendering / Upload packets
 * Confidence: high
 * Behavior: Prepares upload packets for the default material in both frame
 *   tables. It first adds up the bytes needed for the fifteen combinations of
 *   four option bits and allocates one block per frame with the file name
 *   ENGINE/draw.cpp. For each combination it appends the material matrix (bit
 *   0), a texture offset and scale vector (bits 1 and 2) and the color as four
 *   floats (bit 3), closes the packet with an end tag, and stores the packet's
 *   start in a table of sixteen pointers. The table address is stored in
 *   D_00252A40 for that frame.
 * Evidence: func_0F03B8 is MEM_malloc and receives the path at D_001C56F8;
 *   func_090C80 appends a 4x3 matrix and func_090BC8 is SYSTEM_BuildUploadVecs
 *   by its boot name. The meaning of register slots 2, 0x14 and 0x15 beyond
 *   this use is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x089258; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x089258 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

typedef struct {
    float f[4];
} Vec4;

typedef struct {
    unsigned int flags_00;
    const void *matrix_04;
    float clamp_08;
    float clamp_0C;
    float clamp_10;
    float clamp_14;
    unsigned char color_18[4];
} Material;

typedef struct {
    char **packets_0000;
    char pad_0004[0x170C - 4];
} Channel;

extern Material D_001C57C0;
extern char D_001C56F8[];
extern Vec4 D_001C5708;
extern Vec4 D_001C5718;
extern Channel D_00252A40[];

extern void *func_0F03B8(int size, int align, char *file, int line);
extern char *func_090C80(char *packet, int slot, const void *matrix, int end);
extern char *func_090BC8(char *packet, int address, Vec4 *value, int count);

static __inline__ char *AddClamp(char *p, Material *src, unsigned int flags)
{
    Vec4 q = D_001C5708;

    if (flags & 2) {
        q.f[2] = src->clamp_08;
        q.f[3] = src->clamp_0C;
        q.f[0] = src->clamp_10;
        q.f[1] = src->clamp_14;
    }
    return func_090BC8(p, 0x14, &q, 1);
}

static __inline__ char *AddColor(char *p, Material *src)
{
    Vec4 q = D_001C5718;

    q.f[0] = src->color_18[0] * 0.00390625f;
    q.f[1] = src->color_18[1] * 0.00390625f;
    q.f[2] = src->color_18[2] * 0.00390625f;
    q.f[3] = src->color_18[3] * 0.00390625f;
    return func_090BC8(p, 0x15, &q, 1);
}

static __inline__ char *AddEnd(char *p)
{
    *(u128 *)p = qpack(0, 0, 0, 0x60000000);
    return p + 0x10;
}

static __inline__ int PacketSize(unsigned int flags)
{
    int size = 4;

    if (flags & 1) {
        size = 0x74;
    }
    if (flags & 6) {
        size += 0x40;
    }
    if (flags & 8) {
        size += 0x40;
    }
    return size;
}

static __inline__ char *BuildPacket(char *p, Material *src, unsigned int flags)
{
    int has_matrix;
    int has_clamp;
    int has_color;

    has_matrix = flags & 1;
    has_clamp = flags & 6;
    has_color = flags & 8;
    if (has_matrix) {
        p = func_090C80(p, 2, src->matrix_04, 0);
    }
    if (has_clamp) {
        p = AddClamp(p, src, flags);
    }
    if (has_color) {
        p = AddColor(p, src);
    }
    return AddEnd(p);
}

void func_089258(void)
{
    char **packets;
    char *packet;
    char *start;
    int size;
    int flags;
    int i;
    unsigned int k;

    size = 0x3C;
    for (flags = 1; flags < 16; flags++) {
        size += PacketSize(flags);
    }
    for (k = 0; k < 2; k++) {
        packets = func_0F03B8(size, 0, D_001C56F8, 0x516);
        packet = (char *)packets + 0x40;
        for (i = 1; i < 16; i++) {
            start = packet;
            packet = BuildPacket(packet, &D_001C57C0, i);
            packets[i - 1] = start;
        }
        D_00252A40[k].packets_0000 = packets;
    }
}
