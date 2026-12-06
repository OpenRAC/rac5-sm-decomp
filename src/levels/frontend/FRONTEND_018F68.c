/* FRONTEND:0x018F68, 56 bytes. Memory card menu setup: runs three helpers, then reads the clock into a global. */
struct Obj;

extern unsigned long long D_001974B8;
extern void func_022938(struct Obj *menu);
extern void func_0209E0(int value);
extern int func_021000(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_018F68(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_022938(menu);
    func_0209E0(0);
    func_021000();
    sceCdReadClock(&D_001974B8);
}
