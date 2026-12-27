/* RAC5 role
 * Symbol: func_0B5FD8
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0C6150 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0C6428 before func_111DE0 finishes the step.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B6CD0
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int a0);
extern void func_0C6680(int a0);
extern void func_111DE0(char *record);

void func_0B5FD8(Obj *o)
{
    unsigned int v;

    o->mode = func_0C6150();
    if (func_0C6160() != 0) {
        v = func_0C6150();
        if (v != 0) {
            if (v < 3) {
                func_0C6428(0);
                func_111DE0((char *)o);
            }
        } else {
            func_0C6680(4);
        }
    } else {
        func_111DE0((char *)o);
    }
}
