/* RAC5 role
 * Symbol: func_0ADAC8
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001E57D0, and one texture each from
 *   the packs 0x7C and 0x7D. D_001E5C08 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001FB0C0 and the allocation the source path HUD/hud.cpp at D_001FB0D8.
 *   func_0AB628 relocates a loaded module and func_0A0F68 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0ADAC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0ADAC8 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001E5C08;
extern void *D_001E5DC8;
extern char D_001FB0C0[];
extern char D_001FAF78[];
extern char D_001FB0D8[];
extern LoadStatus D_00304F30;
extern unsigned char D_001E5F4E;
extern unsigned char D_001E5F4F;
extern char D_001E0FD0[];
extern char *D_001E5C00;
extern int D_00304F38[];
extern int D_001E57D0[];
extern int D_001E5BD8;
extern char *D_001E5BF8[];
extern int D_001E5BD0;
extern int D_001E5BD4;

extern int func_113230(char *name, char *mode);
extern void *func_108B90(int size, int zero, char *file, int line);
extern int func_1133E0(void *dst, unsigned int size, int count, int file);
extern int func_113538(int file);
extern LoadStatus func_0AB628(void *module);
extern char *func_123450(unsigned int id, int type);
extern int func_12AD28(int *pack, char *data);
extern int func_12AAD8(int *pack);
extern char *func_12A970(int *pack, int index);
extern int func_0A0F68(char *data, int flags, int a, int b, int c, int d);
extern int func_0A0A30(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0ADAC8(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001E5C08 = 1;
    do {
        D_001E5C08 = 1;
        file = func_113230(D_001FB0C0, D_001FAF78);
        if (file) {
            if (D_001E5DC8 == 0)
                D_001E5DC8 = func_108B90(0x25000, 0, D_001FB0D8, 0x1A21);
            func_1133E0(D_001E5DC8, 0x25000, 1, file);
            func_113538(file);
        }
        D_001E5C08 = file ? D_001E5C08 != 0 : 0;
    } while (!D_001E5C08);
    memset(&D_00304F30, 0, sizeof(LoadStatus));
    D_00304F30 = func_0AB628(D_001E5DC8);
    if (D_001E5F4E == 0) {
        memset(D_001E0FD0, 0, 0x4800);
        icons = func_123450(0x7B, 0xB);
        if (icons)
            D_001E5C00 = icons + 0xC0;
        if (D_001E5C00) {
            func_12AD28(D_00304F38, D_001E5C00);
            count = func_12AAD8(D_00304F38);
            for (i = 1; i <= count; i++)
                D_001E57D0[i] = func_0A0F68(func_12A970(D_00304F38, i), 0x2000, 1, 1, 0, 0);
            D_001E5BD8 = D_001E57D0[2];
        }
        D_001E5C08 = icons ? D_001E5C08 != 0 : 0;
    }
    if (D_001E5F4F == 0) {
        D_001E5F4F = 1;
        pack = func_123450(0x7C, 0xB);
        if (pack)
            D_001E5BF8[0] = pack + 0xC0;
        if (D_001E5BF8[0]) {
            scratch0 = 0;
            D_001E5BD0 = func_0A0A30(D_001E5BF8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_123450(0x7D, 0xB);
        if (pack)
            D_001E5BF8[1] = pack + 0xC0;
        if (D_001E5BF8[1]) {
            scratch1 = 0;
            D_001E5BD4 = func_0A0A30(D_001E5BF8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001E5C08 = pack ? D_001E5C08 != 0 : 0;
    }
}
