/* LEVEL_16:0x0A2180 retained candidate.
 * The pinned compiler links 568 bytes with 93 differing words in LEVEL_16.
 * The first difference at +0x04 is in the address setup. The named strlen
 * call retains its site. Compare integer division with the qualified
 * zero-check setting before retrying index and duration live ranges.
 */
typedef struct {
    unsigned char unknown00[0x20];
    unsigned int flags;
    unsigned char unknown24[0x30];
} SubtitleWidget;

typedef struct {
    int counter;
    float initial;
    float rate;
    unsigned char active;
} SubtitleState;

extern SubtitleWidget D_00275E50[];
extern SubtitleState D_00276360[];
extern unsigned char D_00275F60[];
extern const char *D_001AA318[];
extern unsigned int D_001AA310[];
extern int D_001AA2F8[];
extern int D_001AA300[];
extern int D_001AA348[];
extern unsigned char D_001AA338[];
extern unsigned char D_001AA340[];
extern unsigned char *D_001A1AB4;
extern int func_0A2158(void);
extern char *func_10F238(int key);
extern void func_0A1F58(int index);
extern int func_0A50B0(int kind);
extern void func_15A7B0(int sound);
extern unsigned int strlen(const char *text);

int func_0A2180(int index, int sound, int key, unsigned int duration)
{
    unsigned char *seen = &D_00275F60[index * 0x200 - key];

    if (*seen)
        return 0;
    *seen = 1;

    if (func_0A2158()) {
        const char *text = func_10F238(key);
        SubtitleState *state;

        D_001AA318[index] = text;
        if (duration == (unsigned int)-1) {
            unsigned int frames = (strlen(text) / 5) * 30;
            D_001AA310[index] = (int)((float)frames * 0.016667f * 30.0f);
        } else {
            D_001AA310[index] = duration;
        }

        D_001AA348[index] = key;
        D_00275E50[index].flags |= 3;
        D_001AA340[index] = 1;
        D_001AA300[index] = D_001AA2F8[index];
        D_001AA338[index] = 1;
        func_0A1F58(index);

        state = &D_00276360[index];
        state->counter = 0;
        state->active = 0;
        state->initial = 1.0f;
        state->rate = 0.1f;
        if (D_001AA338[index]) {
            D_001AA338[index] = 0;
            func_0A50B0(3);
        }
    }

    if (sound != 0 && *(int *)(D_001A1AB4 + 0x14) != 0)
        func_15A7B0(sound);
    return 1;
}
