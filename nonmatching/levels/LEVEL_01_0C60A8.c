/* LEVEL_01:0x0C60A8. Checks the active slots and remaps their types.
 * The local GNU replay produced 188 of 204 expected bytes, with 14 of 51
 * word positions equal. The first different word is at +0x14 and the switch
 * table differs. Reopen with evidence for the original temporary used to
 * carry the remapped type through the switch join.
 */
typedef struct {
    char pad00[0xc];
    int type;
} Slot;

extern int func_132E00(int);
extern int func_133910(int);
extern Slot *func_133930(int);
extern void func_134070(int, int);

void func_0C60A8(void)
{
    unsigned int index;
    Slot *slot;
    int type;
    int mapped;

    if (func_132E00(0)) {
        for (index = 0; index < 4; ++index) {
            if (func_133910(index) != 1) {
                continue;
            }
            slot = func_133930(index);
            if (slot == 0) {
                continue;
            }
            type = slot->type;
            switch (type) {
            case 15: mapped = 11; break;
            case 21: mapped = 12; break;
            case 22: mapped = 3; break;
            case 23: mapped = 13; break;
            case 24: mapped = 14; break;
            default: mapped = type; break;
            }
            func_134070(index, mapped);
        }
    }
}
