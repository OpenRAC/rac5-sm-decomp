/* RAC5 role
 * Symbol: func_0F1A68
 * Name: OpenProfileNamePanel
 * Kind: inferred
 * Subsystem: Multiplayer / Profile menu
 * Confidence: medium
 * Behavior: Item callback of the two-row profile list. It returns 0 for a
 *   row above 1. When the profile slot of the row has a name, it sets up the
 *   given panel, clears the row's 32-byte text buffer in D_00204D00, gives the
 *   panel that text with func_0F1A20 as handler and the row number, and writes
 *   the text identifiers 0x104 and 0x6EA and a cleared flag to the text state
 *   of the panel. It returns 1 for both rows.
 * Evidence: The profile menu registers this function for two rows with the
 *   function at LEVEL_16:0x11E240. D_00104198 points to the 0x5F8-byte profile
 *   records whose name starts at +4, and func_089D50 converts wide characters
 *   to bytes. The meaning of the two identifiers is assumed from similar text
 *   numbers of the menu.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F1A68; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F1A68 */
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

extern struct { PlayerSlot slots[2]; } *D_00104198;
extern unsigned char D_00204D00[][32];

extern int func_092FF8(Panel *panel, int a, int b);
extern int func_089D50(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern void func_0F1A20(int value);
extern int func_0937C0(Panel *panel, unsigned char *text, void (*done)(int), int d, int e, int f, int g, int h,
                       unsigned int color);

int func_0F1A68(int slot, void *object)
{
    Panel *panel = object;

    if (slot >= 2)
        return 0;
    if (D_00104198->slots[slot].name[0] != 0) {
        TextState *text;
        unsigned char *name;
        unsigned short empty[256];

        func_092FF8(panel, 1, 1);
        text = panel->text;
        name = D_00204D00[slot];
        empty[0] = 0;
        func_089D50(empty, name, 512, 32);
        func_0937C0(panel, name, func_0F1A20, slot, 0, 0, 1, 0, 0xFFFFFFFF);
        text->y = 0x104;
        text->x = 0x6EA;
        text->mode = 0;
    }
    return 1;
}
