/* RAC5 role
 * Symbol: func_15E510
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_001F67B6 is incremented for each handle. func_15E0E0 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x15E510; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x15E510 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_001F67B4;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_001F67B6;
extern Slot D_00381788[8];

extern void func_15E0E0(void *object);

int func_15E510(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_001F67B4 == 0) {
        for (i = 0; i < 8; i++) {
            func_15E0E0((void *)D_00381788[i].id);
            D_00381788[i].prio = -1.0f;
            D_00381788[i].used = 0;
        }
        D_001F67B4 = 1;
    }
    best = D_00381788;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_00381788[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_001F67B6.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_15E0E0((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_001F67B6.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
