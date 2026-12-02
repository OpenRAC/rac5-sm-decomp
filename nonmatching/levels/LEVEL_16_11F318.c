/* USA LEVEL_16.REL 0x11F318, 296 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 296/296 bytes, 48 differing words, first at +0x0.
 * Single-member holders retain the observed pointer reloads.
 * Reopen with evidence for the live ranges of the three data bases and selected
 * record address, and with reviewed data bindings for each placement.
 */

typedef struct {
    unsigned char unknown_00[8];
    int word_08;
    int word_0C;
    int word_10;
    int word_14;
    unsigned int word_18;
    unsigned int word_1C;
    unsigned char unknown_20[4];
    unsigned int word_24;
    float value_28;
    float value_2C;
    float value_30;
    float value_34;
    int word_38;
    unsigned char unknown_3C[4];
    unsigned int word_40;
    unsigned int word_44;
} SetupState;

typedef struct {
    unsigned char unknown_00[0x2C];
    float value_2C;
    unsigned char unknown_30[0x10];
    unsigned int word_40;
    unsigned int word_44;
    unsigned int word_48;
    unsigned int word_4C;
    unsigned int word_50;
    unsigned char unknown_54[0x5A4];
} PlayerSetup;

typedef struct {
    unsigned char unknown_00[0x174];
    unsigned int player_index;
} SetupSelection;

extern struct { SetupState *value; } D_001A1AB4;
extern struct { PlayerSetup *value; } D_001A1AB8;
extern struct { SetupSelection *value; } D_001E00A8;

void func_11F318(void)
{
    D_001A1AB4.value->word_08 = 0;
    D_001A1AB4.value->word_0C = 0;
    D_001A1AB4.value->word_14 = 1;
    D_001A1AB4.value->word_10 = 1;
    D_001A1AB4.value->value_2C = -1.0f;
    D_001A1AB4.value->value_30 = 1.0f;
    D_001A1AB4.value->value_34 = 1.0f;
    D_001A1AB4.value->word_38 = 1;
    D_001A1AB4.value->value_28 = D_001A1AB8.value[D_001E00A8.value->player_index].value_2C;
    D_001A1AB4.value->word_24 = D_001A1AB8.value[D_001E00A8.value->player_index].word_40;
    D_001A1AB4.value->word_40 = D_001A1AB8.value[D_001E00A8.value->player_index].word_44;
    D_001A1AB4.value->word_18 = D_001A1AB8.value[D_001E00A8.value->player_index].word_48;
    D_001A1AB4.value->word_1C = D_001A1AB8.value[D_001E00A8.value->player_index].word_4C;
    D_001A1AB4.value->word_44 = D_001A1AB8.value[D_001E00A8.value->player_index].word_50;
}
