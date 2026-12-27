/* RAC5 role
 * Symbol: func_0C7368
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D6A58 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D6D30 before func_135710 finishes the step.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C80F0
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D6A58(void);
extern unsigned int func_0D6A68(void);
extern void func_0D6D30(int a0);
extern void func_0D6F88(int a0);
extern void func_135710(char *record);

void func_0C7368(Obj *o)
{
    unsigned int v;

    o->mode = func_0D6A58();
    if (func_0D6A68() != 0) {
        v = func_0D6A58();
        if (v != 0) {
            if (v < 3) {
                func_0D6D30(0);
                func_135710((char *)o);
            }
        } else {
            func_0D6F88(4);
        }
    } else {
        func_135710((char *)o);
    }
}
