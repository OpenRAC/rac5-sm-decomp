/* RAC5 role
 * Symbol: func_0CDC78
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0DD3E8 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0DD6C0 before func_13BAC0 finishes the step.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CEA00
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0DD3E8(void);
extern unsigned int func_0DD3F8(void);
extern void func_0DD6C0(int a0);
extern void func_0DD918(int a0);
extern void func_13BAC0(char *record);

void func_0CDC78(Obj *o)
{
    unsigned int v;

    o->mode = func_0DD3E8();
    if (func_0DD3F8() != 0) {
        v = func_0DD3E8();
        if (v != 0) {
            if (v < 3) {
                func_0DD6C0(0);
                func_13BAC0((char *)o);
            }
        } else {
            func_0DD918(4);
        }
    } else {
        func_13BAC0((char *)o);
    }
}
