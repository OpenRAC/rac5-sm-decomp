/* USA LEVEL_16.REL:0x114770, state-value alternative.
 * Pinned GCC / r5900-mfc1, -quiet -O2 -G0: 400 bytes linked, four
 * differing words starting at +0x80. Both strcpy relocations agree.
 * Using the guarded state for dispatch fixes the later compare.
 * Reopen when state-value propagation can account for the guard edge.
 */
typedef struct {
    void *obj;
    int state;
    float timer;
    char pad0C[0x14];
} Slot114770;

extern Slot114770 D_002DF608[];
extern char D_002DF968[];
extern int D_001B8320;

extern void *func_112CE8(int a);
extern char *func_10F330(int id);
extern char *strcpy(char *dst, const char *src);
extern void func_097540(int a, int b);
extern void func_097360(unsigned int v);
extern void func_099138(short x, short y, const char *text,
                          float scale_x, float scale_y);

void func_114770(int a)
{
    void *obj;
    int n;
    int state;
    unsigned int i;
    Slot114770 *s;

    obj = func_112CE8(a);
    if (obj == 0)
        return;
    s = 0;
    for (i = 0; i < 4; i++) {
        if (D_002DF608[i].obj == obj) {
            s = &D_002DF608[i];
            break;
        }
    }
    if (s == 0)
        return;
    state = s->state;
    if ((state ^ 2) != 0)
        return;
    n = (int)(4.0f - s->timer) + 1;
    if (n != D_001B8320) {
        if (n == 4) {
            strcpy(D_002DF968, func_10F330(0x676));
        } else if (n == 3) {
            strcpy(D_002DF968, func_10F330(0x677));
        } else if (n == state) {
            strcpy(D_002DF968, func_10F330(0x678));
        } else if (n == 1) {
            strcpy(D_002DF968, func_10F330(0x679));
        }
        D_001B8320 = n;
    }
    func_097540(a, 0);
    func_097360(0xFF00FFFF);
    func_099138(0xF0, 0x74, D_002DF968, 1.0f, 1.0f);
    func_097360(0xFFFFFFFF);
}
