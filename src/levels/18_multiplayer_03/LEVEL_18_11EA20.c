/* RAC5 role
 * Symbol: func_11EA20
 * Name: OpenProfileNamePanel
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Item callback of the two-row profile list. It returns 0 for a
 *   row above 1. When the profile slot of the row has a name, it sets up the
 *   given panel, clears the row's 32-byte text buffer in D_002E1B40, gives the
 *   panel that text with func_11E9D8 as handler and the row number, and writes
 *   the text identifiers 0x104 and 0x6EA and a cleared flag to the text state
 *   of the panel. It returns 1 for both rows.
 * Evidence: The profile menu registers this function for two rows with the
 *   function at LEVEL_16:0x11E240. D_001A2F38 points to the 0x5F8-byte profile
 *   records whose name starts at +4, and func_09E668 converts wide characters
 *   to bytes. The meaning of the two identifiers is assumed from similar text
 *   numbers of the menu.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11EA20; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11EA20 */
typedef struct {
    char header[4];
    char name[0x5F4];
} PlayerSlot;

typedef struct {
    char pad_00[0x30];
    int x;
    char pad_34[4];
    int y;
    unsigned char mode;
} TextState;

typedef struct {
    char pad_00[0x2C];
    TextState *text;
} Panel;

extern struct { PlayerSlot slots[2]; } *D_001A2F38;
extern unsigned char D_002E1B40[][32];

extern int func_0A7AA0(Panel *panel, int a, int b);
extern int func_09E668(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern void func_11E9D8(int value);
extern int func_0A8268(Panel *panel, unsigned char *text, void (*done)(int), int d, int e, int f, int g, int h,
                       unsigned int color);

int func_11EA20(int slot, void *object)
{
    Panel *panel = object;

    if (slot >= 2)
        return 0;
    if (D_001A2F38->slots[slot].name[0] != 0) {
        TextState *text;
        unsigned char *name;
        unsigned short empty[256];

        func_0A7AA0(panel, 1, 1);
        text = panel->text;
        name = D_002E1B40[slot];
        empty[0] = 0;
        func_09E668(empty, name, 512, 32);
        func_0A8268(panel, name, func_11E9D8, slot, 0, 0, 1, 0, 0xFFFFFFFF);
        text->y = 0x104;
        text->x = 0x6EA;
        text->mode = 0;
    }
    return 1;
}
