/* RAC5 role
 * Symbol: func_09EFF0
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001A9990, and one texture each from
 *   the packs 0x7C and 0x7D. D_001A9DC8 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001C61F0 and the allocation the source path HUD/hud.cpp at D_001C6208.
 *   func_09CA68 relocates a loaded module and func_092E28 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x09EFF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x09EFF0 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001A9DC8;
extern void *D_001A9F88;
extern char D_001C61F0[];
extern char D_001C60A8[];
extern char D_001C6208[];
extern LoadStatus D_0026BAC0;
extern unsigned char D_001AA18E;
extern unsigned char D_001AA18F;
extern char D_001A5190[];
extern char *D_001A9DC0;
extern int D_0026BAC8[];
extern int D_001A9990[];
extern int D_001A9D98;
extern char *D_001A9DB8[];
extern int D_001A9D90;
extern int D_001A9D94;

extern int func_0FA530(char *name, char *mode);
extern void *func_0F03B8(int size, int zero, char *file, int line);
extern int func_0FA6E0(void *dst, unsigned int size, int count, int file);
extern int func_0FA838(int file);
extern LoadStatus func_09CA68(void *module);
extern char *func_1072E8(unsigned int id, int type);
extern int func_10EC10(int *pack, char *data);
extern int func_10E9C0(int *pack);
extern char *func_10E858(int *pack, int index);
extern int func_092E28(char *data, int flags, int a, int b, int c, int d);
extern int func_0928F0(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_09EFF0(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001A9DC8 = 1;
    do {
        D_001A9DC8 = 1;
        file = func_0FA530(D_001C61F0, D_001C60A8);
        if (file) {
            if (D_001A9F88 == 0)
                D_001A9F88 = func_0F03B8(0x25000, 0, D_001C6208, 0x1A21);
            func_0FA6E0(D_001A9F88, 0x25000, 1, file);
            func_0FA838(file);
        }
        D_001A9DC8 = file ? D_001A9DC8 != 0 : 0;
    } while (!D_001A9DC8);
    memset(&D_0026BAC0, 0, sizeof(LoadStatus));
    D_0026BAC0 = func_09CA68(D_001A9F88);
    if (D_001AA18E == 0) {
        memset(D_001A5190, 0, 0x4800);
        icons = func_1072E8(0x7B, 0xB);
        if (icons)
            D_001A9DC0 = icons + 0xC0;
        if (D_001A9DC0) {
            func_10EC10(D_0026BAC8, D_001A9DC0);
            count = func_10E9C0(D_0026BAC8);
            for (i = 1; i <= count; i++)
                D_001A9990[i] = func_092E28(func_10E858(D_0026BAC8, i), 0x2000, 1, 1, 0, 0);
            D_001A9D98 = D_001A9990[2];
        }
        D_001A9DC8 = icons ? D_001A9DC8 != 0 : 0;
    }
    if (D_001AA18F == 0) {
        D_001AA18F = 1;
        pack = func_1072E8(0x7C, 0xB);
        if (pack)
            D_001A9DB8[0] = pack + 0xC0;
        if (D_001A9DB8[0]) {
            scratch0 = 0;
            D_001A9D90 = func_0928F0(D_001A9DB8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_1072E8(0x7D, 0xB);
        if (pack)
            D_001A9DB8[1] = pack + 0xC0;
        if (D_001A9DB8[1]) {
            scratch1 = 0;
            D_001A9D94 = func_0928F0(D_001A9DB8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001A9DC8 = pack ? D_001A9DC8 != 0 : 0;
    }
}
