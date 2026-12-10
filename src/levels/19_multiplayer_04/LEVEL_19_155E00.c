/* USA LEVEL_19.REL copy of the accepted LEVEL_08.REL source src/levels/08_dayni_moon/LEVEL_08_1C26F0.c
   (LEVEL_08.REL 0x1C26F0), placed at 0x155E00..+100. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_08:0x1C26F0 -- stores the lookup result for a packed id, refreshes, then stores a second packed id built from another field of the same record. */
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

void func_1C26F0(void)
{
    D_001BEF5C = func_0E9F70((D_0024E3C0.f124 << 16) | 0x700030D9u);
    func_065098();
    D_002E5710 = (D_0024E3C0.f1c << 16) | 0xC0007044u;
}
