/* RAC5 role
 * Symbol: func_0AEDD8
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001EAD50, and one texture each from
 *   the packs 0x7C and 0x7D. D_001EB188 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_002003C0 and the allocation the source path HUD/hud.cpp at D_002003D8.
 *   func_0AC938 relocates a loaded module and func_0A2278 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0AEDD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0AEDD8 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001EB188;
extern void *D_001EB348;
extern char D_002003C0[];
extern char D_00200278[];
extern char D_002003D8[];
extern LoadStatus D_00309670;
extern unsigned char D_001EB4CE;
extern unsigned char D_001EB4CF;
extern char D_001E6550[];
extern char *D_001EB180;
extern int D_00309678[];
extern int D_001EAD50[];
extern int D_001EB158;
extern char *D_001EB178[];
extern int D_001EB150;
extern int D_001EB154;

extern int func_115E60(char *name, char *mode);
extern void *func_10BBE0(int size, int zero, char *file, int line);
extern int func_116010(void *dst, unsigned int size, int count, int file);
extern int func_116168(int file);
extern LoadStatus func_0AC938(void *module);
extern char *func_125E30(unsigned int id, int type);
extern int func_12D708(int *pack, char *data);
extern int func_12D4B8(int *pack);
extern char *func_12D350(int *pack, int index);
extern int func_0A2278(char *data, int flags, int a, int b, int c, int d);
extern int func_0A1D40(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0AEDD8(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001EB188 = 1;
    do {
        D_001EB188 = 1;
        file = func_115E60(D_002003C0, D_00200278);
        if (file) {
            if (D_001EB348 == 0)
                D_001EB348 = func_10BBE0(0x25000, 0, D_002003D8, 0x1A21);
            func_116010(D_001EB348, 0x25000, 1, file);
            func_116168(file);
        }
        D_001EB188 = file ? D_001EB188 != 0 : 0;
    } while (!D_001EB188);
    memset(&D_00309670, 0, sizeof(LoadStatus));
    D_00309670 = func_0AC938(D_001EB348);
    if (D_001EB4CE == 0) {
        memset(D_001E6550, 0, 0x4800);
        icons = func_125E30(0x7B, 0xB);
        if (icons)
            D_001EB180 = icons + 0xC0;
        if (D_001EB180) {
            func_12D708(D_00309678, D_001EB180);
            count = func_12D4B8(D_00309678);
            for (i = 1; i <= count; i++)
                D_001EAD50[i] = func_0A2278(func_12D350(D_00309678, i), 0x2000, 1, 1, 0, 0);
            D_001EB158 = D_001EAD50[2];
        }
        D_001EB188 = icons ? D_001EB188 != 0 : 0;
    }
    if (D_001EB4CF == 0) {
        D_001EB4CF = 1;
        pack = func_125E30(0x7C, 0xB);
        if (pack)
            D_001EB178[0] = pack + 0xC0;
        if (D_001EB178[0]) {
            scratch0 = 0;
            D_001EB150 = func_0A1D40(D_001EB178[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_125E30(0x7D, 0xB);
        if (pack)
            D_001EB178[1] = pack + 0xC0;
        if (D_001EB178[1]) {
            scratch1 = 0;
            D_001EB154 = func_0A1D40(D_001EB178[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001EB188 = pack ? D_001EB188 != 0 : 0;
    }
}
