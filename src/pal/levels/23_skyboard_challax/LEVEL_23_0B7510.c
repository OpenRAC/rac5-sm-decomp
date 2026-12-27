/* RAC5 role
 * Symbol: func_0B7510
 * Name: RefreshOptionRows
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills the current page with setting labels and values. Page zero shows an
 *   extra indexed choice while page one hides it.
 * Evidence: The axis signs select texts 0x1611 and 0x1612. func_0B0760 changes row
 *   three and D_001D17A0 supplies the page value.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B8140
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

extern int D_001D1EC8;
extern Settings *D_001C73AC;
extern char D_001D1E20[];
extern int D_001D1ED0[];
extern int D_001D17A0[];
extern int D_001CFDF4;

extern int func_0B06D8(void *obj, int row, int a, int id, int b);
extern int func_0B0760(void *obj, int row, int a, int b);

void func_0B7510(void)
{
    int id;

    switch (D_001D1EC8) {
    case 0:
        func_0B06D8(D_001D1E20, 0, 1, 0x161A, 0);
        func_0B06D8(D_001D1E20, 1, 1, D_001C73AC->f_28 == 1.0f ? 0x1612 : 0x1611, 0);
        func_0B06D8(D_001D1E20, 2, 1, D_001C73AC->f_2C == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B0760(D_001D1E20, 3, 1, 1);
        func_0B06D8(D_001D1E20, 3, 1, D_001D1ED0[D_001C73AC->index], 0);
        break;
    case 1:
        func_0B06D8(D_001D1E20, 0, 1, 0x161B, 0);
        func_0B06D8(D_001D1E20, 1, 1, D_001C73AC->f_30 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B06D8(D_001D1E20, 2, 1, D_001C73AC->f_34 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B0760(D_001D1E20, 3, 0, 1);
        break;
    }
    func_0B0760(D_001D1E20, 2, 1, 1);
    func_0B06D8(D_001D1E20, 4, 1, D_001C73AC->w_38 != 0 ? 0x1608 : 0x1609, 0);
    id = 0x1611;
    if (D_001C73AC->flags & 1)
        id = 0x1612;
    func_0B06D8(D_001D1E20, 5, 1, id, 0);
    id = 0x1609;
    if (D_001C73AC->w_44 != 0)
        id = 0x1608;
    func_0B06D8(D_001D1E20, 6, 1, id, 0);
    D_001CFDF4 = D_001D17A0[D_001D1EC8];
}
