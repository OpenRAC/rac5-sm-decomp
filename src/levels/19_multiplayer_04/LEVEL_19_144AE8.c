/* RAC5 role
 * Symbol: func_144AE8
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_001BEAFE is incremented for each handle. func_1446B8 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x144AE8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x144AE8 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_001BEAFC;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_001BEAFE;
extern Slot D_002E4E08[8];

extern void func_1446B8(void *object);

int func_144AE8(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_001BEAFC == 0) {
        for (i = 0; i < 8; i++) {
            func_1446B8((void *)D_002E4E08[i].id);
            D_002E4E08[i].prio = -1.0f;
            D_002E4E08[i].used = 0;
        }
        D_001BEAFC = 1;
    }
    best = D_002E4E08;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_002E4E08[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_001BEAFE.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_1446B8((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_001BEAFE.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
