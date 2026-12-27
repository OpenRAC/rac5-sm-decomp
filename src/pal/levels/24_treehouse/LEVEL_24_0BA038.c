/* RAC5 role
 * Symbol: func_0BA038
 * Name: RefreshOptionRows
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills the current page with setting labels and values. Page zero shows an
 *   extra indexed choice while page one hides it.
 * Evidence: The axis signs select texts 0x1611 and 0x1612. func_0B3258 changes row
 *   three and D_001CF020 supplies the page value.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BAC78
 */
typedef struct Settings {
    char pad_00[8];
    unsigned int flags;
    char pad_0C[0x18];
    int index;
    float f_28;
    float f_2C;
    float f_30;
    float f_34;
    int w_38;
    char pad_3C[8];
    int w_44;
} Settings;

extern int D_001CF748;
extern Settings *D_001C4C2C;
extern char D_001CF6A0[];
extern int D_001CF750[];
extern int D_001CF020[];
extern int D_001CD674;

extern int func_0B31D0(void *obj, int row, int a, int id, int b);
extern int func_0B3258(void *obj, int row, int a, int b);

void func_0BA038(void)
{
    int id;

    switch (D_001CF748) {
    case 0:
        func_0B31D0(D_001CF6A0, 0, 1, 0x161A, 0);
        func_0B31D0(D_001CF6A0, 1, 1, D_001C4C2C->f_28 == 1.0f ? 0x1612 : 0x1611, 0);
        func_0B31D0(D_001CF6A0, 2, 1, D_001C4C2C->f_2C == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B3258(D_001CF6A0, 3, 1, 1);
        func_0B31D0(D_001CF6A0, 3, 1, D_001CF750[D_001C4C2C->index], 0);
        break;
    case 1:
        func_0B31D0(D_001CF6A0, 0, 1, 0x161B, 0);
        func_0B31D0(D_001CF6A0, 1, 1, D_001C4C2C->f_30 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B31D0(D_001CF6A0, 2, 1, D_001C4C2C->f_34 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B3258(D_001CF6A0, 3, 0, 1);
        break;
    }
    func_0B3258(D_001CF6A0, 2, 1, 1);
    func_0B31D0(D_001CF6A0, 4, 1, D_001C4C2C->w_38 != 0 ? 0x1608 : 0x1609, 0);
    id = 0x1611;
    if (D_001C4C2C->flags & 1)
        id = 0x1612;
    func_0B31D0(D_001CF6A0, 5, 1, id, 0);
    id = 0x1609;
    if (D_001C4C2C->w_44 != 0)
        id = 0x1608;
    func_0B31D0(D_001CF6A0, 6, 1, id, 0);
    D_001CD674 = D_001CF020[D_001CF748];
}
