/* USA LEVEL_04.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B4EC0. Calls and data
   use this module's local addresses. */
extern unsigned char D_002152B4;
extern int D_002152B0;
extern unsigned int D_00337DA0[];
extern unsigned int D_00337EA8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_0020D12C;

extern void func_0B4E80(void);
extern void func_0AE888(void);
extern void func_0DC640(int, int);
extern void func_0DD3C0(int, int);
extern void func_0AB188(void);
extern void func_0BAAF0(void *);
extern void func_0B8C00(void);
extern int func_0ABD30(int, float *);
extern int func_0AB8B0(void);
extern int func_0ABBB0(unsigned int);
extern int func_0ABBC8(void);
extern void func_0CF858(void);
extern void func_0BC6C8(void);
extern void func_0B7688(void);
extern void func_0B7B98(void);
extern void func_0BB1E0(void);
extern void func_0BA4D0(void);
extern void func_0DBF90(void);
extern void func_0DCF20(void);
extern void func_0B7ED8(void);
extern void func_0B8888(void);
extern void func_0BBEA8(void);
extern void func_0B66C0(void);
extern void func_0BB4D0(void);
extern void func_0E0A58(void);
extern void func_13DD50(unsigned int *);

void func_0AFC70(char *position)
{
    func_0B4E80();
    func_0AE888();
    func_0DC640(240, 136);
    func_0DD3C0(240, 136);
    func_0AB188();
    D_002152B0 = 0;
    D_002152B4 = 0;
    func_0BAAF0(0);
    func_0B8C00();
    func_0ABD30(D_0020D12C->resource, (float *)position);
    func_0AB8B0();
    if (!func_0ABBB0(D_0020D12C->resource))
        func_0ABBC8();
    func_0CF858();
    func_0BC6C8();
    func_0B7688();
    func_0B7B98();
    func_0BB1E0();
    func_0BA4D0();
    func_0DBF90();
    func_0DCF20();
    func_0B7ED8();
    func_0B8888();
    func_0BBEA8();
    func_0B66C0();
    func_0BB4D0();
    func_0E0A58();
    func_13DD50(D_00337DA0);
    func_13DD50(D_00337EA8);
}
