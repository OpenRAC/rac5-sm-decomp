/* RAC5 role
 * Symbol: func_0B8468
 * Name: ConsumeMenuSlotState
 * Kind: inferred
 * Subsystem: Menu / Slots
 * Confidence: medium
 * Behavior: Consumes the requested state of the current menu slot: does its
 *   entry action, then makes the next state current.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B8468; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B8468 */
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

struct Cell {
    char pad00[0x40];
    int count;
};

struct Sample {
    int kind;
    char pad04[0xC];
};

extern int D_001B058C;
extern struct Slot D_001B0840[];
extern char D_001E4410[];
extern char D_001E7E00[];
extern int D_001ABF08;
extern void func_0A9488(unsigned char id, float a, float b);
extern int func_0A40A8(int index);
extern struct Sample *func_0181B8(struct Sample *out);
extern struct Cell *func_021710(unsigned int item, int level);
extern int func_0220D8(int item, int level);
extern void func_020B88(char *object, int value);

static inline char *GetHero(int player)
{
    switch (player) {
    case 0:
        return D_001E4410;
    case 1:
        return D_001E7E00;
    default:
        return D_001E4410;
    }
}

static inline unsigned char IsUsable(int item, int player)
{
    struct Cell *cell = func_021710(item, *(int *)(GetHero(player) + 0xF8));

    if (func_0220D8(item, -1) != 0 && cell->count == 0) {
        return 0;
    }
    return item != 0;
}

static inline int GetItem(struct Slot *slot, int index)
{
    return slot->entries->items[index];
}

void func_0B8468(void)
{
    struct Sample sample;
    struct Slot *slot = &D_001B0840[D_001B058C];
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
            func_0A9488(24, 1.1f, 1.0f);
            func_0A40A8(6);
            slot->field60 = 0;
        }
        slot->next = 2;
        break;
    case 6:
        slot->next = 4;
        break;
    case 4:
        func_0181B8(&sample);
        if (sample.kind != 6 && slot->locked == 0 && slot->index >= 0) {
            if (IsUsable(GetItem(&D_001B0840[D_001B058C], slot->index), D_001B058C)) {
                D_001ABF08 = GetItem(slot, slot->index);
                func_020B88(GetHero(D_001B058C), D_001ABF08);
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
