/* RAC5 role
 * Symbol: dlib_displist_send_dma__FP13DLIB_DISPLISTi
 * Name: dlib_displist_send_dma
 * Kind: recovered
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Closes a display list with an end tag and sends it. It updates
 *   the highest, the lowest and the last fill level, writes back the data
 *   cache, waits for the writes to finish, and starts a chain transfer on
 *   channel 1 (vector unit 1) or channel 2 (graphics interface). Other channel
 *   numbers send nothing.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. The register addresses are the public ones of the two DMA channels.
 *   Only the direction, mode and start bits of the control word and three zero
 *   fields are set; the unused bits stay undefined.
 * Scope: SCUS_976.15, BOOT 0x01E93B08, one placement
 */

/* USA boot 0x01E93B08, 380 bytes. */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

typedef struct {
    u128 *base;
    u128 *current;
    u128 *tag;
    int field0C;
    int field10;
    unsigned int capacity;
    int most;
    int least;
    int used;
    u128 *end;
} DLIB_DISPLIST;

typedef union {
    struct {
        unsigned int direction : 1;
        unsigned int unused1 : 1;
        unsigned int mode : 2;
        unsigned int stack : 2;
        unsigned int transfer_tag : 1;
        unsigned int tag_interrupt : 1;
        unsigned int start : 1;
        unsigned int unused9 : 7;
        unsigned int tag : 16;
    } bits;
    unsigned int word;
} DmaControl;

#define DMA_REGISTER(address) (*(volatile unsigned int *)(address))
#define VIF1_CONTROL DMA_REGISTER(0x10009000)
#define VIF1_COUNT DMA_REGISTER(0x10009020)
#define VIF1_TAG DMA_REGISTER(0x10009030)
#define GIF_CONTROL DMA_REGISTER(0x1000A000)
#define GIF_COUNT DMA_REGISTER(0x1000A020)
#define GIF_TAG DMA_REGISTER(0x1000A030)
#define DMA_STATUS DMA_REGISTER(0x1000E010)

extern void FlushCache(int operation);

/* Sets every field but the three unused ones, which stay as the caller's word had them. */
static inline void SetChainStart(DmaControl *control)
{
    control->bits.direction = 1;
    control->bits.mode = 1;
    control->bits.stack = 0;
    control->bits.transfer_tag = 0;
    control->bits.tag_interrupt = 0;
    control->bits.start = 1;
}

void dlib_displist_send_dma__FP13DLIB_DISPLISTi(DLIB_DISPLIST *list, int channel)
{
    DmaControl control;
    unsigned int value;
    int used;

    {
        u128 *tag = list->tag;

        *tag = qpack(0, 0, 0, 0xF0000000);
    }
    list->current++;
    used = list->current - list->base;
    if (used > list->most)
        list->most = used;
    used = list->current - list->base;
    if (used < list->least)
        list->least = used;
    list->used = list->current - list->base;
    SetChainStart(&control);
    value = control.word;
    FlushCache(0);
    CpuSync();
    if (channel == 1) {
        VIF1_COUNT = 0;
        VIF1_TAG = (unsigned int)list->base & 0x0FFFFFFF;
        DMA_STATUS = channel;
        VIF1_CONTROL = value;
    } else if (channel == 2) {
        GIF_COUNT = 0;
        GIF_TAG = (unsigned int)list->base & 0x0FFFFFFF;
        DMA_STATUS = channel;
        GIF_CONTROL = value;
    }
}
