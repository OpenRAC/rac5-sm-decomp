/* RAC5 role
 * Symbol: func_09E4E8
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_0019CF90, and one texture each from
 *   the packs 0x7C and 0x7D. D_0019D3C8 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_001B9670 and the allocation the source path HUD/hud.cpp at D_001B9688.
 *   func_09BF60 relocates a loaded module and func_092320 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x09E4E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x09E4E8 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_0019D3C8;
extern void *D_0019D588;
extern char D_001B9670[];
extern char D_001B9528[];
extern char D_001B9688[];
extern LoadStatus D_0025CDC0;
extern unsigned char D_0019D78E;
extern unsigned char D_0019D78F;
extern char D_00198790[];
extern char *D_0019D3C0;
extern int D_0025CDC8[];
extern int D_0019CF90[];
extern int D_0019D398;
extern char *D_0019D3B8[];
extern int D_0019D390;
extern int D_0019D394;

extern int func_0F9B40(char *name, char *mode);
extern void *func_0EF9C8(int size, int zero, char *file, int line);
extern int func_0F9CF0(void *dst, unsigned int size, int count, int file);
extern int func_0F9E48(int file);
extern LoadStatus func_09BF60(void *module);
extern char *func_106860(unsigned int id, int type);
extern int func_10E188(int *pack, char *data);
extern int func_10DF38(int *pack);
extern char *func_10DDD0(int *pack, int index);
extern int func_092320(char *data, int flags, int a, int b, int c, int d);
extern int func_091DE8(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_09E4E8(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_0019D3C8 = 1;
    do {
        D_0019D3C8 = 1;
        file = func_0F9B40(D_001B9670, D_001B9528);
        if (file) {
            if (D_0019D588 == 0)
                D_0019D588 = func_0EF9C8(0x25000, 0, D_001B9688, 0x1A21);
            func_0F9CF0(D_0019D588, 0x25000, 1, file);
            func_0F9E48(file);
        }
        D_0019D3C8 = file ? D_0019D3C8 != 0 : 0;
    } while (!D_0019D3C8);
    memset(&D_0025CDC0, 0, sizeof(LoadStatus));
    D_0025CDC0 = func_09BF60(D_0019D588);
    if (D_0019D78E == 0) {
        memset(D_00198790, 0, 0x4800);
        icons = func_106860(0x7B, 0xB);
        if (icons)
            D_0019D3C0 = icons + 0xC0;
        if (D_0019D3C0) {
            func_10E188(D_0025CDC8, D_0019D3C0);
            count = func_10DF38(D_0025CDC8);
            for (i = 1; i <= count; i++)
                D_0019CF90[i] = func_092320(func_10DDD0(D_0025CDC8, i), 0x2000, 1, 1, 0, 0);
            D_0019D398 = D_0019CF90[2];
        }
        D_0019D3C8 = icons ? D_0019D3C8 != 0 : 0;
    }
    if (D_0019D78F == 0) {
        D_0019D78F = 1;
        pack = func_106860(0x7C, 0xB);
        if (pack)
            D_0019D3B8[0] = pack + 0xC0;
        if (D_0019D3B8[0]) {
            scratch0 = 0;
            D_0019D390 = func_091DE8(D_0019D3B8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_106860(0x7D, 0xB);
        if (pack)
            D_0019D3B8[1] = pack + 0xC0;
        if (D_0019D3B8[1]) {
            scratch1 = 0;
            D_0019D394 = func_091DE8(D_0019D3B8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_0019D3C8 = pack ? D_0019D3C8 != 0 : 0;
    }
}
