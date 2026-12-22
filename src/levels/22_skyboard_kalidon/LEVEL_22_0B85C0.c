/* RAC5 role
 * Symbol: func_0B85C0
 * Name: ConsumeMenuSlotState
 * Kind: inferred
 * Subsystem: Menu / Slots
 * Confidence: medium
 * Behavior: Consumes the requested state of the current menu slot: does its
 *   entry action, then makes the next state current.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B85C0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B85C0 */
struct Entries {
    char pad00[0x10];
    int *items;
};

struct Slot {
    int state;
    int previous;
    unsigned int request;
    int next;
    char pad10[4];
    int index;
    char pad18[1];
    unsigned char active;
    char pad1A[2];
    int mode;
    char pad20[0x1C];
    unsigned char field3C;
    char pad3D[3];
    int colors[5];
    char pad54[4];
    int locked;
    unsigned char field5C;
    char pad5D[3];
    int field60;
    unsigned char field64;
    char pad65[3];
    struct Entries *entries;
};

struct Sample {
    int kind;
    char pad04[0xC];
};

extern int D_001605E4;
extern struct Slot D_00160898[];
extern char D_00186D40[];
extern int D_0015BD88;
extern void func_0A9908(unsigned int id, float a, float b);
extern int func_0A4570(int index);
extern struct Sample *func_016E18(struct Sample *out);
extern void func_01EAD0(char *object, int value);

static inline int GetItem(struct Slot *slot, int index)
{
    return slot->entries->items[index];
}

void func_0B85C0(void)
{
    struct Sample sample;
    struct Slot *slot = &D_00160898[D_001605E4];
    int i;

    switch (slot->request) {
    case 2:
        if (slot->state != 2) {
            slot->active = 1;
            slot->index = -1;
            slot->mode = 5;
            for (i = 0; i < 5; i++) {
                slot->colors[i] = 255;
            }
            slot->field64 = 5;
            slot->field3C = 0;
            slot->field5C = 0;
            func_0A9908(24, 1.1f, 1.0f);
            func_0A4570(6);
            slot->field60 = 0;
        }
        slot->next = 2;
        break;
    case 6:
        slot->next = 4;
        break;
    case 4:
        func_016E18(&sample);
        if (sample.kind != 6 && slot->locked == 0 && slot->index >= 0) {
            if (GetItem(&D_00160898[D_001605E4], slot->index) != 0) {
                D_0015BD88 = GetItem(slot, slot->index);
                func_01EAD0(D_00186D40, D_0015BD88);
            }
        }
        slot->next = 1;
        break;
    case 9:
        slot->next = slot->previous;
        break;
    case 8:
        slot->previous = slot->state;
        break;
    case 3:
    case 5:
    case 7:
    default:
        slot->next = slot->request;
        break;
    case 0:
    case 1:
        break;
    }
    slot->state = slot->next;
    slot->request = 0;
}
