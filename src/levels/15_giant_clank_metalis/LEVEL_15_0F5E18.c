/* Scale the selected table vector, or clear the output when the disable bit is set. */
typedef struct {
    int first;
    int second;
} Dimensions;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vector;

typedef struct Input {
    char prefix[4];
    Dimensions *dimensions;
    char pad08[8];
    int index;
    char pad14[0x80];
    unsigned int flags;
} Input;

extern int D_0016F3A8[];
extern Vector D_0016F288[];

int func_0F5E18(Vector *out, const Input *input)
{
    int product;

    if (input->flags & 1) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        out->w = 0.0f;
        return 0;
    }

    {
        const Dimensions *dims = input->dimensions;
        const Vector *selected = &D_0016F288[D_0016F3A8[input->index]];
        float scale;

        product = dims->first * dims->second;
        scale = (float)product;
        out->x = selected->x * scale;
        out->y = selected->y * scale;
        out->z = selected->z * scale;
        out->w = selected->w * scale;
    }
    return product;
}
