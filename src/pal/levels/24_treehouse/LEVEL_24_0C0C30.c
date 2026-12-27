/* RAC5 role
 * Symbol: func_0C0C30
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D03B0 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D0688 before func_12B210 finishes the step.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C1958
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D03B0(void);
extern unsigned int func_0D03C0(void);
extern void func_0D0688(int a0);
extern void func_0D08E0(int a0);
extern void func_12B210(char *record);

void func_0C0C30(Obj *o)
{
    unsigned int v;

    o->mode = func_0D03B0();
    if (func_0D03C0() != 0) {
        v = func_0D03B0();
        if (v != 0) {
            if (v < 3) {
                func_0D0688(0);
                func_12B210((char *)o);
            }
        } else {
            func_0D08E0(4);
        }
    } else {
        func_12B210((char *)o);
    }
}
