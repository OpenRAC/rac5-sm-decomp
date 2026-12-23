/* RAC5 role
 * Symbol: func_187958
 * Name: InitSliderStatics
 * Kind: descriptive
 * Subsystem: Enemies / Static data
 * Confidence: medium
 * Behavior: Start-up code of one source file: it does its work only for the
 *   initialise flag with the default priority 0xFFFF. It sets a four-word
 *   record to three zeros and 1, clears the handler table and enters four
 *   motion handlers and one factor.
 * Evidence: LEVEL_04:0x17C310 calls it with 1 and 0xFFFF. func_187818
 *   switches the object on or off, func_187668 moves it by a planar step,
 *   func_1872A8 handles a contact with another object and func_16D0D0 gives
 *   its planar motion. LEVEL_04:0x17B310 passes the table D_3B0650 when it
 *   attaches a ram torso.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x187958; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x187958 */
/* Installs four typed motion callbacks during initialization. Exact on the pinned route; callback argument roles were checked at dispatchers. */
extern void *memset(void *,int,unsigned int);
extern float D_3E5B88[4],D_278EA4;
typedef struct {
    float k_00;
    char pad_04[8];
    float s_0C;
    float x_10;
    float z_14;
} State;

typedef struct {
    char pad_00[0x20];
    float dx_20;
    char pad_24[4];
    float dz_28;
    char pad_2C[0x2C];
    State *state_58;
} Object;

typedef struct {
 void (*a)(char *,int);
 void (*b)(char *,char *,float *,float *,int);
 void (*c)(char *,char *);
 void (*d)(Object *,float *);
 float x;
} Handlers;
extern Handlers D_3E5B98;
extern void func_187818(char *,int);
extern void func_187668(char *,char *,float *,float *,int);
extern void func_1872A8(char *,char *);
extern void func_16D0D0(Object *,float *);
void func_187958(int enabled,int phase)
{
 if(phase==65535 && enabled){
  D_3E5B88[0]=0;D_3E5B88[3]=1;D_3E5B88[2]=0;D_3E5B88[1]=0;
  memset(&D_3E5B98,0,20);
  D_3E5B98.a=func_187818;D_3E5B98.b=func_187668;D_3E5B98.c=func_1872A8;D_3E5B98.d=func_16D0D0;D_3E5B98.x=D_278EA4;
 }
}
