/* RAC5 role
 * Symbol: func_0A0508
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0B0680 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0B0958 before func_0E4BC8 finishes the step.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1190
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0B0680(void);
extern unsigned int func_0B0690(void);
extern void func_0B0958(int a0);
extern void func_0B0BB0(int a0);
extern void func_0E4BC8(char *record);

void func_0A0508(Obj *o)
{
    unsigned int v;

    o->mode = func_0B0680();
    if (func_0B0690() != 0) {
        v = func_0B0680();
        if (v != 0) {
            if (v < 3) {
                func_0B0958(0);
                func_0E4BC8((char *)o);
            }
        } else {
            func_0B0BB0(4);
        }
    } else {
        func_0E4BC8((char *)o);
    }
}
