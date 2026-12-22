/* RAC5 role
 * Symbol: func_175078
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_00220F26 is incremented for each handle. func_174C48 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x175078; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x175078 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_00220F24;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_00220F26;
extern Slot D_003B0198[8];

extern void func_174C48(void *object);

int func_175078(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_00220F24 == 0) {
        for (i = 0; i < 8; i++) {
            func_174C48((void *)D_003B0198[i].id);
            D_003B0198[i].prio = -1.0f;
            D_003B0198[i].used = 0;
        }
        D_00220F24 = 1;
    }
    best = D_003B0198;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_003B0198[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_00220F26.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_174C48((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_00220F26.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
