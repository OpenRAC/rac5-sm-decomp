/* RAC5 role
 * Symbol: func_1D9570
 * Name: GetNextRingObject
 * Kind: descriptive
 * Subsystem: Objects / Slot ring
 * Confidence: high
 * Behavior: Scans up to seven slots from the saved cursor. It records each
 *   visited index and advances the cursor with wraparound before it returns
 *   the first object that is not null. It returns null when all seven slots
 *   are empty.
 * Evidence: The loop stores the previous and next cursor bytes before it
 *   tests the result. Three accepted callers use the result as an object
 *   pointer; one of them reads the object's position at 0x30.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D9570; one complete USA placement
 */

/* LEVEL_02.REL:0x1D9570 */
typedef struct {
    void *object;
    char pad_04[12];
} Slot;

typedef struct {
    Slot slots[7];
    unsigned char next;
    unsigned char previous;
} Ring;

typedef struct {
    char pad_00[0x54];
    Ring *ring;
} Group;

void *func_1D9570(Group *group)
{
    Ring *ring = group->ring;
    void *object = 0;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        object = ring->slots[ring->next].object;
        ring->previous = ring->next;
        ring->next++;
        ring->next = ring->next < 7 ? ring->next : 0;
        if (object != 0)
            break;
    }
    return object;
}
