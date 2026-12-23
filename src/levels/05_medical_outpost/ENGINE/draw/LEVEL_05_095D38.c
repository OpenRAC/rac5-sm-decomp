/* RAC5 role
 * Symbol: func_095D38
 * Name: BuildMaterialPackets
 * Kind: descriptive
 * Subsystem: Graphics / Materials
 * Confidence: medium
 * Behavior: Builds a table of fifteen material packets once, one packet for
 *   every combination of the matrix, clamp and color options, each closed with
 *   an end tag.
 * Evidence: The loops walk over the option values. func_09FFE0 and
 *   func_09FF28 are the copies of the boot functions
 *   SYSTEM_BuildMatrixUploadCallList and SYSTEM_BuildUploadVecs in this
 *   module. The boot has a copy of this function at 0x01E782A8, without a
 *   name.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x095D38; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x095D38 */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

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

extern Material D_001FF990;
extern char D_001FF8C8[];
extern Vec4 D_001FF8D8;
extern Vec4 D_001FF8E8;
extern Channel D_002884C0[];

extern void *func_10BBE0(int size, int align, char *file, int line);
extern char *func_09FFE0(char *packet, int slot, const void *matrix, int end);
extern char *func_09FF28(char *packet, int address, Vec4 *value, int count);

static __inline__ char *AddClamp(char *p, Material *src, unsigned int flags)
{
    Vec4 q = D_001FF8D8;

    if (flags & 2) {
        q.f[2] = src->clamp_08;
        q.f[3] = src->clamp_0C;
        q.f[0] = src->clamp_10;
        q.f[1] = src->clamp_14;
    }
    return func_09FF28(p, 0x14, &q, 1);
}

static __inline__ char *AddColor(char *p, Material *src)
{
    Vec4 q = D_001FF8E8;

    q.f[0] = src->color_18[0] * 0.00390625f;
    q.f[1] = src->color_18[1] * 0.00390625f;
    q.f[2] = src->color_18[2] * 0.00390625f;
    q.f[3] = src->color_18[3] * 0.00390625f;
    return func_09FF28(p, 0x15, &q, 1);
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
        p = func_09FFE0(p, 2, src->matrix_04, 0);
    }
    if (has_clamp) {
        p = AddClamp(p, src, flags);
    }
    if (has_color) {
        p = AddColor(p, src);
    }
    return AddEnd(p);
}

void func_095D38(void)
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
    for (k = 0; k < 1; k++) {
        packets = func_10BBE0(size, 0, D_001FF8C8, 0x516);
        packet = (char *)packets + 0x40;
        for (i = 1; i < 16; i++) {
            start = packet;
            packet = BuildPacket(packet, &D_001FF990, i);
            packets[i - 1] = start;
        }
        D_002884C0[k].packets_0000 = packets;
    }
}
