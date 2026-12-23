/* RAC5 role
 * Symbol: func_08E558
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
 *   modules, uses the same records of D_002454D0: motor bytes, a level and two
 *   impulses.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x08E558; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x08E558 */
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

extern Pad D_002454D0[2];

void func_08E558(void)
{
    unsigned int i;
    unsigned int j;

    memset(D_002454D0, 0, sizeof(D_002454D0));
    for (i = 0; i < 2; i++) {
        D_002454D0[i].align[0] = 0;
        D_002454D0[i].align[1] = 1;
        for (j = 2; j < 6; j++)
            D_002454D0[i].align[j] = 0xFF;
        scePadSetActAlign(i, 0, D_002454D0[i].align);
    }
}
