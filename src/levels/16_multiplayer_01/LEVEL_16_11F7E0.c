/* RAC5 role
 * Symbol: func_11F7E0
 * Name: FillPlayerListRow
 * Kind: descriptive
 * Subsystem: Menu / Player list
 * Confidence: high
 * Behavior: Row callback of a menu list. It returns 0 for slots from 2 on.
 *   When the profile of the slot has a name it adds an enabled row that shows
 *   the name of the slot from a table of 32-byte strings, sets the style and
 *   the caption of the second cell, and installs the function that is run on
 *   selection. Returns 1.
 * Evidence: func_0A9290 adds a list row with a text, an action and its
 *   argument, func_09F658 converts an empty wide string into the name buffer,
 *   and func_11F500 stores the chosen slot. LEVEL_16:0x11F8E0 passes the
 *   function to the list builder. The caption number 0x6EA is a string key.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11F7E0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11F7E0 */
typedef struct {
    char name[0x5F8];
} Profile;

typedef struct {
    int count;
    Profile profiles[2];
} ProfileCard;

typedef struct {
    int text;
    char pad04[4];
    int style;
    unsigned char isString;
    char pad0D[0x30 - 0x0D];
} Cell;

typedef struct {
    Cell cells[4];
    char padC0[0xCC - 0xC0];
    unsigned char enabled;
} Row;

typedef struct {
    char pad00[0x2C];
    Row *nextRow;
} List;

extern ProfileCard *D_001A1AB8;
extern unsigned char D_002E16C0[][32];

extern int func_0A8AC8(List *list, int enabled, int visible);
extern int func_09F658(unsigned short *source, unsigned char *destination, int sourceLength, unsigned int destinationSize);
extern void func_11F500(int slot);
extern int func_0A9290(List *list, unsigned char *name, void (*select)(int slot), int slot, int e, int f, int g, int h,
                       unsigned int color);

int func_11F7E0(int slot, List *list)
{
    unsigned short empty[256];
    unsigned char *name;
    Row *row;
    int enabled;

    if (slot >= 2)
        return 0;
    if (D_001A1AB8->profiles[slot].name[0]) {
        enabled = 1;
        func_0A8AC8(list, enabled, 1);
        row = list->nextRow;
        name = D_002E16C0[slot];
        empty[0] = 0;
        func_09F658(empty, name, sizeof(empty), 32);
        func_0A9290(list, name, func_11F500, slot, 0, 0, 1, 0, 0xFFFFFFFF);
        row->enabled = enabled;
        row->cells[1].style = 0x104;
        row->cells[1].text = 0x6EA;
        row->cells[1].isString = 0;
    }
    return 1;
}
