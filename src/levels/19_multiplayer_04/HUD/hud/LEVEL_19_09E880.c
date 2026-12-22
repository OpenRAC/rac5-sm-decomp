/* RAC5 role
 * Symbol: func_09E880
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001AAB10, and one texture each from
 *   the packs 0x7C and 0x7D. D_001AAF48 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001C73F0 and the allocation the source path HUD/hud.cpp at D_001C7408.
 *   func_09C2F8 relocates a loaded module and func_0926B8 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x09E880; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x09E880 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001AAF48;
extern void *D_001AB108;
extern char D_001C73F0[];
extern char D_001C72A8[];
extern char D_001C7408[];
extern LoadStatus D_0026BC40;
extern unsigned char D_001AB30E;
extern unsigned char D_001AB30F;
extern char D_001A6310[];
extern char *D_001AAF40;
extern int D_0026BC48[];
extern int D_001AAB10[];
extern int D_001AAF18;
extern char *D_001AAF38[];
extern int D_001AAF10;
extern int D_001AAF14;

extern int func_0FA758(char *name, char *mode);
extern void *func_0F0A00(int size, int zero, char *file, int line);
extern int func_0FA908(void *dst, unsigned int size, int count, int file);
extern int func_0FAA60(int file);
extern LoadStatus func_09C2F8(void *module);
extern char *func_107988(unsigned int id, int type);
extern int func_10F2B0(int *pack, char *data);
extern int func_10F060(int *pack);
extern char *func_10EEF8(int *pack, int index);
extern int func_0926B8(char *data, int flags, int a, int b, int c, int d);
extern int func_092180(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_09E880(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001AAF48 = 1;
    do {
        D_001AAF48 = 1;
        file = func_0FA758(D_001C73F0, D_001C72A8);
        if (file) {
            if (D_001AB108 == 0)
                D_001AB108 = func_0F0A00(0x25000, 0, D_001C7408, 0x1A21);
            func_0FA908(D_001AB108, 0x25000, 1, file);
            func_0FAA60(file);
        }
        D_001AAF48 = file ? D_001AAF48 != 0 : 0;
    } while (!D_001AAF48);
    memset(&D_0026BC40, 0, sizeof(LoadStatus));
    D_0026BC40 = func_09C2F8(D_001AB108);
    if (D_001AB30E == 0) {
        memset(D_001A6310, 0, 0x4800);
        icons = func_107988(0x7B, 0xB);
        if (icons)
            D_001AAF40 = icons + 0xC0;
        if (D_001AAF40) {
            func_10F2B0(D_0026BC48, D_001AAF40);
            count = func_10F060(D_0026BC48);
            for (i = 1; i <= count; i++)
                D_001AAB10[i] = func_0926B8(func_10EEF8(D_0026BC48, i), 0x2000, 1, 1, 0, 0);
            D_001AAF18 = D_001AAB10[2];
        }
        D_001AAF48 = icons ? D_001AAF48 != 0 : 0;
    }
    if (D_001AB30F == 0) {
        D_001AB30F = 1;
        pack = func_107988(0x7C, 0xB);
        if (pack)
            D_001AAF38[0] = pack + 0xC0;
        if (D_001AAF38[0]) {
            scratch0 = 0;
            D_001AAF10 = func_092180(D_001AAF38[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_107988(0x7D, 0xB);
        if (pack)
            D_001AAF38[1] = pack + 0xC0;
        if (D_001AAF38[1]) {
            scratch1 = 0;
            D_001AAF14 = func_092180(D_001AAF38[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001AAF48 = pack ? D_001AAF48 != 0 : 0;
    }
}
