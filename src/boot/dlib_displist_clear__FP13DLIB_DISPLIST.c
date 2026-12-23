/* RAC5 role
 * Symbol: dlib_displist_clear__FP13DLIB_DISPLIST
 * Name: dlib_displist_clear
 * Kind: recovered
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Empties a display list. It sets the current position back to the
 *   start of the buffer, computes the end from the capacity, writes an end tag
 *   and moves on by one quadword.
 * Evidence: The name comes from the retail symbol. The fields are the ones
 *   that dlib_displist_init sets. The meaning of field0C and field10 is not
 *   known; both are set to 0.
 * Scope: SCUS_976.15, BOOT 0x01E93C88, one placement
 */

/* USA boot 0x01E93C88, 88 bytes. */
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

void dlib_displist_clear__FP13DLIB_DISPLIST(DLIB_DISPLIST *list)
{
    list->current = list->base;
    list->end = list->base + list->capacity;
    list->field0C = 0;
    list->field10 = 0;
    list->tag = list->current;
    {
        u128 *tag = list->current;

        *tag = qpack(0, 0, 0, 0xF0000000);
    }
    list->current++;
}
