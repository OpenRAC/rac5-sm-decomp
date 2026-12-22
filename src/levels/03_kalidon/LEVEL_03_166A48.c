/* RAC5 role
 * Symbol: func_166A48
 * Name: AcquirePrioritySlot
 * Kind: descriptive
 * Subsystem: Slot table / Priority allocation
 * Confidence: high
 * Behavior: Clears the eight-slot table on first use. Takes the first free
 *   slot, or replaces the lowest-priority slot when the requested priority is
 *   higher. Returns a handle with a new serial above the low byte and the slot
 *   index in the low byte, or 0 when refused.
 * Evidence: D_0021FDAE is incremented for each handle. func_166618 receives
 *   the old handle before a slot is replaced. The resource behind a slot is
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x166A48; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x166A48 */
typedef struct {
    int id;
    char pad_04[0x60];
    float prio;
    int used;
} Slot;

extern unsigned char D_0021FDAC;
typedef struct {
    unsigned short n;
} Counter;

extern Counter D_0021FDAE;
extern Slot D_003B0820[8];

extern void func_166618(void *object);

int func_166A48(float prio)
{
    Slot *s;
    Slot *best;
    int best_i;
    unsigned int i;
    int id;

    if (D_0021FDAC == 0) {
        for (i = 0; i < 8; i++) {
            func_166618((void *)D_003B0820[i].id);
            D_003B0820[i].prio = -1.0f;
            D_003B0820[i].used = 0;
        }
        D_0021FDAC = 1;
    }
    best = D_003B0820;
    best_i = 0;
    for (i = 0; i < 8; i++) {
        s = &D_003B0820[i];
        if (s->used == 0) {
            s->used = 1;
            s->prio = prio;
            id = (++D_0021FDAE.n << 8) | i;
            s->id = id;
            return id;
        }
        if (s->prio < best->prio) {
            best = s;
            best_i = i;
        }
    }
    if (best->prio < prio) {
        func_166618((void *)best->id);
        best->used = 1;
        best->prio = prio;
        id = (++D_0021FDAE.n << 8) | best_i;
        best->id = id;
        return id;
    }
    return 0;
}
