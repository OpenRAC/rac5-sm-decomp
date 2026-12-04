/* USA LEVEL_16.REL 0x11D670, 756 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 744/756 bytes, 185 differing words, first at +0x0.
 * Reopen with the two item cursors and verified controller wrapper return types.
 */

typedef struct PulseItem {
    unsigned char prefix[8];
    int direction;
    unsigned char pad_0C[4];
    int mode;
    float amount;
    float time;
    float period;
    unsigned char pad_20[4];
    unsigned char rising;
    unsigned char pad_25[3];
} PulseItem;

extern unsigned int D_001CFF20[];
extern unsigned int D_001CFF38[];
extern PulseItem D_001B85A0[][8];
extern PulseItem D_001B8BE0[][8];
extern int D_002E1470;
extern int D_001B9228;
extern int D_001B859C;

extern int func_112E38(void);
extern unsigned int func_196D18(float value);
extern int func_0A4BB8(void);
extern int func_0A3A58(void);

void func_11D670(void)
{
    const unsigned int *counts;
    unsigned int count;
    unsigned int i;

    counts = func_112E38() ? D_001CFF38 : D_001CFF20;
    count = counts[D_002E1470];
    for (i = 0; i < count; i++) {
        PulseItem *item;
        float rate = 0.0f;
        float step;

        if (func_112E38()) {
            item = &D_001B8BE0[D_002E1470][i];
        } else {
            item = &D_001B85A0[D_002E1470][i];
        }

        if (item->mode == 2) {
            if (item->direction == 1) {
                rate = item->period / item->time;
            } else if (item->direction == 0) {
                rate = (item->time / item->period) * 8.0f;
            }
        } else if (item->mode == 4) {
            float time = item->time;
            unsigned int seconds = func_196D18(time * 0.001f);
            float remainder = time - (float)seconds * 1000.0f;

            if (seconds == 2 || remainder != 1.0f) {
                item->rising = 0;
                item->amount = 1.0f;
            } else {
                rate = (remainder / item->period) * 8.0f;
            }
        }

        step = rate * 0.025000002f;
        if (item->rising) {
            item->amount += step;
            if (item->amount > 1.0f) {
                item->amount = 1.0f;
                item->rising = 0;
            }
        } else {
            item->amount -= step;
            if (item->amount < 0.133300006f) {
                item->amount = 0.133300006f;
                item->rising = 1;
            }
        }
    }

    if (D_001B9228 > 0) {
        D_001B859C = 0;
        D_001B9228--;
    } else if (func_0A4BB8() || func_0A3A58()) {
        D_001B859C -= 8;
    } else {
        D_001B859C += 8;
    }
    if (D_001B859C > 0xCC) {
        D_001B859C = 0xCC;
    }
    if (D_001B859C < 0) {
        D_001B859C = 0;
    }
}
