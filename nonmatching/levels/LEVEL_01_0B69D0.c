/* USA LEVEL_01.REL [0x0B69D0, 0x0B6B84).
 * pinned/gnu-ee-trial. Linked body 428 B, retail body 436 B.
 * 100 differing words, first difference +0x0.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Review the common mode join and how the original keeps the indexed state and gadget
 * cache live.
 */
typedef struct GadgetRecord GadgetRecord;

extern int D_001FC7C0[];
extern int D_001FC8B0[];
extern int D_001FC9A0[];
extern int D_001FC9A8[];
extern int D_00235AE0;

extern char *func_024670(unsigned int, int);
extern GadgetRecord *func_024500(unsigned int, int);
extern long long func_024728(int, int);
extern float func_024920(int, int);
extern int func_0252D8(int, int);
extern void func_0B71F8(unsigned int, unsigned int);
extern void func_0B7210(int, float);
extern void func_0B7860(int);

void func_0B69D0(int index)
{
    int mode = D_001FC7C0[index];

    if (mode == 1) {
        D_001FC8B0[index] = mode;
    } else if (mode == 2 || mode == 3) {
        D_001FC8B0[index] = 0;
    } else {
        int gadget = D_00235AE0;
        if (gadget != 0) {
            char *record = func_024670(gadget, -1);
            func_0B71F8(index, *(unsigned int *)(record + 0x18));
            D_001FC8B0[index] = 0;
            if (func_024500(gadget, -1) != 0) {
                if (func_024728(gadget, -1)) {
                    if (D_001FC9A0[index] != gadget ||
                        func_0252D8(gadget, -1) != D_001FC9A8[index])
                        func_0B7860(index);
                    func_0B7210(index, func_024920(gadget, -1));
                    D_001FC8B0[index] = 1;
                } else {
                    func_0B7210(index, 1.0f);
                    D_001FC8B0[index] = 2;
                }
            }
        }
        D_001FC9A0[index] = gadget;
        D_001FC9A8[index] = func_0252D8(gadget, -1);
    }
}
