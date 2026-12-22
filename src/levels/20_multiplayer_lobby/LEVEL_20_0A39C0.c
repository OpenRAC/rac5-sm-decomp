/* RAC5 role
 * Symbol: func_0A39C0
 * Name: ConsumeMenuSlotState
 * Kind: inferred
 * Subsystem: Menu / Slots
 * Confidence: medium
 * Behavior: Consumes the requested state of the current menu slot: does its
 *   entry action, then makes the next state current.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A39C0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A39C0 */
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

extern int D_001117EC;
extern struct Slot D_00111AA0[];
extern char D_0013BA10[];
extern char D_0013F400[];
extern int D_0010D168;
extern void func_0949E0(unsigned char id, float a, float b);
extern int func_08F6B0(int index);
extern struct Sample *func_016928(struct Sample *out);
extern struct Cell *func_01EDC8(unsigned int item, int level);
extern int func_01F738(int item, int level);
extern void func_01E360(char *object, int value);

static inline char *GetHero(int player)
{
    switch (player) {
    case 0:
        return D_0013BA10;
    case 1:
        return D_0013F400;
    default:
        return D_0013BA10;
    }
}

static inline unsigned char IsUsable(int item, int player)
{
    struct Cell *cell = func_01EDC8(item, *(int *)(GetHero(player) + 0xF8));

    if (func_01F738(item, -1) != 0 && cell->count == 0) {
        return 0;
    }
    return item != 0;
}

static inline int GetItem(struct Slot *slot, int index)
{
    return slot->entries->items[index];
}

void func_0A39C0(void)
{
    struct Sample sample;
    struct Slot *slot = &D_00111AA0[D_001117EC];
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
            func_0949E0(24, 1.1f, 1.0f);
            func_08F6B0(6);
            slot->field60 = 0;
        }
        slot->next = 2;
        break;
    case 6:
        slot->next = 4;
        break;
    case 4:
        func_016928(&sample);
        if (sample.kind != 6 && slot->locked == 0 && slot->index >= 0) {
            if (IsUsable(GetItem(&D_00111AA0[D_001117EC], slot->index), D_001117EC)) {
                D_0010D168 = GetItem(slot, slot->index);
                func_01E360(GetHero(D_001117EC), D_0010D168);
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
