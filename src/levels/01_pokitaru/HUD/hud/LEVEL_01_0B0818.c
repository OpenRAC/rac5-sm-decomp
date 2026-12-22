/* RAC5 role
 * Symbol: func_0B0818
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001FB9D0, and one texture each from
 *   the packs 0x7C and 0x7D. D_001FBE08 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_002114C0 and the allocation the source path HUD/hud.cpp at D_002114D8.
 *   func_0AE378 relocates a loaded module and func_0A3CB8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B0818; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B0818 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001FBE08;
extern void *D_001FBFC8;
extern char D_002114C0[];
extern char D_00211378[];
extern char D_002114D8[];
extern LoadStatus D_0031D7B0;
extern unsigned char D_001FC14E;
extern unsigned char D_001FC14F;
extern char D_001F71D0[];
extern char *D_001FBE00;
extern int D_0031D7B8[];
extern int D_001FB9D0[];
extern int D_001FBDD8;
extern char *D_001FBDF8[];
extern int D_001FBDD0;
extern int D_001FBDD4;

extern int func_119E40(char *name, char *mode);
extern void *func_10F7A0(int size, int zero, char *file, int line);
extern int func_119FF0(void *dst, unsigned int size, int count, int file);
extern int func_11A148(int file);
extern LoadStatus func_0AE378(void *module);
extern char *func_12A4B8(unsigned int id, int type);
extern int func_131D90(int *pack, char *data);
extern int func_131B40(int *pack);
extern char *func_1319D8(int *pack, int index);
extern int func_0A3CB8(char *data, int flags, int a, int b, int c, int d);
extern int func_0A3780(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0B0818(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001FBE08 = 1;
    do {
        D_001FBE08 = 1;
        file = func_119E40(D_002114C0, D_00211378);
        if (file) {
            if (D_001FBFC8 == 0)
                D_001FBFC8 = func_10F7A0(0x25000, 0, D_002114D8, 0x1A21);
            func_119FF0(D_001FBFC8, 0x25000, 1, file);
            func_11A148(file);
        }
        D_001FBE08 = file ? D_001FBE08 != 0 : 0;
    } while (!D_001FBE08);
    memset(&D_0031D7B0, 0, sizeof(LoadStatus));
    D_0031D7B0 = func_0AE378(D_001FBFC8);
    if (D_001FC14E == 0) {
        memset(D_001F71D0, 0, 0x4800);
        icons = func_12A4B8(0x7B, 0xB);
        if (icons)
            D_001FBE00 = icons + 0xC0;
        if (D_001FBE00) {
            func_131D90(D_0031D7B8, D_001FBE00);
            count = func_131B40(D_0031D7B8);
            for (i = 1; i <= count; i++)
                D_001FB9D0[i] = func_0A3CB8(func_1319D8(D_0031D7B8, i), 0x2000, 1, 1, 0, 0);
            D_001FBDD8 = D_001FB9D0[2];
        }
        D_001FBE08 = icons ? D_001FBE08 != 0 : 0;
    }
    if (D_001FC14F == 0) {
        D_001FC14F = 1;
        pack = func_12A4B8(0x7C, 0xB);
        if (pack)
            D_001FBDF8[0] = pack + 0xC0;
        if (D_001FBDF8[0]) {
            scratch0 = 0;
            D_001FBDD0 = func_0A3780(D_001FBDF8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_12A4B8(0x7D, 0xB);
        if (pack)
            D_001FBDF8[1] = pack + 0xC0;
        if (D_001FBDF8[1]) {
            scratch1 = 0;
            D_001FBDD4 = func_0A3780(D_001FBDF8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001FBE08 = pack ? D_001FBE08 != 0 : 0;
    }
}
