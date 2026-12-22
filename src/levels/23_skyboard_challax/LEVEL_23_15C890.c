/* RAC5 role
 * Symbol: func_15C890
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_001DAE4E is incremented for each handle. func_15C460 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x15C890; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x15C890 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_001DAE4C;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_001DAE4E;
extern Slot D_00363F98[8];

extern void func_15C460(void *object);

int func_15C890(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_001DAE4C == 0) {
        for (i = 0; i < 8; i++) {
            func_15C460((void *)D_00363F98[i].id);
            D_00363F98[i].prio = -1.0f;
            D_00363F98[i].used = 0;
        }
        D_001DAE4C = 1;
    }
    best = D_00363F98;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_00363F98[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_001DAE4E.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_15C460((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_001DAE4E.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
