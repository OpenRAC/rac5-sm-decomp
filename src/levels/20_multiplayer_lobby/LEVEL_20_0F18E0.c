/* RAC5 role
 * Symbol: func_0F18E0
 * Name: FillPlayerListRow
 * Kind: descriptive
 * Subsystem: Menu / Player list
 * Confidence: high
 * Behavior: Row callback of a menu list. It returns 0 for slots from 2 on.
 *   When the profile of the slot has a name it adds an enabled row that shows
 *   the name of the slot from a table of 32-byte strings, sets the style and
 *   the caption of the second cell, and installs the function that is run on
 *   selection. Returns 1.
 * Evidence: func_0937C0 adds a list row with a text, an action and its
 *   argument, func_089D50 converts an empty wide string into the name buffer,
 *   and func_0F1600 stores the chosen slot. LEVEL_16:0x11F8E0 passes the
 *   function to the list builder. The caption number 0x6EA is a string key.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F18E0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F18E0 */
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

extern ProfileCard *D_00104198;
extern unsigned char D_00204C00[][32];

extern int func_092FF8(List *list, int enabled, int visible);
extern int func_089D50(unsigned short *source, unsigned char *destination, int sourceLength, unsigned int destinationSize);
extern void func_0F1600(int slot);
extern int func_0937C0(List *list, unsigned char *name, void (*select)(int slot), int slot, int e, int f, int g, int h,
                       unsigned int color);

int func_0F18E0(int slot, List *list)
{
    unsigned short empty[256];
    unsigned char *name;
    Row *row;
    int enabled;

    if (slot >= 2)
        return 0;
    if (D_00104198->profiles[slot].name[0]) {
        enabled = 1;
        func_092FF8(list, enabled, 1);
        row = list->nextRow;
        name = D_00204C00[slot];
        empty[0] = 0;
        func_089D50(empty, name, sizeof(empty), 32);
        func_0937C0(list, name, func_0F1600, slot, 0, 0, 1, 0, 0xFFFFFFFF);
        row->enabled = enabled;
        row->cells[1].style = 0x104;
        row->cells[1].text = 0x6EA;
        row->cells[1].isString = 0;
    }
    return 1;
}
