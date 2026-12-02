/* USA LEVEL_01.REL, 792-byte body. Pinned GNU EE links 804 bytes,
 * with the first differing word at +0x08. The two memset sites are displaced.
 * Retry after resolving the readiness flag's entry stores and live range.
 */

/* Loads the HUD resource bundle and registers its textures. The file path,
 * mode and allocation site strings are module data.
 */
typedef struct {
    unsigned char channel[4];
} HudColor;

extern unsigned char D_001FBE08;
extern unsigned char D_001FC14E, D_001FC14F;
extern char D_002114C0[], D_00211378[], D_002114D8[];
extern unsigned char *D_001FBFC8;
extern HudColor D_0031D7B0;
extern unsigned char D_001F71D0[0x4800];
extern unsigned char *D_001FBE00;
extern unsigned char *D_001FBDF8[2];
extern int D_0031D7B8[3];
extern int D_001FB9D0[];
extern int D_001FBDD8, D_001FBDD0, D_001FBDD4;

extern int func_119E40(void *owner, char *mode);
extern void *func_10F7A0(int size, int type, char *file, int line);
extern int func_119FF0(void *dst, unsigned int size, int count, unsigned int slot);
extern void func_11A148(int slot);
extern void *memset(void *dst, int byte, unsigned int size);
extern unsigned long long func_0AE378(unsigned char *data);
extern unsigned char *func_12A4B8(int id, int type);
extern unsigned char *func_131D90(int *bundle, unsigned char *data);
extern int func_131B40(int *bundle);
extern int func_1319D8(void *bundle, int index);
extern int func_0A3CB8(char *data, int size, int mode, int a, int b, int c);
extern int func_0A3780(char *data, int size, int mode, void *status,
                      int a, int b, int c, int d);

void func_0B0818(void)
{
    unsigned char *asset;
    unsigned char *texture_file;
    HudColor color;
    unsigned long long packed;
    int texture_ready = 1;
    int handle;
    int count;
    int i;
    unsigned char status0;
    unsigned char status1;

    D_001FBE08 = 1;
    do {
        D_001FBE08 = 1;
        handle = func_119E40(D_002114C0, D_00211378);
        if (handle != 0) {
            if (D_001FBFC8 == 0)
                D_001FBFC8 = func_10F7A0(0x25000, 0, D_002114D8, 0x1A21);
            func_119FF0(D_001FBFC8, 0x25000, 1, handle);
            func_11A148(handle);
        }
        D_001FBE08 = handle != 0 && D_001FBE08 != 0;
    } while (D_001FBE08 == 0);

    memset(&D_0031D7B0, 0, sizeof(D_0031D7B0));
    packed = func_0AE378(D_001FBFC8);
    color.channel[0] = packed;
    color.channel[1] = packed >> 8;
    color.channel[2] = packed >> 16;
    color.channel[3] = packed >> 24;
    D_0031D7B0 = color;

    if (D_001FC14E == 0) {
        memset(D_001F71D0, 0, sizeof(D_001F71D0));
        texture_file = func_12A4B8(0x7B, 0xB);
        texture_ready = texture_file != 0;
        if (texture_ready)
            D_001FBE00 = texture_file + 0xC0;
        if (D_001FBE00 != 0) {
            func_131D90(D_0031D7B8, D_001FBE00);
            count = func_131B40(D_0031D7B8);
            for (i = 1; i <= count; ++i) {
                char *data = (char *)func_1319D8(D_0031D7B8, i);
                D_001FB9D0[i] = func_0A3CB8(data, 0x2000, 1, 1, 0, 0);
            }
            D_001FBDD8 = D_001FB9D0[2];
        }
    }
    D_001FBE08 = texture_ready && D_001FBE08 != 0;

    if (D_001FC14F == 0) {
        D_001FC14F = 1;
        asset = func_12A4B8(0x7C, 0xB);
        if (asset != 0)
            D_001FBDF8[0] = asset + 0xC0;
        if (D_001FBDF8[0] != 0) {
            status0 = 0;
            D_001FBDD0 = func_0A3780((char *)D_001FBDF8[0], 0x10420, 1,
                                      &status0, 1, 1, 0, 0);
        }

        asset = func_12A4B8(0x7D, 0xB);
        if (asset != 0)
            D_001FBDF8[1] = asset + 0xC0;
        if (D_001FBDF8[1] != 0) {
            status1 = 0;
            D_001FBDD4 = func_0A3780((char *)D_001FBDF8[1], 0x10420, 1,
                                      &status1, 1, 1, 0, 0);
        }
        D_001FBE08 = asset != 0 && D_001FBE08 != 0;
    }
}
