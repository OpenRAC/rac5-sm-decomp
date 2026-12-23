/* RAC5 role
 * Symbol: func_089258
 * Name: BuildDefaultMaterialPackets
 * Kind: descriptive
 * Subsystem: Rendering / Upload packets
 * Confidence: high
 * Behavior: Prepares upload packets for the default material in both frame
 *   tables. It first adds up the bytes needed for the fifteen combinations
 *   of four option bits and allocates one block per frame with the file
 *   name ENGINE/draw.cpp. For each combination it appends the material
 *   matrix (bit 0), a texture offset and scale vector (bits 1 and 2) and
 *   the color as four floats (bit 3), closes the packet with an end tag,
 *   and stores the packet's start in a table of sixteen pointers. The table
 *   address is stored in D_00252A40 for that frame.
 * Evidence: func_0F03B8 is MEM_malloc and receives the path at D_001C56F8;
 *   func_090C80 appends a 4x3 matrix and func_090BC8 is
 *   SYSTEM_BuildUploadVecs by its boot name. The meaning of register slots
 *   2, 0x14 and 0x15 beyond this use is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x089258; 5 USA placements
 */

/* USA LEVEL_16.REL:0x089258, 664 bytes, 5 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 612 bytes; 160 differing words by position, 95 after alignment; first difference
 * +0x0. No matching credit.
 * Remaining difference: the 128-bit end tag (blocker 16), which needs two more saved
 * registers and moves the frame.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_16:0x089258 -- builds, twice, one upload packet for each of the fifteen combinations of default material settings. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Matrix43 Matrix43;

typedef unsigned int Quad __attribute__((mode(TI)));

typedef struct {
    int flags;
    const Matrix43 *matrix;
    float offsetU;
    float offsetV;
    float scaleU;
    float scaleV;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Material;

typedef struct {
    Quad *packets[16];
} PacketTable;

typedef struct {
    PacketTable *defaults;
    char pad04[0x1708];
} Frame;

extern const Material D_001C57C0;
extern char D_001C56F8[];
extern const Vec4 D_001C5708;
extern const Vec4 D_001C5718;
extern Frame D_00252A40[2];

extern void *func_0F03B8(int size, int zero, char *file, int line);
extern Quad *func_090C80(Quad *q, int slot, const Matrix43 *matrix, int ret);
extern Quad *func_090BC8(Quad *q, unsigned int slot, const Vec4 *vecs, unsigned int count);

static inline Quad *EndPacket(Quad *q)
{
    *q = 0x60000000;
    return q + 1;
}

void func_089258(void)
{
    const Material *material;
    unsigned int frame;
    int size = 0x3C;
    int i;

    for (i = 1; i < 16; i++) {
        int bytes = 4;

        if (i & 1)
            bytes = 0x74;
        if (i & 6)
            bytes += 0x40;
        if (i & 8)
            bytes += 0x40;
        size += bytes;
    }
    material = &D_001C57C0;
    for (frame = 0; frame < 2; frame++) {
        PacketTable *table = func_0F03B8(size, 0, D_001C56F8, 0x516);
        Quad *q = (Quad *)(table + 1);

        for (i = 1; i < 16; i++) {
            Quad *start = q;
            Vec4 v;

            if (i & 1)
                q = func_090C80(q, 2, material->matrix, 0);
            if (i & 6) {
                v = D_001C5708;
                if (i & 2) {
                    v.z = material->offsetU;
                    v.w = material->offsetV;
                    v.x = material->scaleU;
                    v.y = material->scaleV;
                }
                q = func_090BC8(q, 0x14, &v, 1);
            }
            if (i & 8) {
                float r = material->r;
                float g = material->g;
                float b = material->b;
                float a = material->a;

                v = D_001C5718;
                v.x = r * 0.00390625f;
                v.y = g * 0.00390625f;
                v.z = b * 0.00390625f;
                v.w = a * 0.00390625f;
                q = func_090BC8(q, 0x15, &v, 1);
            }
            q = EndPacket(q);
            table->packets[i - 1] = start;
        }
        D_00252A40[frame].defaults = table;
    }
}
