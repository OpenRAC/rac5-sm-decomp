/* RAC5 role
 * Symbol: func_0896E8
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_0010C070, and one texture each from
 *   the packs 0x7C and 0x7D. D_0010C4A8 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_00127270 and the allocation the source path HUD/hud.cpp at D_00127288.
 *   func_087160 relocates a loaded module and func_07D520 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0896E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0896E8 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_0010C4A8;
extern void *D_0010C668;
extern char D_00127270[];
extern char D_00127128[];
extern char D_00127288[];
extern LoadStatus D_0018F300;
extern unsigned char D_0010C86E;
extern unsigned char D_0010C86F;
extern char D_00107870[];
extern char *D_0010C4A0;
extern int D_0018F308[];
extern int D_0010C070[];
extern int D_0010C478;
extern char *D_0010C498[];
extern int D_0010C470;
extern int D_0010C474;

extern int func_0D3390(char *name, char *mode);
extern void *func_0CA598(int size, int zero, char *file, int line);
extern int func_0D3540(void *dst, unsigned int size, int count, int file);
extern int func_0D3698(int file);
extern LoadStatus func_087160(void *module);
extern char *func_0DF030(unsigned int id, int type);
extern int func_0E19F8(int *pack, char *data);
extern int func_0E17A8(int *pack);
extern char *func_0E1640(int *pack, int index);
extern int func_07D520(char *data, int flags, int a, int b, int c, int d);
extern int func_07CFE8(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0896E8(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_0010C4A8 = 1;
    do {
        D_0010C4A8 = 1;
        file = func_0D3390(D_00127270, D_00127128);
        if (file) {
            if (D_0010C668 == 0)
                D_0010C668 = func_0CA598(0x25000, 0, D_00127288, 0x1A21);
            func_0D3540(D_0010C668, 0x25000, 1, file);
            func_0D3698(file);
        }
        D_0010C4A8 = file ? D_0010C4A8 != 0 : 0;
    } while (!D_0010C4A8);
    memset(&D_0018F300, 0, sizeof(LoadStatus));
    D_0018F300 = func_087160(D_0010C668);
    if (D_0010C86E == 0) {
        memset(D_00107870, 0, 0x4800);
        icons = func_0DF030(0x7B, 0xB);
        if (icons)
            D_0010C4A0 = icons + 0xC0;
        if (D_0010C4A0) {
            func_0E19F8(D_0018F308, D_0010C4A0);
            count = func_0E17A8(D_0018F308);
            for (i = 1; i <= count; i++)
                D_0010C070[i] = func_07D520(func_0E1640(D_0018F308, i), 0x2000, 1, 1, 0, 0);
            D_0010C478 = D_0010C070[2];
        }
        D_0010C4A8 = icons ? D_0010C4A8 != 0 : 0;
    }
    if (D_0010C86F == 0) {
        D_0010C86F = 1;
        pack = func_0DF030(0x7C, 0xB);
        if (pack)
            D_0010C498[0] = pack + 0xC0;
        if (D_0010C498[0]) {
            scratch0 = 0;
            D_0010C470 = func_07CFE8(D_0010C498[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_0DF030(0x7D, 0xB);
        if (pack)
            D_0010C498[1] = pack + 0xC0;
        if (D_0010C498[1]) {
            scratch1 = 0;
            D_0010C474 = func_07CFE8(D_0010C498[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_0010C4A8 = pack ? D_0010C4A8 != 0 : 0;
    }
}
