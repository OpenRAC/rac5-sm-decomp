/* RAC5 role
 * Symbol: dlib_displist_init__FP13DLIB_DISPLISTP6QWdataUi
 * Name: dlib_displist_init
 * Kind: recovered
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Gives a display list its buffer and starts it. With a nonzero
 *   size it stores the buffer, its end and its capacity in quadwords, and
 *   resets the highest and lowest fill level. In every case it writes an end
 *   tag at the current position and moves on by one quadword.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. dlib_displist_send_dma updates the same fill levels. The meaning of
 *   field0C and field10 is not known; both are set to 0.
 * Scope: SCUS_976.15, BOOT 0x01E939C0, one placement
 */

/* USA boot 0x01E939C0, 108 bytes. */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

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

void dlib_displist_init__FP13DLIB_DISPLISTP6QWdataUi(DLIB_DISPLIST *list, u128 *data, unsigned int count)
{
    if (count != 0) {
        list->capacity = count;
        list->most = 0;
        list->least = count;
        list->end = data + count;
        list->current = data;
        list->base = data;
    }
    list->field0C = 0;
    list->field10 = 0;
    list->tag = list->current;
    {
        u128 *tag = list->current;

        *tag = qpack(0, 0, 0, 0xF0000000);
    }
    list->current++;
}
