/* RAC5 role
 * Symbol: func_161DE8
 * Name: InitMotionConstants
 * Kind: inferred
 * Subsystem: Multiplayer / Static initialization
 * Confidence: medium
 * Behavior: Initializes module data when it is called with a non-zero first
 *   argument and the priority 0xFFFF. It sets a four-value vector to 0, 0, 0
 *   and 1 and stores 1.6 divided by each of two constants. Any other call does
 *   nothing.
 * Evidence: The accepted caller passes 1 and 0xFFFF, which is the form of a
 *   compiler-generated static initializer. A retained function multiplies the
 *   speed of an object by D_002E5360 to obtain an animation rate. The use of
 *   D_002E5364 is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x161DE8; one complete USA placement
 */

/* LEVEL_16.REL:0x161DE8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Rotation;

extern float D_001D5A98;
extern float D_001D5AD8;
extern Rotation D_002E5350;
extern float D_002E5360;
extern float D_002E5364;

void func_161DE8(int initialize, int priority)
{
    if (priority == 0xFFFF) {
        if (initialize != 0) {
            D_002E5350.x = 0.0f;
            D_002E5350.y = 0.0f;
            D_002E5350.z = 0.0f;
            D_002E5350.w = 1.0f;
            D_002E5360 = 1.6f / D_001D5A98;
            D_002E5364 = 1.6f / D_001D5AD8;
        }
    }
}
