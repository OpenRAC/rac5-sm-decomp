/* USA LEVEL_01.REL:0x0355E8, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 396/416 bytes, 103 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/20 placements.
 * Reopen: Recover the original bitfield-store layout and index arithmetic, then review the quadword save route and the packet-pool binding per module.
 * No matching credit.
 */
typedef struct {
    unsigned char pad00[2];
    unsigned char material;
    unsigned char pad03;
    unsigned int field04;
    unsigned int field08;
} ModelInput;

typedef struct {
    unsigned int header;
    unsigned int field04;
    unsigned int field08;
    unsigned int field0c;
    unsigned int field10;
    void *material;
} ModelPacket;

typedef struct {
    unsigned char pad00[0x84];
    unsigned short index;
    unsigned char pad86[0x72];
} Material;

extern unsigned char D_002330F8[];

void func_0355E8(int bank, const ModelInput *input, int count, unsigned int field04,
                 unsigned int field08, unsigned int group, Material *materials,
                 unsigned int type, int unused)
{
    ModelPacket *base = (ModelPacket *)(D_002330F8 + bank * 0xc00);
    int *used = (int *)(D_002330F8 + 0x1a00) + bank;
    ModelPacket *packet = base + *used;
    int available = 128 - *used;
    int remaining = count;

    (void)unused;
    if (remaining > available) {
        remaining = available;
        if (remaining == 0)
            return;
    }

    do {
        Material *material = &materials[input->material];
        unsigned int header = packet->header;

        header = (header & ~0x1fffU) | ((packet - base) & 0x1fff);
        header = (header & ~0x3e000U) | ((group & 0x1f) << 13);
        header = (header & ~0x7fe00000U) | ((material->index & 0x3ffU) << 21);
        header = (header & ~0x1c0000U) | ((type & 7) << 18);
        packet->material = material;
        packet->field0c = input->field08;
        packet->field04 = field04;
        packet->field08 = field08;
        packet->header = header & 0x7fffffffU;
        packet->field10 = input->field04;
        ++packet;
        ++input;
    } while (--remaining != 0);

    *used = packet - base;
}
