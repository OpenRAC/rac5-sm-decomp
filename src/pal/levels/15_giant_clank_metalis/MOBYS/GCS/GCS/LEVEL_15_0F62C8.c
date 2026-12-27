/* RAC5 role
 * Symbol: func_0F62C8
 * Name: InitScenePath
 * Kind: descriptive
 * Subsystem: Giant Clank / Level start-up
 * Confidence: high
 * Behavior: Builds the Giant Clank scene path with a step of 2.4 and attaches its channel
 *   handlers. Returns failure for a missing path.
 * Evidence: StartGiantClankLevel supplies the array. Only the first element reaches
 *   BuildPathNodes and AttachChannelHandlers runs even for a null element.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F74F0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern char D_002A8B5C[];

void func_12F840(void *e, void *v);
void func_12F898(void *e, void *v, float f);
void func_0F6120(void *tab, void *v);

int func_0F62C8(void **arr)
{
    int flag;
    int i;

    flag = 0;
    for (i = 0; i < 1; i++) {
        if (arr[i] == 0) {
            flag = 1;
        } else {
            func_12F840(D_002A8B5C + i * 12, arr[i]);
            func_12F898(D_002A8B5C + i * 12, arr[i], (2.0f * STEP));
        }
    }
    func_0F6120(D_002A8B5C, arr[0]);
    return flag == 0;
}
