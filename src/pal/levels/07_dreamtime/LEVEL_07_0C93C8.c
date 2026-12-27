/* RAC5 role
 * Symbol: func_0C93C8
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D8AB8 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D8D90 before func_138710 finishes the step.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA150
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D8AB8(void);
extern unsigned int func_0D8AC8(void);
extern void func_0D8D90(int a0);
extern void func_0D8FE8(int a0);
extern void func_138710(char *record);

void func_0C93C8(Obj *o)
{
    unsigned int v;

    o->mode = func_0D8AB8();
    if (func_0D8AC8() != 0) {
        v = func_0D8AB8();
        if (v != 0) {
            if (v < 3) {
                func_0D8D90(0);
                func_138710((char *)o);
            }
        } else {
            func_0D8FE8(4);
        }
    } else {
        func_138710((char *)o);
    }
}
