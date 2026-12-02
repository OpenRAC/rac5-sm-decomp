/* USA LEVEL_10.REL 0x1A9248. Updates the linked actor from the pose at
 * the configured joint. The actor update callback discards the scale.
 */

typedef struct QuodronaPoseActor QuodronaPoseActor;
typedef struct QuodronaPoseState QuodronaPoseState;
typedef struct QuodronaLinkedActor QuodronaLinkedActor;

extern int D_0023429C;
extern float func_07D5E8(void *actor, void *linked_actor, int joint);

void func_1A9248(QuodronaPoseActor *actor)
{
    QuodronaPoseState *state = *(QuodronaPoseState **)((char *)actor + 0x58);
    QuodronaLinkedActor *linked_actor = *(QuodronaLinkedActor **)((char *)state + 0x6C);

    func_07D5E8(actor, linked_actor, D_0023429C);
}
