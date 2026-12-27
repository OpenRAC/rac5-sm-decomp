/* RAC5 role
 * Symbol: func_0BED18
 * Name: RefreshOptionRows
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills the current page with setting labels and values. Page zero shows an
 *   extra indexed choice while page one hides it.
 * Evidence: The axis signs select texts 0x1611 and 0x1612. func_0B7F70 changes row
 *   three and D_001ED720 supplies the page value.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0BF9A8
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

extern int D_001EDE48;
extern Settings *D_001E332C;
extern char D_001EDDA0[];
extern int D_001EDE50[];
extern int D_001ED720[];
extern int D_001EBD74;

extern int func_0B7EE8(void *obj, int row, int a, int id, int b);
extern int func_0B7F70(void *obj, int row, int a, int b);

void func_0BED18(void)
{
    int id;

    switch (D_001EDE48) {
    case 0:
        func_0B7EE8(D_001EDDA0, 0, 1, 0x161A, 0);
        func_0B7EE8(D_001EDDA0, 1, 1, D_001E332C->f_28 == 1.0f ? 0x1612 : 0x1611, 0);
        func_0B7EE8(D_001EDDA0, 2, 1, D_001E332C->f_2C == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B7F70(D_001EDDA0, 3, 1, 1);
        func_0B7EE8(D_001EDDA0, 3, 1, D_001EDE50[D_001E332C->index], 0);
        break;
    case 1:
        func_0B7EE8(D_001EDDA0, 0, 1, 0x161B, 0);
        func_0B7EE8(D_001EDDA0, 1, 1, D_001E332C->f_30 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B7EE8(D_001EDDA0, 2, 1, D_001E332C->f_34 == -1.0f ? 0x1612 : 0x1611, 0);
        func_0B7F70(D_001EDDA0, 3, 0, 1);
        break;
    }
    func_0B7F70(D_001EDDA0, 2, 1, 1);
    func_0B7EE8(D_001EDDA0, 4, 1, D_001E332C->w_38 != 0 ? 0x1608 : 0x1609, 0);
    id = 0x1611;
    if (D_001E332C->flags & 1)
        id = 0x1612;
    func_0B7EE8(D_001EDDA0, 5, 1, id, 0);
    id = 0x1609;
    if (D_001E332C->w_44 != 0)
        id = 0x1608;
    func_0B7EE8(D_001EDDA0, 6, 1, id, 0);
    D_001EBD74 = D_001ED720[D_001EDE48];
}
