/*
 * USA LEVEL_01.REL 0x0B5520, 320-byte nonmatching body.
 * pinned / gnu-ee-trial (-O2 -G0) links 316 bytes, with 57 differing words
 * and first differing byte +0x3C.
 * Recover the held pointer to the 0x14 slot word and reconcile the reset-
 * helper call with the accepted timer API.
 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Slot;

extern Slot D_003284E8[];
extern int D_001FC668[];
extern unsigned int D_001FC670[];
extern int D_001FC678[];
extern int D_001FC680[];
extern int D_001FC688[];
extern char *D_001FC690[];
extern int D_001FC6A0[];

extern long long func_0A7330(void);
extern void func_0B52A0(void *value);
extern void func_0B5400(void *value);
extern int func_0B6020(int index);
extern int func_0A9878(void *text);
extern void func_01B770(unsigned int arg);

void func_0B5520(int slot, unsigned int state, int a2, int a3, char *text,
                 void *t1, void *t2)
{
    Slot *entry;

    if (func_0A7330()) {
        func_0B52A0(0);
        return;
    }

    entry = &D_003284E8[slot];
    if (entry->text != text) {
        func_0B5400(0);
        entry->text = D_001FC690[slot];
        if (D_001FC688[slot] == 0) {
            D_001FC680[slot] = D_001FC678[slot];
            D_001FC688[slot] = 1;
            D_001FC670[slot] = state;
            D_001FC690[slot] = text;
            func_0B6020(6);
            D_001FC6A0[slot] = func_0A9878(D_001FC690[slot]);
            entry->text = D_001FC690[slot];
        }
    }

    if (D_001FC668[slot] == 0)
        func_01B770(0);
    D_001FC668[slot] = 2;
}
