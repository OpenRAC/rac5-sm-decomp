/* RAC5 role
 * Symbol: func_017368
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_013BF0 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_013EC0 before func_0229D0 finishes the step.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0184E0
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_013BF0(void);
extern unsigned int func_013C00(void);
extern void func_013EC0(int a0);
extern void func_014118(int a0);
extern void func_0229D0(char *record);

void func_017368(Obj *o)
{
    unsigned int v;

    o->mode = func_013BF0();
    if (func_013C00() != 0) {
        v = func_013BF0();
        if (v != 0) {
            if (v < 3) {
                func_013EC0(0);
                func_0229D0((char *)o);
            }
        } else {
            func_014118(4);
        }
    } else {
        func_0229D0((char *)o);
    }
}
