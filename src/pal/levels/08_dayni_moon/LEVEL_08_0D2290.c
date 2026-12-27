/* RAC5 role
 * Symbol: func_0D2290
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0E1A18 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0E1CF0 before func_146C48 finishes the step.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3018
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0E1A18(void);
extern unsigned int func_0E1A28(void);
extern void func_0E1CF0(int a0);
extern void func_0E1F48(int a0);
extern void func_146C48(char *record);

void func_0D2290(Obj *o)
{
    unsigned int v;

    o->mode = func_0E1A18();
    if (func_0E1A28() != 0) {
        v = func_0E1A18();
        if (v != 0) {
            if (v < 3) {
                func_0E1CF0(0);
                func_146C48((char *)o);
            }
        } else {
            func_0E1F48(4);
        }
    } else {
        func_146C48((char *)o);
    }
}
