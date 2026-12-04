/* USA LEVEL_01.REL [0x0AFC70, 0x0AFDA4).
 * pinned/gnu-ee-trial. Linked body 308 B, retail body 308 B.
 * 2 differing words, first difference +0x7C.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Find a natural source-level lifetime for the configuration-pointer reload after the
 * flush call. The two changed words select the same destination value through a
 * different base register.
 */
extern unsigned char D_001FBDF4;
extern int D_001FBDF0;
extern unsigned int D_0031D5A0[];
extern unsigned int D_0031D6A8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001F3FAC;

extern void func_0AFC30(void);
extern void func_0A9638(void);
extern void func_0D6D90(int, int);
extern void func_0D7B00(int, int);
extern void func_0A5F78(void);
extern void func_0B5400(void *);
extern void func_0B3510(void);
extern int func_0A6B20(int, float *);
extern void func_0A66A0(void);
extern int func_0A69A0(unsigned int);
extern int func_0A69B8(void);
extern void func_0CA040(void);
extern void func_0B6EC0(void);
extern void func_0B21E8(void);
extern void func_0B2650(void);
extern void func_0B59D8(void);
extern void func_0B4DE0(void);
extern void func_0D66E8(void);
extern void func_0D7660(void);
extern void func_0B2928(void);
extern void func_0B3198(void);
extern void func_0B66A0(void);
extern void func_0B1470(void);
extern void func_0B5CC8(void);
extern void func_0DB198(void);
extern void func_1318D0(unsigned int *);

void func_0AFC70(char *position)
{
    func_0AFC30();
    func_0A9638();
    func_0D6D90(240, 136);
    func_0D7B00(240, 136);
    func_0A5F78();
    D_001FBDF0 = 0;
    D_001FBDF4 = 0;
    func_0B5400(0);
    func_0B3510();
    func_0A6B20(D_001F3FAC->resource, (float *)position);
    func_0A66A0();
    if (!func_0A69A0(D_001F3FAC->resource))
        func_0A69B8();
    func_0CA040();
    func_0B6EC0();
    func_0B21E8();
    func_0B2650();
    func_0B59D8();
    func_0B4DE0();
    func_0D66E8();
    func_0D7660();
    func_0B2928();
    func_0B3198();
    func_0B66A0();
    func_0B1470();
    func_0B5CC8();
    func_0DB198();
    func_1318D0(D_0031D5A0);
    func_1318D0(D_0031D6A8);
}
