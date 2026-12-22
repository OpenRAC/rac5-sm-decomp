/* RAC5 role
 * Symbol: func_0B5A68
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_00214E90, and one texture each from
 *   the packs 0x7C and 0x7D. D_002152C8 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_0022AE40 and the allocation the source path HUD/hud.cpp at D_0022AE58.
 *   func_0B35C8 relocates a loaded module and func_0A8EC8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B5A68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B5A68 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_002152C8;
extern void *D_00215488;
extern char D_0022AE40[];
extern char D_0022ACF8[];
extern char D_0022AE58[];
extern LoadStatus D_00337FB0;
extern unsigned char D_0021560E;
extern unsigned char D_0021560F;
extern char D_00210690[];
extern char *D_002152C0;
extern int D_00337FB8[];
extern int D_00214E90[];
extern int D_00215298;
extern char *D_002152B8[];
extern int D_00215290;
extern int D_00215294;

extern int func_1253A8(char *name, char *mode);
extern void *func_11AD08(int size, int zero, char *file, int line);
extern int func_125558(void *dst, unsigned int size, int count, int file);
extern int func_1256B0(int file);
extern LoadStatus func_0B35C8(void *module);
extern char *func_136938(unsigned int id, int type);
extern int func_13E210(int *pack, char *data);
extern int func_13DFC0(int *pack);
extern char *func_13DE58(int *pack, int index);
extern int func_0A8EC8(char *data, int flags, int a, int b, int c, int d);
extern int func_0A8990(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0B5A68(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_002152C8 = 1;
    do {
        D_002152C8 = 1;
        file = func_1253A8(D_0022AE40, D_0022ACF8);
        if (file) {
            if (D_00215488 == 0)
                D_00215488 = func_11AD08(0x25000, 0, D_0022AE58, 0x1A21);
            func_125558(D_00215488, 0x25000, 1, file);
            func_1256B0(file);
        }
        D_002152C8 = file ? D_002152C8 != 0 : 0;
    } while (!D_002152C8);
    memset(&D_00337FB0, 0, sizeof(LoadStatus));
    D_00337FB0 = func_0B35C8(D_00215488);
    if (D_0021560E == 0) {
        memset(D_00210690, 0, 0x4800);
        icons = func_136938(0x7B, 0xB);
        if (icons)
            D_002152C0 = icons + 0xC0;
        if (D_002152C0) {
            func_13E210(D_00337FB8, D_002152C0);
            count = func_13DFC0(D_00337FB8);
            for (i = 1; i <= count; i++)
                D_00214E90[i] = func_0A8EC8(func_13DE58(D_00337FB8, i), 0x2000, 1, 1, 0, 0);
            D_00215298 = D_00214E90[2];
        }
        D_002152C8 = icons ? D_002152C8 != 0 : 0;
    }
    if (D_0021560F == 0) {
        D_0021560F = 1;
        pack = func_136938(0x7C, 0xB);
        if (pack)
            D_002152B8[0] = pack + 0xC0;
        if (D_002152B8[0]) {
            scratch0 = 0;
            D_00215290 = func_0A8990(D_002152B8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_136938(0x7D, 0xB);
        if (pack)
            D_002152B8[1] = pack + 0xC0;
        if (D_002152B8[1]) {
            scratch1 = 0;
            D_00215294 = func_0A8990(D_002152B8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_002152C8 = pack ? D_002152C8 != 0 : 0;
    }
}
