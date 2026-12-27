/* RAC5 role
 * Symbol: func_0B4FB0
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0C5128 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0C5400 before func_110A90 finishes the step.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B5CA8
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0C5128(void);
extern unsigned int func_0C5138(void);
extern void func_0C5400(int a0);
extern void func_0C5658(int a0);
extern void func_110A90(char *record);

void func_0B4FB0(Obj *o)
{
    unsigned int v;

    o->mode = func_0C5128();
    if (func_0C5138() != 0) {
        v = func_0C5128();
        if (v != 0) {
            if (v < 3) {
                func_0C5400(0);
                func_110A90((char *)o);
            }
        } else {
            func_0C5658(4);
        }
    } else {
        func_110A90((char *)o);
    }
}
