/* RAC5 role
 * Symbol: dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata
 * Name: dlib_displist_add_call
 * Kind: recovered
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Adds a call of another packet to a display list. It writes a
 *   call tag with the address of the packet into the open tag, and opens the
 *   next tag at the current position.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. The upper four bits of the tag select the call mode of the DMA
 *   controller.
 * Scope: SCUS_976.15, BOOT 0x01E93E78, one placement
 */

/* USA boot 0x01E93E78, 60 bytes. The 12 bytes from 0x01E93EB4 to the next
 * label are not part of it: the last instruction of a removed function between
 * two zero words.
 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

typedef struct {
    u128 *base;
    u128 *current;
    u128 *tag;
    int field0C;
    int field10;
    unsigned int capacity;
    int most;
    unsigned int least;
    int used;
    u128 *end;
} DLIB_DISPLIST;

void dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(DLIB_DISPLIST *list, u128 *data)
{
    u128 *tag = list->tag;

    *tag = qpack(0, 0, (unsigned int)data, 0x50000000);
    list->tag = list->current;
    list->current++;
}
