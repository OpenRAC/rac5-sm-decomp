/* RAC5 role
 * Symbol: func_011768
 * Name: LoadHudAssets
 * Kind: descriptive
 * Subsystem: Hud / Assets
 * Confidence: high
 * Behavior: Loads the assets of the front-end HUD. It reads a 0x25000-byte
 *   module file into memory, retrying until the file opens, and checks and
 *   relocates it. It creates textures from an embedded archive and two images,
  *   then looks up two additional resources by signature.
  * Evidence: func_01DFF0, func_01E1A0 and func_01E280 open, read and close
 *   the file, func_00FC88 checks the loaded module, func_01F038 finds an asset
 *   by signature, and func_008AC0 and func_008588 create textures. D_00032880
 *   and D_00076980 are images of 0x1E550 and 0x1E540 bytes. What the images show is not known.
 * Scope: SCES_550.19, FRONTEND.REL + 0x012238
 */

/* FRONTEND.REL:0x012238 */
typedef struct {
    unsigned char relocated;
    unsigned char recognized;
    unsigned char signature_ok;
    unsigned char absent;
} LoadStatus;

extern unsigned char D_0002FE18;
extern char *D_0002FFD8;
extern char D_00107968[];
extern char D_00107848[];
extern char D_00107980[];
extern LoadStatus D_001231A0;
extern int D_001231A8[3];
extern unsigned char D_0003015E;
extern unsigned char D_0003015F;
extern char D_0002B1D0[0x4800];
extern char D_PAL_FE_000BAEC0[];
extern char D_00032880_size[];
extern char D_00076980_size[];
extern int D_0002F9D0[];
extern int D_0002FDF8;
extern int D_0002FDFC;
extern char D_00032880[];
extern char D_00076980[];
/* Absolute linker symbols for the two PAL image lengths. */
extern char *D_0002FE08[2];
extern int D_0002FDD0;
extern int D_0002FDD4;

extern void *memset(void *p, int c, unsigned int n);
extern int func_01DFF0(char *path, char *mode);
extern char *func_01C870(int size, int type, char *file, int line);
extern int func_01E1A0(void *dst, unsigned int size, int count, unsigned int file);
extern int func_01E280(int file);
extern LoadStatus func_00FC88(void *module);
extern char *func_01F038(unsigned int signature, int type);
extern int func_01F460(int *header, char *file);
extern int func_01F308(int *header);
extern char *func_01F1A0(void *header, int index);
extern int func_008AC0(char *data, int size, int a, int b, int c, int d);
extern int func_008588(char *data, int size, int a, char *flag, int b, int c, int d, int e);

void func_011768(void)
{
    int file;
    char *asset;
    int i;
    int count;
    char flag;
    char flag2;

    D_0002FE18 = 1;
    do {
        D_0002FE18 = 1;
        file = func_01DFF0(D_00107968, D_00107848);
        if (file) {
            if (D_0002FFD8 == 0)
                D_0002FFD8 = func_01C870(0x25000, 0, D_00107980, 0x1A21);
            func_01E1A0(D_0002FFD8, 0x25000, 1, file);
            func_01E280(file);
        }
        D_0002FE18 = file ? D_0002FE18 != 0 : 0;
    } while (!D_0002FE18);

    memset(&D_001231A0, 0, sizeof(D_001231A0));
    D_001231A0 = func_00FC88(D_0002FFD8);
    if (!D_0003015E) {
        memset(D_0002B1D0, 0, sizeof(D_0002B1D0));
        func_01F460(D_001231A8, D_PAL_FE_000BAEC0);
        count = func_01F308(D_001231A8);
        for (i = 1; i <= count; i++)
            D_0002F9D0[i] = func_008AC0(func_01F1A0(D_001231A8, i), 0x2000, 1, 1, 0, 0);
    }

    D_0002FDF8 = func_008AC0(D_00032880, (int)D_00032880_size, 1, 0, 0, 0);
    D_0002FDFC = func_008AC0(D_00076980, (int)D_00076980_size, 1, 0, 0, 0);
    if (!D_0003015F) {
        D_0003015F = 1;
        asset = func_01F038(0x7C, 0xB);
        if (asset)
            D_0002FE08[0] = asset + 0xC0;
        if (D_0002FE08[0]) {
            flag = 0;
            D_0002FDD0 = func_008588(D_0002FE08[0], 0x10420, 1, &flag, 1, 1, 0, 0);
        }
        asset = func_01F038(0x7D, 0xB);
        if (asset)
            D_0002FE08[1] = asset + 0xC0;
        if (D_0002FE08[1]) {
            flag2 = 0;
            D_0002FDD4 = func_008588(D_0002FE08[1], 0x10420, 1, &flag2, 1, 1, 0, 0);
        }
        D_0002FE18 = asset ? D_0002FE18 != 0 : 0;
    }
}
