/* RAC5 role
 * Symbol: func_021FB0
 * Name: FormatWeaponName
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Copy the localized base name for tiers below 4. For tiers 4 through 7 use the
 *   tier 3 name with the Titan prefix and the appropriate version suffix.
 * Evidence: func_0220E8 calls this name builder. Templates 0x174A through 0x174D give
 *   Titan and versions 2 through 4. Only the plain copy uses the length as a bound.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x022008
 */
struct Rec023E08 {
    char pad00[0x10];
    int name10;
};

struct Obj023E08 {
    char pad00[0xF8];
    int id;
};

extern struct Rec023E08 *func_022710(int cat, int id);
extern void *func_022770(int slot, int entry, int table);
extern char *func_123C28(int id);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern int sprintf(char *dst, const char *fmt, ...);

void func_021FB0(struct Obj023E08 *o, char *buf, int cat, unsigned int kind, int len)
{
    struct Rec023E08 *r;

    if (kind < 4) {
        r = func_022710(cat, o->id);
        strncpy(buf, func_123C28(r->name10), len);
        return;
    }
    r = func_022770(cat, 3, o->id);
    switch (kind) {
    case 4:
        sprintf(buf, func_123C28(0x174A), func_123C28(r->name10), len);
        break;
    case 5:
        sprintf(buf, func_123C28(0x174B), func_123C28(r->name10), len);
        break;
    case 6:
        sprintf(buf, func_123C28(0x174C), func_123C28(r->name10), len);
        break;
    case 7:
        sprintf(buf, func_123C28(0x174D), func_123C28(r->name10), len);
        break;
    }
}
