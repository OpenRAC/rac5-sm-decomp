/* RAC5 role
 * Symbol: func_09E000
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001AAE10, and one texture each from
 *   the packs 0x7C and 0x7D. D_001AB248 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001C7770 and the allocation the source path HUD/hud.cpp at D_001C7788.
 *   func_09BA78 relocates a loaded module and func_091E38 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x09E000; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x09E000 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001AB248;
extern void *D_001AB408;
extern char D_001C7770[];
extern char D_001C7628[];
extern char D_001C7788[];
extern LoadStatus D_0026BE40;
extern unsigned char D_001AB60E;
extern unsigned char D_001AB60F;
extern char D_001A6610[];
extern char *D_001AB240;
extern int D_0026BE48[];
extern int D_001AAE10[];
extern int D_001AB218;
extern char *D_001AB238[];
extern int D_001AB210;
extern int D_001AB214;

extern int func_0F8D68(char *name, char *mode);
extern void *func_0EEBF0(int size, int zero, char *file, int line);
extern int func_0F8F18(void *dst, unsigned int size, int count, int file);
extern int func_0F9070(int file);
extern LoadStatus func_09BA78(void *module);
extern char *func_105F98(unsigned int id, int type);
extern int func_10D8C0(int *pack, char *data);
extern int func_10D670(int *pack);
extern char *func_10D508(int *pack, int index);
extern int func_091E38(char *data, int flags, int a, int b, int c, int d);
extern int func_091900(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_09E000(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001AB248 = 1;
    do {
        D_001AB248 = 1;
        file = func_0F8D68(D_001C7770, D_001C7628);
        if (file) {
            if (D_001AB408 == 0)
                D_001AB408 = func_0EEBF0(0x25000, 0, D_001C7788, 0x1A21);
            func_0F8F18(D_001AB408, 0x25000, 1, file);
            func_0F9070(file);
        }
        D_001AB248 = file ? D_001AB248 != 0 : 0;
    } while (!D_001AB248);
    memset(&D_0026BE40, 0, sizeof(LoadStatus));
    D_0026BE40 = func_09BA78(D_001AB408);
    if (D_001AB60E == 0) {
        memset(D_001A6610, 0, 0x4800);
        icons = func_105F98(0x7B, 0xB);
        if (icons)
            D_001AB240 = icons + 0xC0;
        if (D_001AB240) {
            func_10D8C0(D_0026BE48, D_001AB240);
            count = func_10D670(D_0026BE48);
            for (i = 1; i <= count; i++)
                D_001AAE10[i] = func_091E38(func_10D508(D_0026BE48, i), 0x2000, 1, 1, 0, 0);
            D_001AB218 = D_001AAE10[2];
        }
        D_001AB248 = icons ? D_001AB248 != 0 : 0;
    }
    if (D_001AB60F == 0) {
        D_001AB60F = 1;
        pack = func_105F98(0x7C, 0xB);
        if (pack)
            D_001AB238[0] = pack + 0xC0;
        if (D_001AB238[0]) {
            scratch0 = 0;
            D_001AB210 = func_091900(D_001AB238[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_105F98(0x7D, 0xB);
        if (pack)
            D_001AB238[1] = pack + 0xC0;
        if (D_001AB238[1]) {
            scratch1 = 0;
            D_001AB214 = func_091900(D_001AB238[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001AB248 = pack ? D_001AB248 != 0 : 0;
    }
}
