/*
 * USA boot candidate at 0x01E863A8; anonymous body extent 56 bytes, the end
 * of the 192-byte next-label interval of sceKernelGetSystemTimeWide__Fv.
 * Measured 29 November 2026: all 56 bytes compare exactly after an
 * independent SN link at the retail address under the rebuilt default GNU
 * route and gnu-ee-trial, with -O2 -G0 and the default GNU assembler. Those
 * tools are not a qualified project toolchain; this is not an accepted
 * match. Promotion requires the qualified complete boot gate and semantic
 * boundary review.
 *
 * The static initializer of the PS2 system translation unit, called by the
 * accepted _GLOBAL_$I$ENGINE_UTIL_PS2System.cpp8ucaaa with (1, 0xFFFF): it
 * sets the four floats at 0x01F77960 to (0, 0, 0, 1). Same shape and store
 * order as the sound unit's initializer func_1E932D8.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} D_01F77960_t;

extern D_01F77960_t D_01F77960;

void func_1E863A8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F77960.x = 0.0f;
        D_01F77960.w = 1.0f;
        D_01F77960.z = 0.0f;
        D_01F77960.y = 0.0f;
    }
}
