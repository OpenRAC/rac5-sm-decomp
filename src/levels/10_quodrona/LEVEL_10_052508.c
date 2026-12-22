/* RAC5 role
 * Symbol: func_052508
 * Name: InitEffectSettingsTables
 * Kind: inferred
 * Subsystem: Effects / Static data
 * Confidence: medium
 * Behavior: Fills static data when it is called with a set first argument
 *   and a second argument of 0xFFFF. It writes the vector 0, 0, 0, 1 and four
 *   settings records of 0x50 bytes made of constant sizes, rates, angles,
 *   distances, two colors and two counts; one value of each record is computed
 *   with powf. Any other pair of arguments does nothing.
 * Evidence: The argument test is the one of a generated static
 *   initialization, and every value is a constant stored in D_00242180,
 *   D_00242190, D_002421E0, D_00242230 and D_00242280. The same record layout
 *   is filled for other effects in the module; the meaning of each field is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x052508; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x052508 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float at_00;
    float at_04;
    float at_08;
    float at_0C;
    float at_10;
    float at_14;
    float at_18;
    float at_1C;
    float at_20;
    float at_24;
    float at_28;
    float at_2C;
    float at_30;
    float at_34;
    float at_38;
    float at_3C;
    unsigned int at_40;
    unsigned int at_44;
    int at_48;
    int at_4C;
} Settings;

extern Vec4 D_00242180;
extern Settings D_00242190;
extern Settings D_002421E0;
extern Settings D_00242230;
extern Settings D_00242280;

extern float powf(float x, float y);

void func_052508(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00242180.x = 0.0f;
        D_00242180.y = 0.0f;
        D_00242180.z = 0.0f;
        D_00242180.w = 1.0f;
        D_00242190 = (Settings){
            at_00: 0.0020000000949949026f,
            at_04: powf(1.0f, 1.0f),
            at_08: 0.30000001192092896f,
            at_0C: 0.08000000566244125f,
            at_10: 0.10000000894069672f,
            at_14: 0.30000001192092896f,
            at_18: 0.4000000059604645f,
            at_1C: 0.5f,
            at_20: 0.6000000238418579f,
            at_34: 15.0f,
            at_38: 30.0f,
            at_3C: 1.0f,
            at_40: 0xFFFFFFFF,
            at_44: 0xFFFFBBBB,
            at_48: 15,
            at_4C: 20,
        };
        D_002421E0 = (Settings){
            at_04: powf(0.9700000286102295f, 1.0f),
            at_08: 0.10000000149011612f,
            at_0C: 0.04000000283122063f,
            at_10: 0.06000000238418579f,
            at_14: 0.4000000059604645f,
            at_18: 0.6000000238418579f,
            at_1C: 1.0f,
            at_20: 1.2000000476837158f,
            at_24: -0.05000000447034836f,
            at_28: 0.05000000447034836f,
            at_34: 5.099999904632568f,
            at_38: 10.199999809265137f,
            at_3C: 1.0f,
            at_40: 0x40FFFFFF,
            at_44: 0x80FFFFFF,
            at_48: 3,
            at_4C: 5,
        };
        D_00242230 = (Settings){
            at_00: 0.0020000000949949026f,
            at_04: powf(1.0f, 1.0f),
            at_08: 0.30000001192092896f,
            at_0C: 0.08000000566244125f,
            at_10: 0.10000000894069672f,
            at_14: 0.30000001192092896f,
            at_18: 0.4000000059604645f,
            at_1C: 0.5f,
            at_20: 0.6000000238418579f,
            at_34: 10.199999809265137f,
            at_38: 15.0f,
            at_3C: 1.0f,
            at_40: 0xFFFFFFFF,
            at_44: 0xFFFFBBBB,
            at_48: 6,
            at_4C: 12,
        };
        D_00242280 = (Settings){
            at_04: powf(0.9700000286102295f, 1.0f),
            at_08: 0.5f,
            at_0C: 0.04000000283122063f,
            at_10: 0.06000000238418579f,
            at_14: 0.4000000059604645f,
            at_18: 0.6000000238418579f,
            at_1C: 1.0f,
            at_20: 1.2000000476837158f,
            at_24: -0.05000000447034836f,
            at_28: 0.05000000447034836f,
            at_34: 5.099999904632568f,
            at_38: 10.199999809265137f,
            at_3C: 1.0f,
            at_40: 0x40FFFFFF,
            at_44: 0x80FFFFFF,
            at_48: 1,
            at_4C: 1,
        };
    }
}
