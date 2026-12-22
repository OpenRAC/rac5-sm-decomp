/* RAC5 role
 * Symbol: func_0A7588
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001CEDD0, and one texture each from
 *   the packs 0x7C and 0x7D. D_001CF208 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001E4640 and the allocation the source path HUD/hud.cpp at D_001E4658.
 *   func_0A50E8 relocates a loaded module and func_09A9F8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0A7588; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0A7588 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001CF208;
extern void *D_001CF3C8;
extern char D_001E4640[];
extern char D_001E44F8[];
extern char D_001E4658[];
extern LoadStatus D_002EEBF0;
extern unsigned char D_001CF54E;
extern unsigned char D_001CF54F;
extern char D_001CA5D0[];
extern char *D_001CF200;
extern int D_002EEBF8[];
extern int D_001CEDD0[];
extern int D_001CF1D8;
extern char *D_001CF1F8[];
extern int D_001CF1D0;
extern int D_001CF1D4;

extern int func_10B3A8(char *name, char *mode);
extern void *func_101FC8(int size, int zero, char *file, int line);
extern int func_10B558(void *dst, unsigned int size, int count, int file);
extern int func_10B6B0(int file);
extern LoadStatus func_0A50E8(void *module);
extern char *func_11B330(unsigned int id, int type);
extern int func_123508(int *pack, char *data);
extern int func_1232B8(int *pack);
extern char *func_123150(int *pack, int index);
extern int func_09A9F8(char *data, int flags, int a, int b, int c, int d);
extern int func_09A4C0(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0A7588(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001CF208 = 1;
    do {
        D_001CF208 = 1;
        file = func_10B3A8(D_001E4640, D_001E44F8);
        if (file) {
            if (D_001CF3C8 == 0)
                D_001CF3C8 = func_101FC8(0x25000, 0, D_001E4658, 0x1A21);
            func_10B558(D_001CF3C8, 0x25000, 1, file);
            func_10B6B0(file);
        }
        D_001CF208 = file ? D_001CF208 != 0 : 0;
    } while (!D_001CF208);
    memset(&D_002EEBF0, 0, sizeof(LoadStatus));
    D_002EEBF0 = func_0A50E8(D_001CF3C8);
    if (D_001CF54E == 0) {
        memset(D_001CA5D0, 0, 0x4800);
        icons = func_11B330(0x7B, 0xB);
        if (icons)
            D_001CF200 = icons + 0xC0;
        if (D_001CF200) {
            func_123508(D_002EEBF8, D_001CF200);
            count = func_1232B8(D_002EEBF8);
            for (i = 1; i <= count; i++)
                D_001CEDD0[i] = func_09A9F8(func_123150(D_002EEBF8, i), 0x2000, 1, 1, 0, 0);
            D_001CF1D8 = D_001CEDD0[2];
        }
        D_001CF208 = icons ? D_001CF208 != 0 : 0;
    }
    if (D_001CF54F == 0) {
        D_001CF54F = 1;
        pack = func_11B330(0x7C, 0xB);
        if (pack)
            D_001CF1F8[0] = pack + 0xC0;
        if (D_001CF1F8[0]) {
            scratch0 = 0;
            D_001CF1D0 = func_09A4C0(D_001CF1F8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_11B330(0x7D, 0xB);
        if (pack)
            D_001CF1F8[1] = pack + 0xC0;
        if (D_001CF1F8[1]) {
            scratch1 = 0;
            D_001CF1D4 = func_09A4C0(D_001CF1F8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001CF208 = pack ? D_001CF208 != 0 : 0;
    }
}
