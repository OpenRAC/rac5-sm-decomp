/* USA LEVEL_03.REL:0x034888, 52-byte aspect-ratio setter.
 * GNU EE division-padding profile links 56 bytes and first differs at +0x28.
 * The entire difference is a second padding word before the division
 * whose divisor was just loaded. Reopen after measuring that load-to-divide
 * rule with accepted no-load division controls. No matching credit.
 */
typedef struct {
    float width;
    float height;
} Dimensions;

typedef struct {
    char pad_00[0x1C];
    const Dimensions *dimensions;
    char pad_20[0x0C];
    float inverse_width;
    float aspect_ratio;
} Projection;

void func_034888(Projection *projection, const Dimensions *dimensions)
{
    float width = dimensions->width;

    projection->dimensions = dimensions;
    projection->inverse_width = 1.0f / width;
    projection->aspect_ratio = width / dimensions->height;
}
