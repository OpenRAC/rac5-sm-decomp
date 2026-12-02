/* USA boot SCUS_976.15 at 0x01E8E458 (56 bytes).
 * Initializes the WAD loader unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F7E6A0;

void func_01E8E458(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E6A0.x = 0.0f;
        D_01F7E6A0.w = 1.0f;
        D_01F7E6A0.z = 0.0f;
        D_01F7E6A0.y = 0.0f;
    }
}
