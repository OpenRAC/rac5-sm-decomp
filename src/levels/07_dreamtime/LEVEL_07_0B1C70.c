/* USA LEVEL_07.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B1C70. Calls and data
   use this module's local addresses. */
extern unsigned char D_002100F4;
extern int D_002100F0;
extern unsigned int D_00332EA0[];
extern unsigned int D_00332FA8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_002082AC;

extern void func_0B1C30(void);
extern void func_0AB638(void);
extern void func_0D8DF0(int, int);
extern void func_0D9B60(int, int);
extern void func_0A7F78(void);
extern void func_0B7460(void *);
extern void func_0B5570(void);
extern int func_0A8B20(int, float *);
extern int func_0A86A0(void);
extern int func_0A89A0(unsigned int);
extern int func_0A89B8(void);
extern void func_0CC0A0(void);
extern void func_0B8F20(void);
extern void func_0B41E8(void);
extern void func_0B46B0(void);
extern void func_0B7A38(void);
extern void func_0B6E40(void);
extern void func_0D8748(void);
extern void func_0D96C0(void);
extern void func_0B4988(void);
extern void func_0B51F8(void);
extern void func_0B8700(void);
extern void func_0B3470(void);
extern void func_0B7D28(void);
extern void func_0DD1F8(void);
extern void func_1348D0(unsigned int *);

void func_0AFC70(char *position)
{
    func_0B1C30();
    func_0AB638();
    func_0D8DF0(240, 136);
    func_0D9B60(240, 136);
    func_0A7F78();
    D_002100F0 = 0;
    D_002100F4 = 0;
    func_0B7460(0);
    func_0B5570();
    func_0A8B20(D_002082AC->resource, (float *)position);
    func_0A86A0();
    if (!func_0A89A0(D_002082AC->resource))
        func_0A89B8();
    func_0CC0A0();
    func_0B8F20();
    func_0B41E8();
    func_0B46B0();
    func_0B7A38();
    func_0B6E40();
    func_0D8748();
    func_0D96C0();
    func_0B4988();
    func_0B51F8();
    func_0B8700();
    func_0B3470();
    func_0B7D28();
    func_0DD1F8();
    func_1348D0(D_00332EA0);
    func_1348D0(D_00332FA8);
}
