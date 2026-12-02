/*
 * USA LEVEL_01.REL, func_0DAF50.
 * 484 retail and linked bytes, first difference at +0x54.
 * Reopen when the original predicate joins are confirmed with the pre-clamp progress value live.
 */

extern int D_00206848;
extern unsigned char *D_002313A8;
extern unsigned char D_00200BD0;
extern char *D_0020681C;
extern unsigned int D_00206820;
extern int D_00206824;
extern unsigned char D_00206828;
extern unsigned char D_00206829;
extern int D_0020682C;
extern float D_00206830;

extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern int func_132EC0(int slot);
extern int func_132D58(void);
extern int func_1337E8(void);
extern void func_132D70(void);
extern int func_0282D8(void);
extern int func_01A868(int type);
extern unsigned int func_0D7920(void);
extern int func_0BBD30(void);
extern void func_0C6BB8(void);
extern char *func_1324B0(int id);
extern long long func_0D7CA8(int value);
extern int func_132BF8(int slot);
extern int func_132DE0(int slot);
extern void func_0DAEB8(void);
extern int func_0DB148(unsigned char mode);
extern void func_01B770(unsigned int value);

void func_0DAF50(void)
{
    int progress;

    if (D_00206848 != 0) {
        D_00206848--;
        return;
    }

    if (D_002313A8[0x15148] == 0)
        func_0274D0(0x91, 1, 0);

    if (func_132EC0(0) && func_132D58() && !func_1337E8()) {
        func_132D70();
        if (!func_0282D8() &&
            (!func_01A868(6) || (!func_0D7920() && func_0BBD30() != 0x22))) {
            D_00200BD0 = 1;
            func_0C6BB8();
        }
    } else if (D_0020681C == 0) {
        D_0020681C = func_1324B0(0xA1D);
    }

    if (func_0D7CA8((int)D_0020681C) || (func_132BF8(0) && func_132DE0(0))) {
        func_0DAEB8();
        func_0DB148(3);
    }

    if (D_00206820 != 0)
        D_00206820--;
    if (D_00206820 != 0)
        progress = D_00206824 + D_00206829;
    else
        progress = D_00206824 - D_00206828;
    D_00206824 = progress;
    if (D_00206824 > D_0020682C)
        D_00206824 = D_0020682C;
    if (D_00206824 < 0)
        D_00206824 = 0;
    if (D_00206824 != 0) {
        func_01B770(progress);
        D_00206830 += 0.25f;
    }
}
