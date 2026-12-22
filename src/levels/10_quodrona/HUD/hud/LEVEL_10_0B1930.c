/* RAC5 role
 * Symbol: func_0B1930
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_002049D0, and one texture each from
 *   the packs 0x7C and 0x7D. D_00204E08 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_0021A440 and the allocation the source path HUD/hud.cpp at D_0021A458.
 *   func_0AF490 relocates a loaded module and func_0A4DD0 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B1930; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B1930 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_00204E08;
extern void *D_00204FC8;
extern char D_0021A440[];
extern char D_0021A2F8[];
extern char D_0021A458[];
extern LoadStatus D_00326BB0;
extern unsigned char D_0020514E;
extern unsigned char D_0020514F;
extern char D_002001D0[];
extern char *D_00204E00;
extern int D_00326BB8[];
extern int D_002049D0[];
extern int D_00204DD8;
extern char *D_00204DF8[];
extern int D_00204DD0;
extern int D_00204DD4;

extern int func_118058(char *name, char *mode);
extern void *func_10D9B8(int size, int zero, char *file, int line);
extern int func_118208(void *dst, unsigned int size, int count, int file);
extern int func_118360(int file);
extern LoadStatus func_0AF490(void *module);
extern char *func_128318(unsigned int id, int type);
extern int func_12FBF0(int *pack, char *data);
extern int func_12F9A0(int *pack);
extern char *func_12F838(int *pack, int index);
extern int func_0A4DD0(char *data, int flags, int a, int b, int c, int d);
extern int func_0A4898(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0B1930(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_00204E08 = 1;
    do {
        D_00204E08 = 1;
        file = func_118058(D_0021A440, D_0021A2F8);
        if (file) {
            if (D_00204FC8 == 0)
                D_00204FC8 = func_10D9B8(0x25000, 0, D_0021A458, 0x1A21);
            func_118208(D_00204FC8, 0x25000, 1, file);
            func_118360(file);
        }
        D_00204E08 = file ? D_00204E08 != 0 : 0;
    } while (!D_00204E08);
    memset(&D_00326BB0, 0, sizeof(LoadStatus));
    D_00326BB0 = func_0AF490(D_00204FC8);
    if (D_0020514E == 0) {
        memset(D_002001D0, 0, 0x4800);
        icons = func_128318(0x7B, 0xB);
        if (icons)
            D_00204E00 = icons + 0xC0;
        if (D_00204E00) {
            func_12FBF0(D_00326BB8, D_00204E00);
            count = func_12F9A0(D_00326BB8);
            for (i = 1; i <= count; i++)
                D_002049D0[i] = func_0A4DD0(func_12F838(D_00326BB8, i), 0x2000, 1, 1, 0, 0);
            D_00204DD8 = D_002049D0[2];
        }
        D_00204E08 = icons ? D_00204E08 != 0 : 0;
    }
    if (D_0020514F == 0) {
        D_0020514F = 1;
        pack = func_128318(0x7C, 0xB);
        if (pack)
            D_00204DF8[0] = pack + 0xC0;
        if (D_00204DF8[0]) {
            scratch0 = 0;
            D_00204DD0 = func_0A4898(D_00204DF8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_128318(0x7D, 0xB);
        if (pack)
            D_00204DF8[1] = pack + 0xC0;
        if (D_00204DF8[1]) {
            scratch1 = 0;
            D_00204DD4 = func_0A4898(D_00204DF8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_00204E08 = pack ? D_00204E08 != 0 : 0;
    }
}
