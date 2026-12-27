/* RAC5 role
 * Symbol: func_0C7150
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D6840 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D6B18 before func_133AD8 finishes the step.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C7ED8
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D6840(void);
extern unsigned int func_0D6850(void);
extern void func_0D6B18(int a0);
extern void func_0D6D70(int a0);
extern void func_133AD8(char *record);

void func_0C7150(Obj *o)
{
    unsigned int v;

    o->mode = func_0D6840();
    if (func_0D6850() != 0) {
        v = func_0D6840();
        if (v != 0) {
            if (v < 3) {
                func_0D6B18(0);
                func_133AD8((char *)o);
            }
        } else {
            func_0D6D70(4);
        }
    } else {
        func_133AD8((char *)o);
    }
}
