/* RAC5 role
 * Symbol: func_126910
 * Name: FlyingCarLightweightDirectional_Update
 * Kind: descriptive
 * Subsystem: Objects / Flying cars
 * Confidence: high
 * Behavior: Update of a straight lane of flying cars. It counts the frame
 *   timer up. In state 1 it fills the lane once: cars are created at evenly
 *   spaced life times until the life time of the lane is reached or no car can
 *   be created, the spacing being the speed times an interval or the life time
 *   divided by a car count. Then the state becomes 0.
 * Evidence: The class callback table names the address
 *   FlyingCarLightweightDirectional::update. func_125F80 creates one car with
 *   a given life time and returns 0 when none is free. The unit of the
 *   interval field is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x126910; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x126910 */
typedef struct {
    float speed;
    float lifeTime;
    char pad08[0x34 - 0x08];
    unsigned int carCount;
    float interval;
} Settings;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Settings *settings;
    char pad58[0x70 - 0x58];
    float timer;
} FlyingCar;

extern int func_125F80(FlyingCar *car, float life);

void func_126910(FlyingCar *car)
{
    Settings *settings = car->settings;
    float life;

    car->timer += 1.0f;
    switch (car->state) {
    case 0:
        break;
    case 1:
        if (settings->carCount == 0) {
            for (life = 0.0f; life < settings->lifeTime; life += settings->speed * 0.03333333507180214f * settings->interval) {
                if (!func_125F80(car, life))
                    break;
            }
        } else {
            for (life = 0.0f; life < settings->lifeTime; life += settings->lifeTime / settings->carCount) {
                if (!func_125F80(car, life))
                    break;
            }
        }
        car->state = 0;
        break;
    }
}
