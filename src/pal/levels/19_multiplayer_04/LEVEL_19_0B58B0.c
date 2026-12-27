/* RAC5 role
 * Symbol: func_0B58B0
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0C5A28 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0C5D00 before func_112480 finishes the step.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B65A8
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0C5A28(void);
extern unsigned int func_0C5A38(void);
extern void func_0C5D00(int a0);
extern void func_0C5F58(int a0);
extern void func_112480(char *record);

void func_0B58B0(Obj *o)
{
    unsigned int v;

    o->mode = func_0C5A28();
    if (func_0C5A38() != 0) {
        v = func_0C5A28();
        if (v != 0) {
            if (v < 3) {
                func_0C5D00(0);
                func_112480((char *)o);
            }
        } else {
            func_0C5F58(4);
        }
    } else {
        func_112480((char *)o);
    }
}
