/* USA LEVEL_16.REL:0x1134D0, multiplayer frame update dispatcher.
 * The pinned compiler and GNU EE assembler give 116 exact bytes in isolated
 * links at all five multiplayer placements with placement-local references.
 * The strict build still needs reviewed controls for the local calls and
 * guard globals. This source remains nonmatching until that gate passes.
 */
extern int D_001B4C24;
extern unsigned char D_001B4C30;
extern unsigned char D_001B4C31;
extern void func_113880(float dt);
extern void func_114F00(void);
extern void func_116288(void);
extern void func_1167A0(void);
extern void func_116C00(void);
extern void func_118428(void);
extern void func_118CA0(void);

void func_1134D0(float dt)
{
    if (D_001B4C24 == 0)
        return;
    if (D_001B4C30 == 0 || D_001B4C31 == 0)
        return;

    func_113880(dt);
    func_114F00();
    func_116288();
    func_1167A0();
    func_116C00();
    func_118428();
    func_118CA0();
}
