/* RAC5 role
 * Symbol: func_0F5650
 * Name: InitSaveSlotTable
 * Kind: inferred
 * Subsystem: Resources / Slot table
 * Confidence: medium
 * Behavior: Fills the ids of a table of 1024 slots with the hash of the name
 *   D_0016F168 and the slot number, and marks every slot as empty. Then runs
 *   func_0F54E8 for five indices and calls the init function of the handler
 *   for each slot that has a type.
 * Evidence: func_0D4D38 formats a name with its arguments and continues a
 *   hash over the text, here from the start value 0xE217458D. The handler
 *   table D_0016F368 is indexed with the slot type. The purpose of the slots
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F5650, LEVEL_21.REL + 0x0F5650; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F5650 */
typedef struct {
    int id;
    int type;
    void *object;
} Slot;

typedef struct {
    int pad0;
    void (*init)(void *object, void *state);
    int pad8;
} Handler;

typedef struct {
    char pad0[0x9C];
} State;

typedef struct {
    char pad0[0x41038];
    Slot slots[0x400];
} Big;

extern Big D_002A8B58;
extern Slot D_002E9B90[0x400];
extern State D_002C2B90[];
extern Handler D_0016F368[];
extern char D_0016F168[];

extern int func_0D4D38(unsigned int hash, const char *name, ...);
extern void func_0F54E8(Slot *slots, int i);
void func_0F5650(void)
{
    int i;
    int j;
    Handler *h;
    Slot *q;
    State *st;
    for (j = 0; j < 0x400; j++) {
        D_002A8B58.slots[j].id = func_0D4D38(0xE217458D, D_0016F168, j);
        D_002A8B58.slots[j].type = -1;
        D_002A8B58.slots[j].object = 0;
    }
    for (i = 0; i < 5; i++)
        func_0F54E8(D_002E9B90, i);
    for (i = 0; i < 0x400; i++) {
        q = &D_002E9B90[i];
        if (q->type != -1) {
            st = &D_002C2B90[i];
            h = &D_0016F368[q->type];
            h->init(q->object, st);
        }
    }
}
