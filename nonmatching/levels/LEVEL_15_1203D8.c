/*
 * Binds the settings and derives the scale, reciprocal and product
 * coefficients.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x1203D8. pinned with gnu-ee-trial (-quiet -O2
 * -G0) linked 144 of 152 body bytes at each placement, with 30 differing
 * words and the first at +0x20.
 *
 * Reopen with a qualified schedule that contributes one padding word before
 * each of the two divisions while preserving the aligned operations.
 */
typedef struct {
    char pad_00[0x2C];
    float scale;
} Config;

typedef struct {
    float value_00;
    char pad_04[4];
    float factor;
    float scale;
    char pad_10[4];
    float value_14;
    char pad_18[0xC];
    float value_24;
    float value_28;
    float value_2C;
    float value_30;
    char pad_34[0x24];
    float value_58;
} Settings;

typedef struct {
    char pad_00[0x1C];
    Config *config;
    char pad_20[0x18];
    const Settings *settings;
    float reciprocal_3C;
    float scale_40;
    float scale_44;
    char pad_48[4];
    float scale_4C;
    float reciprocal_50;
    float product_54;
    float difference_58;
    float square_5C;
} Obj;

void func_1203D8(Obj *object, const Settings *settings)
{
    float scaled = settings->scale * object->config->scale;

    object->settings = settings;
    {
        float reciprocal = 1.0f / settings->value_00;
        object->scale_40 = scaled;
        object->reciprocal_3C = reciprocal;
    }
    object->scale_44 = -settings->value_24 * settings->scale;
    object->scale_4C = settings->value_14 * settings->scale;
    object->reciprocal_50 = 1.0f / settings->value_30;
    object->product_54 = settings->factor * settings->value_2C;
    object->difference_58 = settings->factor * settings->value_28 - object->product_54;
    object->square_5C = settings->value_58 * settings->value_58;
}
