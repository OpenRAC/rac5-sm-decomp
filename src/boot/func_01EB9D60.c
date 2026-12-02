void func_01EB9D60(float *samples)
{
    float two_r = samples[4], two_i = samples[5];
    float four_r = samples[8], four_i = samples[9];
    float eight_r = samples[16], eight_i = samples[17];
    float ten_r = samples[20], ten_i = samples[21];
    float twelve_r = samples[24], twelve_i = samples[25];
    float one_r = samples[2], one_i = samples[3];
    float three_r = samples[6], three_i = samples[7];
    float five_r = samples[10], five_i = samples[11];
    float seven_r = samples[14], seven_i = samples[15];
    float eleven_r = samples[22], eleven_i = samples[23];
    float thirteen_r = samples[26], thirteen_i = samples[27];
    float fourteen_r = samples[28], fourteen_i = samples[29];

    samples[2] = eight_r;
    samples[3] = eight_i;
    samples[4] = four_r;
    samples[5] = four_i;
    samples[6] = twelve_r;
    samples[7] = twelve_i;
    samples[8] = two_r;
    samples[9] = two_i;
    samples[10] = ten_r;
    samples[11] = ten_i;
    samples[14] = fourteen_r;
    samples[15] = fourteen_i;
    samples[16] = one_r;
    samples[17] = one_i;
    samples[20] = five_r;
    samples[21] = five_i;
    samples[22] = thirteen_r;
    samples[23] = thirteen_i;
    samples[24] = three_r;
    samples[25] = three_i;
    samples[26] = eleven_r;
    samples[27] = eleven_i;
    samples[28] = seven_r;
    samples[29] = seven_i;
}

/*
 * USA boot func_01EB9D60, 0x01EB9D60..0x01EB9E24.
 * Permutes six pairs of complex samples in place. It preserves the
 * remaining pairs and copies each float component without arithmetic.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler reproduces
 * 196 body bytes. Complete boot integration and promotion remain pending.
 */
