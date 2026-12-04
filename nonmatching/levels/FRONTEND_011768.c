/* USA FRONTEND.REL:0x011768, HUD/hud.cpp. Load the HUD assets.
 * Default GNU EE link: 864/876 bytes, first difference +0x4.
 * Reconcile the asset lookup's pointer return and the per-asset flag outputs.
 */
typedef struct {
    unsigned char bytes[4];
} HudFlags;

extern unsigned char D_0002FE18;
extern unsigned char D_0003015E;
extern unsigned char D_0003015F;
extern unsigned char D_00107968[];
extern char D_00107848[];
extern char D_00107980[];
extern char *D_0002FFD8;
extern HudFlags D_001231A0;
extern int D_001231A8[3];
extern unsigned char D_0002B1D0[];
extern char *D_0002FE10;
extern int D_0002F9D0[];
extern int D_0002FDD8;
extern unsigned char D_00032880[];
extern unsigned char D_00076980[];
extern int D_0002FDF8;
extern int D_0002FDFC;
extern char *D_0002FE08[2];
extern int D_0002FDD0;
extern int D_0002FDD4;

extern int func_01DFF0(void *owner, char *mode);
extern void *func_01C870(int size, int type, char *file, int line);
extern int func_01E1A0(void *dst, unsigned int size, int count, unsigned int file);
extern void func_01E280(int file);
extern unsigned long long func_00FC88(const void *data);
extern char *func_01F038(unsigned int signature, int type);
extern char *func_01F460(int *entries, char *asset);
extern int func_01F308(int *entries);
extern int func_01F1A0(void *entries, int index);
extern int func_008AC0(const unsigned char *data, int size, int a, int b, int c, int d);
extern int func_008588(char *data, int size, int a, char *flag, int b, int c, int d, int e);
extern void *memset(void *dst, int byte, unsigned int size);

void func_011768(void)
{
    int file;
    char *asset;
    HudFlags flags;
    unsigned long long packed_flags;
    unsigned int i;

    do {
        D_0002FE18 = 1;
        file = func_01DFF0(D_00107968, D_00107848);
        if (file != 0) {
            if (D_0002FFD8 == 0)
                D_0002FFD8 = func_01C870(0x25000, 0, D_00107980, 0x1a21);
            func_01E1A0(D_0002FFD8, 0x25000, 1, file);
            func_01E280(file);
        }
        D_0002FE18 = file != 0 && D_0002FE18 != 0;
    } while (D_0002FE18 == 0);

    memset(&D_001231A0, 0, sizeof(D_001231A0));
    packed_flags = func_00FC88(D_0002FFD8);
    for (i = 0; i < 4; ++i)
        flags.bytes[i] = packed_flags >> (8 * i);
    D_001231A0 = flags;

    if (D_0003015E == 0) {
        int count;
        int index;
        memset(D_0002B1D0, 0, 0x4800);
        asset = func_01F038(0x7b, 0xb);
        if (asset != 0)
            D_0002FE10 = asset + 0xc0;
        if (D_0002FE10 != 0) {
            func_01F460(D_001231A8, D_0002FE10);
            count = func_01F308(D_001231A8);
            for (index = 1; index <= count; ++index) {
                const unsigned char *data = (const unsigned char *)func_01F1A0(D_001231A8, index);
                D_0002F9D0[index] = func_008AC0(data, 0x2000, 1, 1, 0, 0);
            }
            D_0002FDD8 = D_0002F9D0[2];
        }
        D_0002FE18 = asset != 0 && D_0002FE18 != 0;
    }

    D_0002FDF8 = func_008AC0(D_00032880, 0x44100, 1, 0, 0, 0);
    D_0002FDFC = func_008AC0(D_00076980, 0x44100, 1, 0, 0, 0);
    if (D_0003015F == 0) {
        D_0003015F = 1;
        asset = func_01F038(0x7c, 0xb);
        if (asset != 0)
            D_0002FE08[0] = asset + 0xc0;
        if (D_0002FE08[0] != 0) {
            char flag = 0;
            D_0002FDD0 = func_008588(D_0002FE08[0], 0x10420, 1, &flag, 1, 1, 0, 0);
        }
        asset = func_01F038(0x7d, 0xb);
        if (asset != 0)
            D_0002FE08[1] = asset + 0xc0;
        if (D_0002FE08[1] != 0) {
            char flag = 0;
            D_0002FDD4 = func_008588(D_0002FE08[1], 0x10420, 1, &flag, 1, 1, 0, 0);
        }
        D_0002FE18 = asset != 0 && D_0002FE18 != 0;
    }
}
