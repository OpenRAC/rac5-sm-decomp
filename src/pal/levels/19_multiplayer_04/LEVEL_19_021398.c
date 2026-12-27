/* RAC5 role
 * Symbol: func_021398
 * Name: FormatEquipmentLabel
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Copies the item name for modes below three. Modes four through seven format
 *   the selected name with text 5962 through 5965. Mode three leaves the buffer
 *   unchanged.
 * Evidence: DrawGadgetGridPage, DrawVendorMenu and DrawWeaponPage use this helper. Only
 *   the plain copy uses the final argument as a length limit.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0213C0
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

Rec021758 *func_021D50(int key, int sel);
Rec021758 *func_021DB0(int key, int kind, int sel);
char *func_10F9D0(int id);

void func_021398(Obj021758 *o, char *buf, int key, unsigned int mode, unsigned int n)
{
    Rec021758 *r;

    if (mode < 3) {
        strncpy(buf, func_10F9D0(func_021D50(key, o->f_F8)->f_10), n);
    } else {
        r = func_021DB0(key, 2, o->f_F8);
        switch (mode) {
        case 4:
            sprintf(buf, func_10F9D0(0x174A), func_10F9D0(r->f_10), n);
            break;
        case 5:
            sprintf(buf, func_10F9D0(0x174B), func_10F9D0(r->f_10), n);
            break;
        case 6:
            sprintf(buf, func_10F9D0(0x174C), func_10F9D0(r->f_10), n);
            break;
        case 7:
            sprintf(buf, func_10F9D0(0x174D), func_10F9D0(r->f_10), n);
            break;
        }
    }
}
