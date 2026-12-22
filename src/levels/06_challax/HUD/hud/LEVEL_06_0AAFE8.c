/* RAC5 role
 * Symbol: func_0AAFE8
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_001EA8D0, and one texture each from
 *   the packs 0x7C and 0x7D. D_001EAD08 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_00200340 and the allocation the source path HUD/hud.cpp at D_00200358.
 *   func_0A8B48 relocates a loaded module and func_09E488 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0AAFE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0AAFE8 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_001EAD08;
extern void *D_001EAEC8;
extern char D_00200340[];
extern char D_002001F8[];
extern char D_00200358[];
extern LoadStatus D_0030A530;
extern unsigned char D_001EB04E;
extern unsigned char D_001EB04F;
extern char D_001E60D0[];
extern char *D_001EAD00;
extern int D_0030A538[];
extern int D_001EA8D0[];
extern int D_001EACD8;
extern char *D_001EACF8[];
extern int D_001EACD0;
extern int D_001EACD4;

extern int func_110410(char *name, char *mode);
extern void *func_105D70(int size, int zero, char *file, int line);
extern int func_1105C0(void *dst, unsigned int size, int count, int file);
extern int func_110718(int file);
extern LoadStatus func_0A8B48(void *module);
extern char *func_120B10(unsigned int id, int type);
extern int func_128460(int *pack, char *data);
extern int func_128210(int *pack);
extern char *func_1280A8(int *pack, int index);
extern int func_09E488(char *data, int flags, int a, int b, int c, int d);
extern int func_09DF50(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0AAFE8(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_001EAD08 = 1;
    do {
        D_001EAD08 = 1;
        file = func_110410(D_00200340, D_002001F8);
        if (file) {
            if (D_001EAEC8 == 0)
                D_001EAEC8 = func_105D70(0x25000, 0, D_00200358, 0x1A21);
            func_1105C0(D_001EAEC8, 0x25000, 1, file);
            func_110718(file);
        }
        D_001EAD08 = file ? D_001EAD08 != 0 : 0;
    } while (!D_001EAD08);
    memset(&D_0030A530, 0, sizeof(LoadStatus));
    D_0030A530 = func_0A8B48(D_001EAEC8);
    if (D_001EB04E == 0) {
        memset(D_001E60D0, 0, 0x4800);
        icons = func_120B10(0x7B, 0xB);
        if (icons)
            D_001EAD00 = icons + 0xC0;
        if (D_001EAD00) {
            func_128460(D_0030A538, D_001EAD00);
            count = func_128210(D_0030A538);
            for (i = 1; i <= count; i++)
                D_001EA8D0[i] = func_09E488(func_1280A8(D_0030A538, i), 0x2000, 1, 1, 0, 0);
            D_001EACD8 = D_001EA8D0[2];
        }
        D_001EAD08 = icons ? D_001EAD08 != 0 : 0;
    }
    if (D_001EB04F == 0) {
        D_001EB04F = 1;
        pack = func_120B10(0x7C, 0xB);
        if (pack)
            D_001EACF8[0] = pack + 0xC0;
        if (D_001EACF8[0]) {
            scratch0 = 0;
            D_001EACD0 = func_09DF50(D_001EACF8[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_120B10(0x7D, 0xB);
        if (pack)
            D_001EACF8[1] = pack + 0xC0;
        if (D_001EACF8[1]) {
            scratch1 = 0;
            D_001EACD4 = func_09DF50(D_001EACF8[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_001EAD08 = pack ? D_001EAD08 != 0 : 0;
    }
}
