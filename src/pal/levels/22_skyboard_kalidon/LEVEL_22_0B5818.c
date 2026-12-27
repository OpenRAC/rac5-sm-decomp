/* RAC5 role
 * Symbol: func_0B5818
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0C4F98 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0C5270 before func_10CBE0 finishes the step.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6530
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0C4F98(void);
extern unsigned int func_0C4FA8(void);
extern void func_0C5270(int a0);
extern void func_0C54C8(int a0);
extern void func_10CBE0(char *record);

void func_0B5818(Obj *o)
{
    unsigned int v;

    o->mode = func_0C4F98();
    if (func_0C4FA8() != 0) {
        v = func_0C4F98();
        if (v != 0) {
            if (v < 3) {
                func_0C5270(0);
                func_10CBE0((char *)o);
            }
        } else {
            func_0C54C8(4);
        }
    } else {
        func_10CBE0((char *)o);
    }
}
