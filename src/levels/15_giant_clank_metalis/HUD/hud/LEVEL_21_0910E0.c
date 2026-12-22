/* RAC5 role
 * Symbol: func_0910E0
 * Name: HUD_LoadResources
 * Kind: descriptive
 * Subsystem: HUD / Loading
 * Confidence: high
 * Behavior: Opens and reads the HUD file into a buffer of 0x25000 bytes,
 *   allocated once, and repeats until the open succeeds; then relocates the
 *   loaded module and keeps its status. On the first run it loads every
 *   texture of pack 0x7B into the table D_00150650, and one texture each from
 *   the packs 0x7C and 0x7D. D_00150A88 stays 1 only while every step
 *   succeeded.
 * Evidence: The open call receives the path string cdrom0 HUD MainHud.w3d at
 *   D_00165C40 and the allocation the source path HUD/hud.cpp at D_00165C58.
 *   func_08EC40 relocates a loaded module and func_0845B0 is the texture
 *   loader from memory. The original function name is not known.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0910E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0910E0 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_00150A88;
extern void *D_00150C48;
extern char D_00165C40[];
extern char D_00165AF8[];
extern char D_00165C58[];
extern LoadStatus D_002357F0;
extern unsigned char D_00150DCE;
extern unsigned char D_00150DCF;
extern char D_0014BE50[];
extern char *D_00150A80;
extern int D_002357F8[];
extern int D_00150650[];
extern int D_00150A58;
extern char *D_00150A78[];
extern int D_00150A50;
extern int D_00150A54;

extern int func_0DE1A0(char *name, char *mode);
extern void *func_0D4FE0(int size, int zero, char *file, int line);
extern int func_0DE350(void *dst, unsigned int size, int count, int file);
extern int func_0DE4A8(int file);
extern LoadStatus func_08EC40(void *module);
extern char *func_0EE2E0(unsigned int id, int type);
extern int func_0F0C58(int *pack, char *data);
extern int func_0F0A08(int *pack);
extern char *func_0F08A0(int *pack, int index);
extern int func_0845B0(char *data, int flags, int a, int b, int c, int d);
extern int func_084078(char *data, int flags, int a, unsigned char *scratch, int b, int c, int d, int e);
extern void *memset(void *dst, int value, unsigned int size);

void func_0910E0(void)
{
    int file;
    char *icons;
    char *pack;
    int count;
    int i;
    unsigned char scratch0;
    unsigned char scratch1;

    D_00150A88 = 1;
    do {
        D_00150A88 = 1;
        file = func_0DE1A0(D_00165C40, D_00165AF8);
        if (file) {
            if (D_00150C48 == 0)
                D_00150C48 = func_0D4FE0(0x25000, 0, D_00165C58, 0x1A21);
            func_0DE350(D_00150C48, 0x25000, 1, file);
            func_0DE4A8(file);
        }
        D_00150A88 = file ? D_00150A88 != 0 : 0;
    } while (!D_00150A88);
    memset(&D_002357F0, 0, sizeof(LoadStatus));
    D_002357F0 = func_08EC40(D_00150C48);
    if (D_00150DCE == 0) {
        memset(D_0014BE50, 0, 0x4800);
        icons = func_0EE2E0(0x7B, 0xB);
        if (icons)
            D_00150A80 = icons + 0xC0;
        if (D_00150A80) {
            func_0F0C58(D_002357F8, D_00150A80);
            count = func_0F0A08(D_002357F8);
            for (i = 1; i <= count; i++)
                D_00150650[i] = func_0845B0(func_0F08A0(D_002357F8, i), 0x2000, 1, 1, 0, 0);
            D_00150A58 = D_00150650[2];
        }
        D_00150A88 = icons ? D_00150A88 != 0 : 0;
    }
    if (D_00150DCF == 0) {
        D_00150DCF = 1;
        pack = func_0EE2E0(0x7C, 0xB);
        if (pack)
            D_00150A78[0] = pack + 0xC0;
        if (D_00150A78[0]) {
            scratch0 = 0;
            D_00150A50 = func_084078(D_00150A78[0], 0x10420, 1, &scratch0, 1, 1, 0, 0);
        }
        pack = func_0EE2E0(0x7D, 0xB);
        if (pack)
            D_00150A78[1] = pack + 0xC0;
        if (D_00150A78[1]) {
            scratch1 = 0;
            D_00150A54 = func_084078(D_00150A78[1], 0x10420, 1, &scratch1, 1, 1, 0, 0);
        }
        D_00150A88 = pack ? D_00150A88 != 0 : 0;
    }
}
