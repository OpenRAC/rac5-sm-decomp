/*
 * USA LEVEL_01.REL candidate [0x0A1880, 0x0A1964).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 192 / 228 bytes.
 * First differing word at +0x4.
 * Retry after the quadword C aggregate and instruction ordering under
 * matching blocker 16 are qualified for a similar command writer.
 */
typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

union PacketWord {
    Quadword quadword;
    unsigned int lanes[4];
};

extern int D_001F6848[];

Quadword *func_0A1880(Quadword *output, int index, const Quadword *matrix,
                      int end_packet)
{
    int identifier = D_001F6848[index];
    union PacketWord tag = { (Quadword)0x10000005U };
    union PacketWord commands;
    unsigned int i;

    if (identifier < 0)
        return output;

    *output++ = tag.quadword;
    commands.lanes[0] = 0;
    commands.lanes[1] = 0;
    commands.lanes[2] = 0;
    commands.lanes[3] = (unsigned int)identifier | 0x6C040000U;
    *output++ = commands.quadword;
    for (i = 0; i < 4; ++i)
        *output++ = *matrix++;
    if (end_packet) {
        union PacketWord end_tag = { (Quadword)0x60000000U };
        *output++ = end_tag.quadword;
    }
    return output;
}
