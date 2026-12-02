/*
 * Derives rate coefficients and three color-component deltas.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x123E20. gnu-ee-trial-divpad with
 * gnu-ee-trial (-quiet -O2 -G0) linked 380 of 380 body bytes at each
 * placement, with 81 differing words and the first at +0x0.
 *
 * Reopen with a caller-confirmed field layout and a control-flow form that
 * separates the two count tests around the interval computation.
 */
typedef struct {
    float value_00;
    char pad_04[4];
    float value_08;
    float value_0C;
    char pad_10[8];
    int count;
    float value_1C;
    unsigned int color_start;
    unsigned int color_end;
    char pad_28[8];
    float value_30;
    float value_34;
    float value_38;
    float value_3C;
    float value_40;
    float red;
    float delta_red;
    float green;
    float delta_green;
    float blue;
    float delta_blue;
    float value_5C;
} Parameters;

extern float func_020E18(void);

void func_123E20(Parameters *params)
{
    float ratio;
    float inverse_range;
    float range_ratio;
    float inverse_ratio;
    float interval = 1.0f;
    float scaled_interval = 1.0f;
    float inverse_interval;
    unsigned int start, end;
    int r, g, b, dr, dg, db;

    func_020E18();
    ratio = params->value_0C / params->value_00;
    inverse_range = 1.0f / params->value_0C;
    range_ratio = params->value_0C / (params->value_0C - params->value_08);
    inverse_ratio = 1.0f / ratio;
    if (params->count >= 2) {
        interval = 1.0f / (float)(params->count - 1);
        scaled_interval = params->value_1C * interval * inverse_range;
    }
    inverse_interval = 1.0f / scaled_interval;
    start = params->color_start;
    end = params->color_end;
    r = start & 0xFF;
    g = (start >> 8) & 0xFF;
    b = (start >> 16) & 0xFF;
    dr = r - (int)(end & 0xFF);
    dg = g - (int)((end >> 8) & 0xFF);
    db = b - (int)((end >> 16) & 0xFF);

    params->value_5C = inverse_range;
    params->value_30 = inverse_ratio;
    params->value_34 = range_ratio;
    params->value_38 = scaled_interval;
    params->value_3C = inverse_interval;
    params->value_40 = interval * inverse_interval;
    params->delta_red = (float)dr;
    params->delta_green = (float)dg;
    params->delta_blue = (float)db;
    params->red = (float)r;
    params->green = (float)g;
    params->blue = (float)b;
}
