/* USA LEVEL_16 16EB30, PowerupWeapon notification. Pinned GNU EE links
 * 524 of 548 bytes, differing in 115 words from +0x18. The sprintf call
 * offsets differ. Reopen after reviewing the release call and the formatter
 * lifetimes, and bind the module-specific helpers independently.
 */
typedef struct ObjectiveInfo {
    char pad00[0x10];
    int label;
    char pad14[0x28 - 0x14];
    int singularText;
    int pluralText;
    char pad30[8];
    unsigned int goal;
    unsigned int step;
} ObjectiveInfo;

typedef struct ObjectiveCell {
    char pad00[0x10];
    ObjectiveInfo *entries[11];
    int selected;
    unsigned int count;
} ObjectiveCell;

typedef struct Player {
    char pad00[0xF4];
    int number;
    int column;
} Player;

typedef struct EventState {
    Player *player;
    unsigned int row;
    char pad08[0x1C - 8];
    unsigned int flags;
} EventState;

typedef struct EventObject {
    char pad00[0x58];
    EventState *state;
} EventObject;

typedef struct Event {
    Player *player;
    char pad04[4];
    int displaySlot;
} Event;

extern char D_002E5988[];
extern int func_022110(unsigned int row, int column);
extern ObjectiveCell *func_0220C8(unsigned int row, int column);
extern char *func_10F330(int key);
extern void func_0A7F28(void);
extern void func_0A7FD0(int index, char *name, int flag, int value);
extern void func_06F940(EventObject *object);
extern void func_0A62C0(unsigned int index, unsigned int value);
extern void func_0A61C8(int index, int value);
extern void func_10F180(unsigned char *text, unsigned int count);
extern int sprintf(char *dst, const char *format, ...);

static inline const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

void func_16EB30(EventObject *object, const Event *event)
{
    EventState *state = object->state;

    if ((state->flags & 1) != 0 && state->player == event->player) {
        ObjectiveInfo *info = (ObjectiveInfo *)func_022110(state->row, -1);
        const char *format = func_10F330(0x238);
        const char *text = func_10F330(info->label);

        sprintf(D_002E5988, format, text);
        func_0A7F28();
        func_0A7FD0(event->displaySlot, D_002E5988, 0, 0x5A);
        func_06F940(object);
    }

    if ((state->flags & 2) != 0 && state->player == event->player) {
        Player *player = state->player;
        ObjectiveCell *cell = func_0220C8(state->row, player->column);
        ObjectiveInfo **entries = cell->entries;
        unsigned int oldCount = cell->count;
        unsigned int sum = oldCount + entries[cell->selected]->step;
        unsigned int count = *Min(&entries[cell->selected]->goal, &sum);
        int added;

        cell->count = count;
        added = count - oldCount;
        func_0A62C0(player->number - 1, count);
        func_0A61C8(player->number - 1, 0x5A);
        if (added == 1) {
            sprintf(D_002E5988, func_10F330(entries[cell->selected]->singularText), 1);
            func_10F180((unsigned char *)D_002E5988, 0x40);
        } else {
            sprintf(D_002E5988, func_10F330(entries[cell->selected]->pluralText), added);
            func_10F180((unsigned char *)D_002E5988, 0x40);
        }
        func_0A7F28();
        func_0A7FD0(event->displaySlot, D_002E5988, 0, 0x5A);
        func_06F940(object);
    }
}
