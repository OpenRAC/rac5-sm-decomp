/* RAC5 role
 * Symbol: func_01E578
 * Name: FormatEquipmentLabel
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Copies the item name for modes below three. Modes four through seven format
 *   the selected name with text 5962 through 5965. Mode three leaves the buffer
 *   unchanged.
 * Evidence: DrawGadgetGridPage, DrawVendorMenu and DrawWeaponPage use this helper. Only
 *   the plain copy uses the final argument as a length limit.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x01E5A0
 */
typedef struct Rec021758 {
    char pad_00[0x10];
    int f_10;
} Rec021758;

typedef struct Obj021758 {
    char pad_00[0xF8];
    int f_F8;
} Obj021758;

extern char *strncpy(char *dst, const char *src, unsigned int n);
extern int sprintf(char *dst, const char *fmt, ...);

Rec021758 *func_01EE10(int key, int sel);
Rec021758 *func_01EE70(int key, int kind, int sel);
char *func_0E2118(int id);

void func_01E578(Obj021758 *o, char *buf, int key, unsigned int mode, unsigned int n)
{
    Rec021758 *r;

    if (mode < 3) {
        strncpy(buf, func_0E2118(func_01EE10(key, o->f_F8)->f_10), n);
    } else {
        r = func_01EE70(key, 2, o->f_F8);
        switch (mode) {
        case 4:
            sprintf(buf, func_0E2118(0x174A), func_0E2118(r->f_10), n);
            break;
        case 5:
            sprintf(buf, func_0E2118(0x174B), func_0E2118(r->f_10), n);
            break;
        case 6:
            sprintf(buf, func_0E2118(0x174C), func_0E2118(r->f_10), n);
            break;
        case 7:
            sprintf(buf, func_0E2118(0x174D), func_0E2118(r->f_10), n);
            break;
        }
    }
}
