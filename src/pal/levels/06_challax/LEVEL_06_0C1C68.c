/* RAC5 role
 * Symbol: func_0C1C68
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D1358 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D1630 before func_12BDE0 finishes the step.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C29E0
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D1358(void);
extern unsigned int func_0D1368(void);
extern void func_0D1630(int a0);
extern void func_0D1888(int a0);
extern void func_12BDE0(char *record);

void func_0C1C68(Obj *o)
{
    unsigned int v;

    o->mode = func_0D1358();
    if (func_0D1368() != 0) {
        v = func_0D1358();
        if (v != 0) {
            if (v < 3) {
                func_0D1630(0);
                func_12BDE0((char *)o);
            }
        } else {
            func_0D1888(4);
        }
    } else {
        func_12BDE0((char *)o);
    }
}
