/* FRONTEND.REL:0x003160 initializes both local player records when needed. */
typedef struct {
    unsigned char initialized;
    char padding_01[3];
    char name[7];
    char padding_0b[10];
    char display_name[7];
    char padding_1c[16];
    float scale;
    float sign;
    float gain;
    float weight;
    char padding_3c[4];
    int flags;
    char padding_44[4];
    int timeout;
    int opacity;
    char padding_50[4];
    int mode;
    char padding_58[0x5a0];
} PlayerRecord;

typedef struct {
    PlayerRecord players[2];
    char padding_bf0[0x90];
    int field_c80;
} PlayerState;

extern int D_00027EA0[];

#define STATE ((PlayerState *)D_00027EA0[0])
extern const char D_00106EA0[];
extern int func_002F50(void);
extern int sprintf(char *, const char *, ...);
extern char *strncpy(char *, const char *, unsigned int);

void func_003160(PlayerState *state, int reset)
{
    char name[64];
    int i;

    D_00027EA0[0] = (int)state;
    if (!func_002F50() || reset) {
        STATE->players[0].initialized = 1;
        STATE->field_c80 = 0;
        for (i = 0; i < 2; i++) {
            STATE->players[i].opacity = 255;
            STATE->players[i].timeout = 150;
            STATE->players[i].flags = 0;
            STATE->players[i].scale = 1.0f;
            STATE->players[i].sign = -1.0f;
            STATE->players[i].gain = 1.0f;
            STATE->players[i].weight = 1.0f;
            STATE->players[i].mode = 2;
            sprintf(name, D_00106EA0, i);
            strncpy(STATE->players[i].name, name, 7);
            strncpy(STATE->players[i].display_name, name, 7);
        }
    }
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 21 isolated placements.
 * Representative body 344/352 bytes, 78 differing words, first difference +0x0.
 * Remaining work
 * Recover the string-table holder's field types and the copy-count reload order.
 */
