/* RAC5 role
 * Symbol: func_0B7128
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_00210990, and one texture each from
 *   the packs 0x7C and 0x7D. D_00210DC8 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_00226440 and the allocation the source path HUD/hud.cpp at D_00226458.
 *   func_0B4C88 relocates a loaded module and func_0AA5C8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0B7128; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0B7128 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_00210DC8;
extern void *D_00210F88;
extern char D_00226440[];
extern char D_002262F8[];
extern char D_00226458[];
extern LoadStatus D_00334CB0;
extern unsigned char D_0021110E;
extern unsigned char D_0021110F;
extern char D_0020C190[];
extern char *D_00210DC0;
extern int D_00334CB8[];
extern int D_00210990[];
extern int D_00210D98;
extern char *D_00210DB8[];
extern int D_00210D90;
extern int D_00210D94;

extern int func_120188(char *name, char *mode);
extern void *func_115AE8(int size, int zero, char *file, int line);
extern int func_120338(void *dst, unsigned int size, int count, int file);
extern int func_120490(int file);
extern LoadStatus func_0B4C88(void *module);
extern char *func_130868(unsigned int id, int type);
extern int func_138140(int *pack, char *data);
extern int func_137EF0(int *pack);
extern char *func_137D88(int *pack, int index);
extern int func_0AA5C8(char *data, int flags, int a, int b, int c, int d);
extern int func_0AA090(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0B7128(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_00210DC8 = 1;
    do {
        D_00210DC8 = 1;
        file = func_120188(D_00226440, D_002262F8);
        if (file) {
            if (D_00210F88 == 0)
                D_00210F88 = func_115AE8(0x25000, 0, D_00226458, 0x1A21);
            func_120338(D_00210F88, 0x25000, 1, file);
            func_120490(file);
        }
        D_00210DC8 = file ? D_00210DC8 != 0 : 0;
    } while (!D_00210DC8);
    memset(&D_00334CB0, 0, sizeof(LoadStatus));
    D_00334CB0 = func_0B4C88(D_00210F88);
    if (D_0021110E == 0) {
        memset(D_0020C190, 0, 0x4800);
        icons = func_130868(0x7B, 0xB);
        if (icons)
            D_00210DC0 = icons + 0xC0;
        if (D_00210DC0) {
            func_138140(D_00334CB8, D_00210DC0);
            count = func_137EF0(D_00334CB8);
            for (i = 1; i <= count; i++)
                D_00210990[i] = func_0AA5C8(func_137D88(D_00334CB8, i), 0x2000, 1, 1, 0, 0);
            D_00210D98 = D_00210990[2];
        }
        D_00210DC8 = icons ? D_00210DC8 != 0 : 0;
    }
    if (D_0021110F == 0) {
        D_0021110F = 1;
        pack = func_130868(0x7C, 0xB);
        if (pack)
            D_00210DB8[0] = pack + 0xC0;
        if (D_00210DB8[0]) {
            scratch0 = 0;
            D_00210D90 = func_0AA090(D_00210DB8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_130868(0x7D, 0xB);
        if (pack)
            D_00210DB8[1] = pack + 0xC0;
        if (D_00210DB8[1]) {
            scratch1 = 0;
            D_00210D94 = func_0AA090(D_00210DB8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_00210DC8 = pack ? D_00210DC8 != 0 : 0;
    }
}
