/*
 * USA boot SCUS_976.15 func_01EB9E28 at 0x01EB9E28.
 * Pinned pinned compiler and GNU assembler. The isolated SN link reproduces
 * all 68 body bytes.
 * The inverse rdft path swaps four pairs of float components in the first
 * eight interleaved complex entries. The loads preserve all eight original
 * values before the stores.
 */

void func_01EB9E28(float *values)
{
    float third = values[2];
    float fourth = values[3];
    float seventh = values[6];
    float eighth = values[7];
    float ninth = values[8];
    float tenth = values[9];
    float thirteenth = values[12];
    float fourteenth = values[13];

    values[2] = ninth;
    values[3] = tenth;
    values[6] = thirteenth;
    values[7] = fourteenth;
    values[8] = third;
    values[9] = fourth;
    values[12] = seventh;
    values[13] = eighth;
}
