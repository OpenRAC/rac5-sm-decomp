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

void func_036648(void *object, void *values)
{
    Projection *projection = object;
    const Dimensions *dimensions = values;
    float width = dimensions->width;

    projection->dimensions = dimensions;
    projection->inverse_width = 1.0f / width;
    projection->aspect_ratio = width / dimensions->height;
}
