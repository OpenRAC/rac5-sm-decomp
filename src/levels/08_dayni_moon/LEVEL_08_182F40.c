/* RAC5 role
 * Symbol: func_182F40
 * Name: InitFlingerStatics
 * Kind: descriptive
 * Subsystem: Vehicles / Static data
 * Confidence: medium
 * Behavior: Start-up code of one source file: it does its work only for the
 *   initialise flag with the default priority 0xFFFF. It sets a four-word
 *   record to three zeros and 1, clears a handler record and enters three
 *   handlers and one factor, and fills a settings record with constants, a
 *   doubled global and two addresses.
 * Evidence: LEVEL_04:0x177888 calls it with 1 and 0xFFFF. func_181F90
 *   switches the vehicle on or off, func_204350 adds a planar push and
 *   func_16BE78 gives the planar motion, so the second record is a table of
 *   motion handlers. LEVEL_04:0x1D4D88 receives this table with the vehicle.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x182F40; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x182F40 */
typedef void (*SwitchFn)(void *actor, int on);
typedef void (*PushFn)(void *object, int unused, void *direction);
typedef void (*MotionFn)(void *actor, float *push);
typedef struct { int f0, f4, f8; float fC; } S1;
typedef struct { SwitchFn f0; PushFn f4; int f8; MotionFn fC; float f10; } S2;
typedef struct { float f0, f4, f8, fC; int f10; char *f14; char *f18; } S3;
extern S1 D_003E5AF0;
extern S2 D_003E5B00;
extern S3 D_003E5B18;
extern float D_00257728;
extern float D_00270D68;
extern char D_0026B738[];
extern char D_0026B730[];
extern void func_181F90(void *actor, int on);
extern void func_204350(void *object, int unused, void *direction);
extern void func_16BE78(void *actor, float *push);
extern void *memset(void *p, int v, unsigned n);

void func_182F40(int a, int b)
{
    if (b == 0xFFFF && a) {
        D_003E5AF0.f0 = 0;
        D_003E5AF0.f4 = 0;
        D_003E5AF0.f8 = 0;
        D_003E5AF0.fC = 1.0f;
        memset(&D_003E5B00, 0, 0x14);
        D_003E5B00.f0 = func_181F90;
        D_003E5B00.f4 = func_204350;
        D_003E5B00.fC = func_16BE78;
        D_003E5B00.f10 = D_00257728;
        memset(&D_003E5B18, 0, 0x1C);
        D_003E5B18.f0 = 10.0f;
        D_003E5B18.f4 = 0.8660254f;
        D_003E5B18.f8 = 60.0f;
        D_003E5B18.fC = D_00270D68 * 2.0f;
        D_003E5B18.f10 = 60;
        D_003E5B18.f14 = D_0026B738;
        D_003E5B18.f18 = D_0026B730;
    }
}
