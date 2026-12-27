/* RAC5 role
 * Symbol: func_0C4618
 * Name: RecordPromptChoice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Save the current choice on the menu object. Request page level 4 while
 *   waiting and close when the prompt ends or either answer is selected.
 * Evidence: func_0D3D08 supplies the stored value. Choices 1 and 2 clear the selection
 *   through func_0D3FE0 before func_12E6A8 finishes the step.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C53A0
 */
typedef struct Obj {
    char pad0[0x18];
    unsigned int mode;
} Obj;

extern unsigned int func_0D3D08(void);
extern unsigned int func_0D3D18(void);
extern void func_0D3FE0(int a0);
extern void func_0D4238(int a0);
extern void func_12E6A8(char *record);

void func_0C4618(Obj *o)
{
    unsigned int v;

    o->mode = func_0D3D08();
    if (func_0D3D18() != 0) {
        v = func_0D3D08();
        if (v != 0) {
            if (v < 3) {
                func_0D3FE0(0);
                func_12E6A8((char *)o);
            }
        } else {
            func_0D4238(4);
        }
    } else {
        func_12E6A8((char *)o);
    }
}
