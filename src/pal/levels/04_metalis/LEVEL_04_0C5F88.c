/* RAC5 role
 * Symbol: func_0C5F88
 * Name: RefreshOptionRows
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills the current page with setting labels and values. Page zero shows an
 *   extra indexed choice while page one hides it.
 * Evidence: The axis signs select texts 0x1611 and 0x1612. func_0BF1A8 changes row
 *   three and D_00217860 supplies the page value.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C6C28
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

extern int D_00217F88;
extern Settings *D_0020D12C;
extern char D_00217EE0[];
extern int D_00217F90[];
extern int D_00217860[];
extern int D_00215EB4;

extern int func_0BF120(void *obj, int row, int a, int id, int b);
extern int func_0BF1A8(void *obj, int row, int a, int b);

void func_0C5F88(void)
{
    int id;

    switch (D_00217F88) {
    case 0:
        func_0BF120(D_00217EE0, 0, 1, 0x161A, 0);
        func_0BF120(D_00217EE0, 1, 1, D_0020D12C->f_28 == 1.0f ? 0x1612 : 0x1611, 0);
        func_0BF120(D_00217EE0, 2, 1, D_0020D12C->f_2C == -1.0f ? 0x1612 : 0x1611, 0);
        func_0BF1A8(D_00217EE0, 3, 1, 1);
        func_0BF120(D_00217EE0, 3, 1, D_00217F90[D_0020D12C->index], 0);
        break;
    case 1:
        func_0BF120(D_00217EE0, 0, 1, 0x161B, 0);
        func_0BF120(D_00217EE0, 1, 1, D_0020D12C->f_30 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0BF120(D_00217EE0, 2, 1, D_0020D12C->f_34 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0BF1A8(D_00217EE0, 3, 0, 1);
        break;
    }
    func_0BF1A8(D_00217EE0, 2, 1, 1);
    func_0BF120(D_00217EE0, 4, 1, D_0020D12C->w_38 != 0 ? 0x1608 : 0x1609, 0);
    id = 0x1611;
    if (D_0020D12C->flags & 1)
        id = 0x1612;
    func_0BF120(D_00217EE0, 5, 1, id, 0);
    id = 0x1609;
    if (D_0020D12C->w_44 != 0)
        id = 0x1608;
    func_0BF120(D_00217EE0, 6, 1, id, 0);
    D_00215EB4 = D_00217860[D_00217F88];
}
