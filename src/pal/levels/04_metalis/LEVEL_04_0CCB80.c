/* RAC5 role
 * Symbol: func_0CCB80
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0DC308 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0DC5E0 before func_141B90 finishes the step.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CD908
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0DC308(void);
extern unsigned int func_0DC318(void);
extern void func_0DC5E0(int a0);
extern void func_0DC838(int a0);
extern void func_141B90(char *record);

void func_0CCB80(Obj *o)
{
    unsigned int v;

    o->mode = func_0DC308();
    if (func_0DC318() != 0) {
        v = func_0DC308();
        if (v != 0) {
            if (v < 3) {
                func_0DC5E0(0);
                func_141B90((char *)o);
            }
        } else {
            func_0DC838(4);
        }
    } else {
        func_141B90((char *)o);
    }
}
