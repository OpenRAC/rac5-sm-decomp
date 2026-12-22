/* RAC5 role
 * Symbol: func_09EE28
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_0015AD50, and one texture each from
 *   the packs 0x7C and 0x7D. D_0015B188 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_0016E940 and the allocation the source path HUD/hud.cpp at D_0016E958.
 *   func_09C988 relocates a loaded module and func_0922C8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x09EE28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x09EE28 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_0015B188;
extern void *D_0015B348;
extern char D_0016E940[];
extern char D_0016E7F8[];
extern char D_0016E958[];
extern LoadStatus D_00273370;
extern unsigned char D_0015B4CE;
extern unsigned char D_0015B4CF;
extern char D_00156550[];
extern char *D_0015B180;
extern int D_00273378[];
extern int D_0015AD50[];
extern int D_0015B158;
extern char *D_0015B178[];
extern int D_0015B150;
extern int D_0015B154;

extern int func_0F4300(char *name, char *mode);
extern void *func_0EB508(int size, int zero, char *file, int line);
extern int func_0F44B0(void *dst, unsigned int size, int count, int file);
extern int func_0F4608(int file);
extern LoadStatus func_09C988(void *module);
extern char *func_1010A8(unsigned int id, int type);
extern int func_109260(int *pack, char *data);
extern int func_109010(int *pack);
extern char *func_108EA8(int *pack, int index);
extern int func_0922C8(char *data, int flags, int a, int b, int c, int d);
extern int func_091D90(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_09EE28(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_0015B188 = 1;
    do {
        D_0015B188 = 1;
        file = func_0F4300(D_0016E940, D_0016E7F8);
        if (file) {
            if (D_0015B348 == 0)
                D_0015B348 = func_0EB508(0x25000, 0, D_0016E958, 0x1A21);
            func_0F44B0(D_0015B348, 0x25000, 1, file);
            func_0F4608(file);
        }
        D_0015B188 = file ? D_0015B188 != 0 : 0;
    } while (!D_0015B188);
    memset(&D_00273370, 0, sizeof(LoadStatus));
    D_00273370 = func_09C988(D_0015B348);
    if (D_0015B4CE == 0) {
        memset(D_00156550, 0, 0x4800);
        icons = func_1010A8(0x7B, 0xB);
        if (icons)
            D_0015B180 = icons + 0xC0;
        if (D_0015B180) {
            func_109260(D_00273378, D_0015B180);
            count = func_109010(D_00273378);
            for (i = 1; i <= count; i++)
                D_0015AD50[i] = func_0922C8(func_108EA8(D_00273378, i), 0x2000, 1, 1, 0, 0);
            D_0015B158 = D_0015AD50[2];
        }
        D_0015B188 = icons ? D_0015B188 != 0 : 0;
    }
    if (D_0015B4CF == 0) {
        D_0015B4CF = 1;
        pack = func_1010A8(0x7C, 0xB);
        if (pack)
            D_0015B178[0] = pack + 0xC0;
        if (D_0015B178[0]) {
            scratch0 = 0;
            D_0015B150 = func_091D90(D_0015B178[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_1010A8(0x7D, 0xB);
        if (pack)
            D_0015B178[1] = pack + 0xC0;
        if (D_0015B178[1]) {
            scratch1 = 0;
            D_0015B154 = func_091D90(D_0015B178[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_0015B188 = pack ? D_0015B188 != 0 : 0;
    }
}
