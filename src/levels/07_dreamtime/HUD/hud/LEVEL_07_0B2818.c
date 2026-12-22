/* RAC5 role
 * Symbol: func_0B2818
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_0020FCD0, and one texture each from
 *   the packs 0x7C and 0x7D. D_00210108 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_002261C0 and the allocation the source path HUD/hud.cpp at D_002261D8.
 *   func_0B0378 relocates a loaded module and func_0A5CB8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B2818; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B2818 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_00210108;
extern void *D_002102C8;
extern char D_002261C0[];
extern char D_00226078[];
extern char D_002261D8[];
extern LoadStatus D_003330B0;
extern unsigned char D_0021044E;
extern unsigned char D_0021044F;
extern char D_0020B4D0[];
extern char *D_00210100;
extern int D_003330B8[];
extern int D_0020FCD0[];
extern int D_002100D8;
extern char *D_002100F8[];
extern int D_002100D0;
extern int D_002100D4;

extern int func_11CE90(char *name, char *mode);
extern void *func_1127F0(int size, int zero, char *file, int line);
extern int func_11D040(void *dst, unsigned int size, int count, int file);
extern int func_11D198(int file);
extern LoadStatus func_0B0378(void *module);
extern char *func_12D4B8(unsigned int id, int type);
extern int func_134D90(int *pack, char *data);
extern int func_134B40(int *pack);
extern char *func_1349D8(int *pack, int index);
extern int func_0A5CB8(char *data, int flags, int a, int b, int c, int d);
extern int func_0A5780(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0B2818(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_00210108 = 1;
    do {
        D_00210108 = 1;
        file = func_11CE90(D_002261C0, D_00226078);
        if (file) {
            if (D_002102C8 == 0)
                D_002102C8 = func_1127F0(0x25000, 0, D_002261D8, 0x1A21);
            func_11D040(D_002102C8, 0x25000, 1, file);
            func_11D198(file);
        }
        D_00210108 = file ? D_00210108 != 0 : 0;
    } while (!D_00210108);
    memset(&D_003330B0, 0, sizeof(LoadStatus));
    D_003330B0 = func_0B0378(D_002102C8);
    if (D_0021044E == 0) {
        memset(D_0020B4D0, 0, 0x4800);
        icons = func_12D4B8(0x7B, 0xB);
        if (icons)
            D_00210100 = icons + 0xC0;
        if (D_00210100) {
            func_134D90(D_003330B8, D_00210100);
            count = func_134B40(D_003330B8);
            for (i = 1; i <= count; i++)
                D_0020FCD0[i] = func_0A5CB8(func_1349D8(D_003330B8, i), 0x2000, 1, 1, 0, 0);
            D_002100D8 = D_0020FCD0[2];
        }
        D_00210108 = icons ? D_00210108 != 0 : 0;
    }
    if (D_0021044F == 0) {
        D_0021044F = 1;
        pack = func_12D4B8(0x7C, 0xB);
        if (pack)
            D_002100F8[0] = pack + 0xC0;
        if (D_002100F8[0]) {
            scratch0 = 0;
            D_002100D0 = func_0A5780(D_002100F8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_12D4B8(0x7D, 0xB);
        if (pack)
            D_002100F8[1] = pack + 0xC0;
        if (D_002100F8[1]) {
            scratch1 = 0;
            D_002100D4 = func_0A5780(D_002100F8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_00210108 = pack ? D_00210108 != 0 : 0;
    }
}
