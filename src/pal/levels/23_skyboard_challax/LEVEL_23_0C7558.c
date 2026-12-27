/* RAC5 role
 * Symbol: func_0C7558
 * Name: OpenVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Fills the vendor list, starts the opening slide and prepares the text panel
 *   from rectangle 0x2BC.
 * Evidence: func_0C7668 builds the rows and func_0C7CF0 selects the record keys.
 *   D_001D689C starts at zero for func_0C5FD0.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C82D0
 */
typedef struct {
    char pad0[0x20];
    unsigned int flags;
    char pad24[0x15];
    unsigned char b39;
} Panel;

extern int D_001D79A8;
extern int D_001D6888;
extern char D_001D6899;
extern int D_001D689C;
extern unsigned int D_001D68A0;
extern Panel D_002FDE48;

extern void func_027C18(void);
extern int func_0ACDE8(int a);
extern void func_0AC1C8(void *value);
extern void func_0CDB60(int a);
extern void func_0C7668(void);
extern void func_0C7CF0(void);
extern void func_0A5478(int id, void *buf, float v);
extern int func_09F3F0(void *buf);
extern int func_09F420(void *buf);
extern int func_09F450(void *buf);
extern int func_09F508(void *buf);
extern void func_0A2150(Panel *p, short a, short b, short c, short d, unsigned int e);

void func_0C7558(void)
{
    int buf[4];
    short a, b, c, d;
    Panel *p;

    func_0ACDE8(6);
    D_001D79A8 = 0;
    func_0AC1C8((void *)1);
    func_0CDB60(1);
    func_0C7668();
    D_001D6899 = 0;
    D_001D6888 = 1;
    D_001D689C = 0;
    func_0C7CF0();
    D_001D68A0 = 0xFFFFFFFF;
    func_0A5478(0x2BC, buf, 0.0f);
    p = &D_002FDE48;
    a = func_09F3F0(buf);
    b = func_09F420(buf);
    c = func_09F450(buf);
    d = func_09F508(buf);
    func_0A2150(p, a, b, c, d, 0x40602020);
    p->flags |= 0x840;
    p->b39 = 0;
}
