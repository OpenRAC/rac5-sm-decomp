/* USA MonsterRamMP class callback, 100 bytes, locally exact.
 * Shares the initialization sequence of the accepted MonsterRam callback.
 * Reopen with the common class-record ABI and verified call and data bindings.
 */
typedef struct {
    char pad0[0x1C];
    unsigned int f1c;
    char pad20[0x124 - 0x20];
    unsigned int f124;
} Rec;

extern Rec D_0024E3C0;
extern int D_001BEF5C;
extern unsigned int D_002E5710;
extern int func_0E9F70(unsigned int value);
extern void func_065098(void);

void func_155E00(void *class_record)
{
    D_001BEF5C = func_0E9F70((D_0024E3C0.f124 << 16) | 0x700030D9u);
    func_065098();
    D_002E5710 = (D_0024E3C0.f1c << 16) | 0xC0007044u;
}
