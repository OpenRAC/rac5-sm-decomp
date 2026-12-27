/* RAC5 role
 * Symbol: func_0C5910
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D5000 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D52D8 before func_131088 finishes the step.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6688
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D5000(void);
extern unsigned int func_0D5010(void);
extern void func_0D52D8(int a0);
extern void func_0D5530(int a0);
extern void func_131088(char *record);

void func_0C5910(Obj *o)
{
    unsigned int v;

    o->mode = func_0D5000();
    if (func_0D5010() != 0) {
        v = func_0D5000();
        if (v != 0) {
            if (v < 3) {
                func_0D52D8(0);
                func_131088((char *)o);
            }
        } else {
            func_0D5530(4);
        }
    } else {
        func_131088((char *)o);
    }
}
