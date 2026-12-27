/* RAC5 role
 * Symbol: func_0B5518
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0C5690 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0C5968 before func_111358 finishes the step.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6210
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0C5690(void);
extern unsigned int func_0C56A0(void);
extern void func_0C5968(int a0);
extern void func_0C5BC0(int a0);
extern void func_111358(char *record);

void func_0B5518(Obj *o)
{
    unsigned int v;

    o->mode = func_0C5690();
    if (func_0C56A0() != 0) {
        v = func_0C5690();
        if (v != 0) {
            if (v < 3) {
                func_0C5968(0);
                func_111358((char *)o);
            }
        } else {
            func_0C5BC0(4);
        }
    } else {
        func_111358((char *)o);
    }
}
