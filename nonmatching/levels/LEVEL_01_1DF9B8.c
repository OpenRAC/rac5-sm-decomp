/* USA LEVEL_01.REL:1DF9B8. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 928 of 1108 bytes, 202 differing words. First byte at +0xC.
 * Reopen when the original source type of the packed color channel or the
 * conversion lowering is corroborated by a small accepted control.
 */

typedef union {
    unsigned int word;
    unsigned short halves[2];
    unsigned char bytes[4];
} PackedColor;

typedef struct {
    float position;
    PackedColor color;
    float value;
    float next_position;
    float value_slope;
    float color_slope[4];
} CurvePoint;

typedef struct {
    float start[2];
    float end[2];
    CurvePoint *points;
    int count;
    float start_step;
    float end_step;
} Curve;

void func_1DF9B8(Curve *curve)
{
    const float *smaller;
    float minimum = 0.0f;
    float spacing;
    CurvePoint *end;
    int count;
    int index = 0;

    curve->start_step = (curve->start[1] - curve->start[0]) * 0x1p-31f;
    curve->end_step = (curve->end[1] - curve->end[0]) * 0x1p-31f;
    smaller = curve->start[0] < curve->start[1] ? &curve->start[0] : &curve->start[1];
    count = curve->count;
    spacing = 1.0f / *smaller;
    end = curve->points + count;

    if (count <= 0)
        return;
    do {
        CurvePoint *point = &curve->points[index];
        float one = 1.0f;
        const float *clamped;

        clamped = point->position < minimum ? &minimum
                : one < point->position ? &one : &point->position;
        minimum = *clamped;
        point->position = minimum;
        point->value_slope = 0.0f;
        point->color_slope[0] = 0.0f;
        point->color_slope[1] = 0.0f;
        point->color_slope[2] = 0.0f;
        point->color_slope[3] = 0.0f;

        if (index == count - 1) {
            point->next_position = 1.0e30f;
            index = count;
        } else {
            CurvePoint *next = point + 1;
            float next_limit = 1.0f;
            float delta;

            clamped = next->position < point->position ? &point->position
                    : next_limit < next->position ? &next_limit : &next->position;
            point->next_position = *clamped;
            ++index;
            while (next < end - 1) {
                float scan_limit = 1.0f;
                clamped = next->position < point->position ? &point->position
                        : scan_limit < next->position ? &scan_limit : &next->position;
                if (spacing <= *clamped - minimum)
                    break;
                ++next;
            }

            {
                float final_limit = 1.0f;
                clamped = next->position < point->position ? &point->position
                        : final_limit < next->position ? &final_limit : &next->position;
                delta = *clamped - minimum;
            }
            if (0.00048828125f < delta) {
                float inverse = 1.0f / delta;
                point->value_slope = (next->value - point->value) * inverse;
                point->color_slope[0] =
                    ((float)(next->color.word & 255U) -
                     (float)(point->color.word & 255U)) * inverse;
                point->color_slope[1] =
                    ((float)((next->color.word >> 8) & 255U) -
                     (float)((point->color.word >> 8) & 255U)) * inverse;
                point->color_slope[2] =
                    ((float)(next->color.halves[1] & 255U) -
                     (float)(point->color.halves[1] & 255U)) * inverse;
                point->color_slope[3] =
                    ((float)(next->color.bytes[3] & 255U) -
                     (float)(point->color.bytes[3] & 255U)) * inverse;
            }
        }
    } while (index < count);
}
