/* RAC5 role
 * Symbol: func_0346E8
 * Name: BuildModelPackets
 * Kind: descriptive
 * Subsystem: Lightweight models / Instance setup
 * Confidence: high
 * Behavior: Builds the display-list packets of one command stream of a
 *   lightweight model. It stores the start of the tag table and of the count
 *   table in the packet record, then reads the stream up to the end command
 *   0xFE. For each run of draw commands it adds one call tag that points to
 *   the packet data, writes one reference tag per draw command with the
 *   address and size found in the resource, closes the run with a return tag
 *   and stores the number of tags of the run.
 * Evidence: LEVEL_01:0x0340B8 calls it after it has allocated the block for
 *   the tags and the data and measured the stream. The tag words 0x50000000,
 *   0x30000000 and 0x60000000 are the CALL, REF and RET tags of the DMA
 *   controller. LEVEL_08:0x03A3A8 reads the same tag and count tables when it
 *   draws.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0346E8, LEVEL_02.REL + 0x039130,
 *   LEVEL_03.REL + 0x032928 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0346E8 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

typedef unsigned short u16;
typedef unsigned int u32;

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
            int n;
            Tag tag;
            Chunk *chunk;

            tag.quad = qpack(0, 0, (u32)data, 0x50000000);
            packet->tags[i] = tag.quad;
            n = 1;
            for (;;) {
                chunk = (Chunk *)(base + (word & 0xFFFFFF));
                *data++ = qpack(0, 0, chunk->size, (chunk->address >> 4) | 0x30000000);
                word = *stream;
                if ((word & 0xFF000000) != 0x01000000) {
                    *data++ = qpack(0, 0, 0, 0x60000000);
                    break;
                }
                stream++;
                n++;
            }
            packet->counts[i] = n;
            i++;
            break;
        }
        case 0x12000000:
        case 0x1D000000:
            break;
        }
        word = *stream++;
        op = word & 0xFF000000;
    }
}
