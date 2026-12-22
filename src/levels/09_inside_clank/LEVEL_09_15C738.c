/* RAC5 role
 * Symbol: func_15C738
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_001F11D6 is incremented for each handle. func_15C308 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x15C738; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x15C738 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_001F11D4;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_001F11D6;
extern Slot D_0037D070[8];

extern void func_15C308(void *object);

int func_15C738(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_001F11D4 == 0) {
        for (i = 0; i < 8; i++) {
            func_15C308((void *)D_0037D070[i].id);
            D_0037D070[i].prio = -1.0f;
            D_0037D070[i].used = 0;
        }
        D_001F11D4 = 1;
    }
    best = D_0037D070;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_0037D070[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_001F11D6.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_15C308((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_001F11D6.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
