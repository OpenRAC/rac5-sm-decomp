/* RAC5 role
 * Symbol: func_119B90
 * Name: ScaleMatrixRows
 * Kind: descriptive
 * Subsystem: Math / Matrix
 * Confidence: high
 * Behavior: Multiplies the x, y and z values of the four rows of a matrix
 *   with 16-byte rows by three factors and writes them without the fourth
 *   values, as twelve floats in a row. The third argument, 0 in the known
 *   calls, is not read.
 * Evidence: The input is read at words 0 to 2, 4 to 6, 8 to 10 and 12 to 14,
 *   and the output is packed. A caller passes the frame of an object and three
 *   equal factors.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0FFBB0, LEVEL_23.REL + 0x119B90; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_22.REL:0x0FFBB0 */
void func_119B90(float *out, float *in, int unused, float s0, float s1, float s2)
{
    float t0 = in[0] * s0;
    float t1 = in[1] * s1;
    float t2 = in[2] * s2;
    float t3 = in[4] * s0;
    float t4 = in[5] * s1;
    float t5 = in[6] * s2;
    float t6 = in[8] * s0;
    float t7 = in[9] * s1;
    float t8 = in[10] * s2;
    float t9 = in[12] * s0;
    float t10 = in[13] * s1;
    float t11 = in[14] * s2;

    out[0] = t0;
    out[1] = t1;
    out[2] = t2;
    out[3] = t3;
    out[4] = t4;
    out[5] = t5;
    out[6] = t6;
    out[7] = t7;
    out[8] = t8;
    out[9] = t9;
    out[10] = t10;
    out[11] = t11;
}
