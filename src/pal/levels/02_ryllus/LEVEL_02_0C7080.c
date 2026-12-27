/* RAC5 role
 * Symbol: func_0C7080
 * Name: RefreshOptionRows
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills the current page with setting labels and values. Page zero shows an
 *   extra indexed choice while page one hides it.
 * Evidence: The axis signs select texts 0x1611 and 0x1612. func_0C02D8 changes row
 *   three and D_00213360 supplies the page value.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0C7D20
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

extern int D_00213A88;
extern Settings *D_00208C2C;
extern char D_002139E0[];
extern int D_00213A90[];
extern int D_00213360[];
extern int D_002119B4;

extern int func_0C0250(void *obj, int row, int a, int id, int b);
extern int func_0C02D8(void *obj, int row, int a, int b);

void func_0C7080(void)
{
    int id;

    switch (D_00213A88) {
    case 0:
        func_0C0250(D_002139E0, 0, 1, 0x161A, 0);
        func_0C0250(D_002139E0, 1, 1, D_00208C2C->f_28 == 1.0f ? 0x1612 : 0x1611, 0);
        func_0C0250(D_002139E0, 2, 1, D_00208C2C->f_2C == -1.0f ? 0x1612 : 0x1611, 0);
        func_0C02D8(D_002139E0, 3, 1, 1);
        func_0C0250(D_002139E0, 3, 1, D_00213A90[D_00208C2C->index], 0);
        break;
    case 1:
        func_0C0250(D_002139E0, 0, 1, 0x161B, 0);
        func_0C0250(D_002139E0, 1, 1, D_00208C2C->f_30 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0C0250(D_002139E0, 2, 1, D_00208C2C->f_34 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0C02D8(D_002139E0, 3, 0, 1);
        break;
    }
    func_0C02D8(D_002139E0, 2, 1, 1);
    func_0C0250(D_002139E0, 4, 1, D_00208C2C->w_38 != 0 ? 0x1608 : 0x1609, 0);
    id = 0x1611;
    if (D_00208C2C->flags & 1)
        id = 0x1612;
    func_0C0250(D_002139E0, 5, 1, id, 0);
    id = 0x1609;
    if (D_00208C2C->w_44 != 0)
        id = 0x1608;
    func_0C0250(D_002139E0, 6, 1, id, 0);
    D_002119B4 = D_00213360[D_00213A88];
}
