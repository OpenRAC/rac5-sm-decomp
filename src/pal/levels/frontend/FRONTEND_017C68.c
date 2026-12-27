/* RAC5 role
 * Symbol: func_017C68
 * Name: PromptEnableAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to enable autosave after a card is inserted.
 * Evidence: func_01F778 retrieves the insertion prompt 0x1AC5 and OK and Cancel (0x173C
 *   and 0x1649) for dialog state 24.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018DE0
 */
struct Obj;
struct S {
    int f00;
    int f04;
    int f08;
    int f0C;
    unsigned char f10;
};

extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern int func_01F778(int id);
extern void func_022938(struct Obj *p);
extern void func_022988(struct S *p, int v);

void func_017C68(struct S *o)
{
    func_022938((struct Obj *)o);
    D_00030480 = func_01F778(0x1AC5);
    D_00030484 = func_01F778(0x173C);
    D_00030488 = func_01F778(0x1649);
    func_022988(o, 0x18);
}
