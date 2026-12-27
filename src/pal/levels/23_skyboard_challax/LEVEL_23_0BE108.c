/* RAC5 role
 * Symbol: func_0BE108
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0CD888 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0CDB60 before func_126E88 finishes the step.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BEE20
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0CD888(void);
extern unsigned int func_0CD898(void);
extern void func_0CDB60(int a0);
extern void func_0CDDB8(int a0);
extern void func_126E88(char *record);

void func_0BE108(Obj *o)
{
    unsigned int v;

    o->mode = func_0CD888();
    if (func_0CD898() != 0) {
        v = func_0CD888();
        if (v != 0) {
            if (v < 3) {
                func_0CDB60(0);
                func_126E88((char *)o);
            }
        } else {
            func_0CDDB8(4);
        }
    } else {
        func_126E88((char *)o);
    }
}
