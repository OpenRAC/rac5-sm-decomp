/* RAC5 role
 * Symbol: func_0346E8
 * Name: BuildStreamPacket
 * Kind: descriptive
 * Subsystem: Graphics / Dynamic models
 * Confidence: medium
 * Behavior: Reads the command words of one stream until the end command
 *   0xFE. For each run of chunk commands (type 1) it writes one call tag,
 *   one data reference with the address and size of every chunk, and an end
 *   tag, and stores the number of chunks of the run beside the tags.
 * Evidence: The upper byte of each stream word selects the command, the
 *   lower three bytes are an offset from the base pointer to a record with
 *   an address and a size. The tags carry the kinds 0x50000000, 0x30000000
 *   and 0x60000000 of a DMA chain. Command 0x12 is skipped; what it means
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0346E8; 20 USA placements
 */

/* USA LEVEL_01.REL:0x0346E8, 404 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 316 bytes; 100 differing words by position, 87 after alignment; first difference
 * +0x0. No matching credit.
 * Remaining difference: the 128-bit packing helper: retail builds each quadword with dsll32
 * and or on registers that hold zero, which every compiler folds or refuses (blocker 16).
 * Types, callers and control flow are settled.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01.REL:0x0346E8 -- builds a list of call tags and the packet of data references for one stream of a dynamic model. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 *tags;
    u16 *counts;
} Packet;

typedef struct {
    char pad00[8];
    u32 address;
    u32 size;
} Chunk;

typedef union {
    u128 quad;
    u32 word[4];
} Tag;

static inline u128 Make(u32 w0, u32 w1, u32 w2, u32 w3)
{
    u128 r;
    u64 value = w3;

    value = (value << 32) | w2;
    value = (value << 32) | w1;
    value = (value << 32) | w0;
    r = value;
    return r;
}

void func_0346E8(Packet *packet, u128 *tags, u128 *data, int *count, char *base, u32 *stream)
{
    int i = 0;
    u32 word;
    u32 op;

    packet->tags = tags;
    packet->counts = (u16 *)(tags + *count);
    word = *stream++;
    op = word & 0xFF000000;
    while (op != 0xFE000000) {
        switch (op) {
        case 0x01000000: {
            int n = 1;
            int j = i;
            Tag tag;

            tag.quad = Make(0x50000000, (u32)data, 0, 0);
            packet->tags[i] = tag.quad;
            i++;
            for (;;) {
                Chunk *chunk = (Chunk *)(base + (word & 0xFFFFFF));

                *data++ = Make((chunk->address >> 4) | 0x30000000, chunk->size, 0, 0);
                word = *stream;
                if ((word & 0xFF000000) != 0x01000000)
                    break;
                stream++;
                n++;
            }
            *data++ = Make(0x60000000, 0, 0, 0);
            packet->counts[j] = n;
            break;
        }
        case 0x12000000:
            break;
        }
        word = *stream++;
        op = word & 0xFF000000;
    }
}
