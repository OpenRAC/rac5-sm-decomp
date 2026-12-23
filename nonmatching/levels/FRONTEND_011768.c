/* RAC5 role
 * Symbol: func_011768
 * Name: LoadHudAssets
 * Kind: descriptive
 * Subsystem: Hud / Assets
 * Confidence: high
 * Behavior: Loads the assets of the front-end HUD. It reads a 0x25000-byte
 *   module file into memory, retrying until the file opens, and checks and
 *   relocates it. Then it finds packed resources by signature, creates one
 *   texture for each entry of the first one, creates two textures from data
 *   embedded in the program, and creates one texture from each of two
 *   further resources. A global flag records whether every asset was found.
 * Evidence: func_01DFF0, func_01E1A0 and func_01E280 open, read and close
 *   the file, func_00FC88 checks the loaded module, func_01F038 finds an
 *   asset by signature, and func_008AC0 and func_008588 create textures.
 *   The source file name HUD/hud.cpp is given for this place in the earlier
 *   retained attempt. What the textures at D_00032880 and D_00076980 show
 *   is not known.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x011768; 1 USA placements
 */

/* USA FRONTEND.REL:0x011768, 876 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 876 bytes, all equal. No matching credit.
 * Remaining difference: none in the bytes, the names are not settled. Retail holds the
 * texture size 0x44100 as a plain lui and addiu pair, the size symbol of an embedded file;
 * the source gives it an assembler label, so the object has two relocations that the retail
 * table does not have.
 * Reopen when the size symbols of embedded files have an accepted name.
 */
/* FRONTEND:0x011768 -- loads the front-end module and HUD assets and creates their texture handles. */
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
extern char *D_0002FE10;
extern int D_0002F9D0[];
extern int D_0002FDD8;
extern int D_0002FDF8;
extern int D_0002FDFC;
extern char D_00032880[];
extern char D_00076980[];
/* Sizes of the two embedded textures: absolute linker symbols, both 0x44100. */
extern char FirstTextureSize[] __asm__("D_00044100");
extern char SecondTextureSize[] __asm__("D_00044100");
extern char *D_0002FE08[2];
extern int D_0002FDD0;
extern int D_0002FDD4;

extern void *memset(void *p, int c, unsigned int n);
extern int func_01DFF0(char *path, char *mode);
extern char *func_01C870(int size, int type, char *file, int line);
extern int func_01E1A0(void *dst, unsigned int size, int count, unsigned int file);
extern void func_01E280(int file);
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
    char *packed;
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
        packed = func_01F038(0x7B, 0xB);
        if (packed)
            D_0002FE10 = packed + 0xC0;
        if (D_0002FE10) {
            func_01F460(D_001231A8, D_0002FE10);
            count = func_01F308(D_001231A8);
            for (i = 1; i <= count; i++)
                D_0002F9D0[i] = func_008AC0(func_01F1A0(D_001231A8, i), 0x2000, 1, 1, 0, 0);
            D_0002FDD8 = D_0002F9D0[2];
        }
        D_0002FE18 = packed ? D_0002FE18 != 0 : 0;
    }

    D_0002FDF8 = func_008AC0(D_00032880, (int)FirstTextureSize, 1, 0, 0, 0);
    D_0002FDFC = func_008AC0(D_00076980, (int)SecondTextureSize, 1, 0, 0, 0);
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
