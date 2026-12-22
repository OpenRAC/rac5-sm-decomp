/* RAC5 role
 * Symbol: func_0BB150
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_00244890, and one texture each from
 *   the packs 0x7C and 0x7D. D_00244CC8 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_0025B140 and the allocation the source path HUD/hud.cpp at D_0025B158.
 *   func_0B8CB0 relocates a loaded module and func_0AE5B0 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BB150; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BB150 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_00244CC8;
extern void *D_00244E88;
extern char D_0025B140[];
extern char D_0025AFF8[];
extern char D_0025B158[];
extern LoadStatus D_0036CA30;
extern unsigned char D_0024500E;
extern unsigned char D_0024500F;
extern char D_00240090[];
extern char *D_00244CC0;
extern int D_0036CA38[];
extern int D_00244890[];
extern int D_00244C98;
extern char *D_00244CB8[];
extern int D_00244C90;
extern int D_00244C94;

extern int func_12A5E0(char *name, char *mode);
extern void *func_11FF40(int size, int zero, char *file, int line);
extern int func_12A790(void *dst, unsigned int size, int count, int file);
extern int func_12A8E8(int file);
extern LoadStatus func_0B8CB0(void *module);
extern char *func_13B9F0(unsigned int id, int type);
extern int func_1432C8(int *pack, char *data);
extern int func_143078(int *pack);
extern char *func_142F10(int *pack, int index);
extern int func_0AE5B0(char *data, int flags, int a, int b, int c, int d);
extern int func_0AE078(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0BB150(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_00244CC8 = 1;
    do {
        D_00244CC8 = 1;
        file = func_12A5E0(D_0025B140, D_0025AFF8);
        if (file) {
            if (D_00244E88 == 0)
                D_00244E88 = func_11FF40(0x25000, 0, D_0025B158, 0x1A21);
            func_12A790(D_00244E88, 0x25000, 1, file);
            func_12A8E8(file);
        }
        D_00244CC8 = file ? D_00244CC8 != 0 : 0;
    } while (!D_00244CC8);
    memset(&D_0036CA30, 0, sizeof(LoadStatus));
    D_0036CA30 = func_0B8CB0(D_00244E88);
    if (D_0024500E == 0) {
        memset(D_00240090, 0, 0x4800);
        icons = func_13B9F0(0x7B, 0xB);
        if (icons)
            D_00244CC0 = icons + 0xC0;
        if (D_00244CC0) {
            func_1432C8(D_0036CA38, D_00244CC0);
            count = func_143078(D_0036CA38);
            for (i = 1; i <= count; i++)
                D_00244890[i] = func_0AE5B0(func_142F10(D_0036CA38, i), 0x2000, 1, 1, 0, 0);
            D_00244C98 = D_00244890[2];
        }
        D_00244CC8 = icons ? D_00244CC8 != 0 : 0;
    }
    if (D_0024500F == 0) {
        D_0024500F = 1;
        pack = func_13B9F0(0x7C, 0xB);
        if (pack)
            D_00244CB8[0] = pack + 0xC0;
        if (D_00244CB8[0]) {
            scratch0 = 0;
            D_00244C90 = func_0AE078(D_00244CB8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_13B9F0(0x7D, 0xB);
        if (pack)
            D_00244CB8[1] = pack + 0xC0;
        if (D_00244CB8[1]) {
            scratch1 = 0;
            D_00244C94 = func_0AE078(D_00244CB8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_00244CC8 = pack ? D_00244CC8 != 0 : 0;
    }
}
