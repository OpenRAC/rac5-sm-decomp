/* RAC5 role
 * Symbol: func_0AA090
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001CC650, and one texture each from
 *   the packs 0x7C and 0x7D. D_001CCA88 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001E2240 and the allocation the source path HUD/hud.cpp at D_001E2258.
 *   func_0A7BF0 relocates a loaded module and func_09D530 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0AA090; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0AA090 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001CCA88;
extern void *D_001CCC48;
extern char D_001E2240[];
extern char D_001E20F8[];
extern char D_001E2258[];
extern LoadStatus D_002E9670;
extern unsigned char D_001CCDCE;
extern unsigned char D_001CCDCF;
extern char D_001C7E50[];
extern char *D_001CCA80;
extern int D_002E9678[];
extern int D_001CC650[];
extern int D_001CCA58;
extern char *D_001CCA78[];
extern int D_001CCA50;
extern int D_001CCA54;

extern int func_1100A8(char *name, char *mode);
extern void *func_1067A0(int size, int zero, char *file, int line);
extern int func_110258(void *dst, unsigned int size, int count, int file);
extern int func_1103B0(int file);
extern LoadStatus func_0A7BF0(void *module);
extern char *func_11FFB8(unsigned int id, int type);
extern int func_127890(int *pack, char *data);
extern int func_127640(int *pack);
extern char *func_1274D8(int *pack, int index);
extern int func_09D530(char *data, int flags, int a, int b, int c, int d);
extern int func_09CFF8(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0AA090(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001CCA88 = 1;
    do {
        D_001CCA88 = 1;
        file = func_1100A8(D_001E2240, D_001E20F8);
        if (file) {
            if (D_001CCC48 == 0)
                D_001CCC48 = func_1067A0(0x25000, 0, D_001E2258, 0x1A21);
            func_110258(D_001CCC48, 0x25000, 1, file);
            func_1103B0(file);
        }
        D_001CCA88 = file ? D_001CCA88 != 0 : 0;
    } while (!D_001CCA88);
    memset(&D_002E9670, 0, sizeof(LoadStatus));
    D_002E9670 = func_0A7BF0(D_001CCC48);
    if (D_001CCDCE == 0) {
        memset(D_001C7E50, 0, 0x4800);
        icons = func_11FFB8(0x7B, 0xB);
        if (icons)
            D_001CCA80 = icons + 0xC0;
        if (D_001CCA80) {
            func_127890(D_002E9678, D_001CCA80);
            count = func_127640(D_002E9678);
            for (i = 1; i <= count; i++)
                D_001CC650[i] = func_09D530(func_1274D8(D_002E9678, i), 0x2000, 1, 1, 0, 0);
            D_001CCA58 = D_001CC650[2];
        }
        D_001CCA88 = icons ? D_001CCA88 != 0 : 0;
    }
    if (D_001CCDCF == 0) {
        D_001CCDCF = 1;
        pack = func_11FFB8(0x7C, 0xB);
        if (pack)
            D_001CCA78[0] = pack + 0xC0;
        if (D_001CCA78[0]) {
            scratch0 = 0;
            D_001CCA50 = func_09CFF8(D_001CCA78[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_11FFB8(0x7D, 0xB);
        if (pack)
            D_001CCA78[1] = pack + 0xC0;
        if (D_001CCA78[1]) {
            scratch1 = 0;
            D_001CCA54 = func_09CFF8(D_001CCA78[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001CCA88 = pack ? D_001CCA88 != 0 : 0;
    }
}
