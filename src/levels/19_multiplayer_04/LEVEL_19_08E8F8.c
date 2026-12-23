/* RAC5 role
 * Symbol: func_08E8F8
 * Name: InitPadActuators
 * Kind: descriptive
 * Subsystem: Input / Controller vibration
 * Confidence: high
 * Behavior: Clears the two pad state records, then for each port writes the
 *   actuator alignment bytes 0, 1 and four times 0xFF into the record and
 *   passes them to scePadSetActAlign for slot 0. It returns nothing.
 * Evidence: scePadSetActAlign is the pad library call that assigns actuators
 *   to packet bytes, and the bytes 0 and 1 name the small and the large motor.
 *   The function behind it, LEVEL_01:0x09FE90 and its copies in the other
 *   modules, uses the same records of D_00254350: motor bytes, a level and two
 *   impulses.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x08E8F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x08E8F8 */
extern void *memset(void *, int, unsigned int);
extern int scePadSetActAlign(int port, int slot, unsigned char *data);

typedef struct {
    unsigned char motor[6];
    unsigned char align[6];
    float level;
    float impulse_a;
    float impulse_b;
    char pad_18[0x104];
} Pad;

extern Pad D_00254350[2];

void func_08E8F8(void)
{
    unsigned int i;
    unsigned int j;

    memset(D_00254350, 0, sizeof(D_00254350));
    for (i = 0; i < 2; i++) {
        D_00254350[i].align[0] = 0;
        D_00254350[i].align[1] = 1;
        for (j = 2; j < 6; j++)
            D_00254350[i].align[j] = 0xFF;
        scePadSetActAlign(i, 0, D_00254350[i].align);
    }
}
