/* RAC5 role
 * Symbol: func_0986D8
 * Name: BuildMaterialPackets
 * Kind: descriptive
 * Subsystem: Graphics / Materials
 * Confidence: medium
 * Behavior: Builds a table of fifteen material packets once, one packet for
 *   every combination of the texture, clamp and color options, each closed
 *   with an end tag.
 * Evidence: The loops walk over the option values and write one register
 *   list per combination. The exact meaning of each option is read from the
 *   register addresses only.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0986D8; 15 USA placements
 */

/* USA LEVEL_01.REL:0x0986D8, 660 bytes, 15 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 616 bytes; 143 differing words by position, 86 after alignment; first difference
 * +0x0. No matching credit.
 * Remaining difference: the 128-bit end tag (blocker 16).
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01:0x0986D8 -- builds the table of fifteen material packets, one for every combination of the texture, clamp and colour options. */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    float f[4];
} Vec4;

typedef struct {
    unsigned int flags_00;
    int texture_04;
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

extern Material D_00210A90;
extern char D_002109C8[];
extern Vec4 D_002109D8;
extern Vec4 D_002109E8;
extern Channel D_0029C600[];

extern void *func_10F7A0(int size, int align, char *file, int line);
extern char *func_0A1A20(char *packet, int a1, int texture, int a3);
extern char *func_0A1968(char *packet, int address, Vec4 *value, int count);

static __inline__ char *AddClamp(char *p, Material *src, unsigned int flags)
{
    Vec4 q = D_002109D8;

    if (flags & 2) {
        q.f[2] = src->clamp_08;
        q.f[3] = src->clamp_0C;
        q.f[0] = src->clamp_10;
        q.f[1] = src->clamp_14;
    }
    return func_0A1968(p, 0x14, &q, 1);
}

static __inline__ char *AddColor(char *p, Material *src)
{
    Vec4 q = D_002109E8;

    q.f[0] = src->color_18[0] * 0.00390625f;
    q.f[1] = src->color_18[1] * 0.00390625f;
    q.f[2] = src->color_18[2] * 0.00390625f;
    q.f[3] = src->color_18[3] * 0.00390625f;
    return func_0A1968(p, 0x15, &q, 1);
}

static __inline__ char *AddEnd(char *p)
{
    u128 tag = 0x60000000;

    *(u128 *)p = tag;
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
    int has_texture;
    int has_clamp;
    int has_color;

    has_texture = flags & 1;
    has_clamp = flags & 6;
    has_color = flags & 8;
    if (has_texture) {
        p = func_0A1A20(p, 2, src->texture_04, 0);
    }
    if (has_clamp) {
        p = AddClamp(p, src, flags);
    }
    if (has_color) {
        p = AddColor(p, src);
    }
    return AddEnd(p);
}

void func_0986D8(void)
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
        packets = func_10F7A0(size, 0, D_002109C8, 0x516);
        packet = (char *)packets + 0x40;
        for (i = 1; i < 16; i++) {
            start = packet;
            packet = BuildPacket(packet, &D_00210A90, i);
            packets[i - 1] = start;
        }
        D_0029C600[k].packets_0000 = packets;
    }
}
