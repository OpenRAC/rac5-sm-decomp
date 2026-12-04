/* USA FRONTEND.REL:0x018F68. Memory card menu setup.
 * Default GNU EE link: 56/56 bytes, first difference +0x0.
 * Recover the source-level cause of the 32-byte caller frame.
 */
struct Obj;

extern unsigned long long D_001974B8;
extern void func_022938(struct Obj *menu);
extern void func_0209E0(int value);
extern int func_021000(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_018F68(struct Obj *menu)
{
    func_022938(menu);
    func_0209E0(0);
    func_021000();
    sceCdReadClock(&D_001974B8);
}
