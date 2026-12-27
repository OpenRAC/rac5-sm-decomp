/* RAC5 role
 * Symbol: func_0C87A8
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D7E98 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D8170 before func_133590 finishes the step.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9530
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D7E98(void);
extern unsigned int func_0D7EA8(void);
extern void func_0D8170(int a0);
extern void func_0D83C8(int a0);
extern void func_133590(char *record);

void func_0C87A8(Obj *o)
{
    unsigned int v;

    o->mode = func_0D7E98();
    if (func_0D7EA8() != 0) {
        v = func_0D7E98();
        if (v != 0) {
            if (v < 3) {
                func_0D8170(0);
                func_133590((char *)o);
            }
        } else {
            func_0D83C8(4);
        }
    } else {
        func_133590((char *)o);
    }
}
