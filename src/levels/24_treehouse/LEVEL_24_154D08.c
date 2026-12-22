/* RAC5 role
 * Symbol: func_154D08
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_001D863E is incremented for each handle. func_1548D8 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x154D08; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x154D08 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_001D863C;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_001D863E;
extern Slot D_0035FA38[8];

extern void func_1548D8(void *object);

int func_154D08(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_001D863C == 0) {
        for (i = 0; i < 8; i++) {
            func_1548D8((void *)D_0035FA38[i].id);
            D_0035FA38[i].prio = -1.0f;
            D_0035FA38[i].used = 0;
        }
        D_001D863C = 1;
    }
    best = D_0035FA38;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_0035FA38[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_001D863E.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_1548D8((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_001D863E.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
