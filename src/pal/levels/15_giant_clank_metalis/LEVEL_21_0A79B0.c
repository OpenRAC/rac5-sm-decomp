/* RAC5 role
 * Symbol: func_0A79B0
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0B7098 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0B7370 before func_0F45D8 finishes the step.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A8688
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0B7098(void);
extern unsigned int func_0B70A8(void);
extern void func_0B7370(int a0);
extern void func_0B75C8(int a0);
extern void func_0F45D8(char *record);

void func_0A79B0(Obj *o)
{
    unsigned int v;

    o->mode = func_0B7098();
    if (func_0B70A8() != 0) {
        v = func_0B7098();
        if (v != 0) {
            if (v < 3) {
                func_0B7370(0);
                func_0F45D8((char *)o);
            }
        } else {
            func_0B75C8(4);
        }
    } else {
        func_0F45D8((char *)o);
    }
}
