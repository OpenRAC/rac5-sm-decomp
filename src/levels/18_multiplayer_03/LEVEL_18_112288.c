#define FRAME_GUARD_WORD D_1B60A4
#define FRAME_FIRST_GUARD_BYTE D_1B60B0
#define FRAME_SECOND_GUARD_BYTE D_1B60B1
#define FRAME_TIMED_UPDATE func_112638
#define FRAME_UPDATE_SECOND func_113CB8
#define FRAME_UPDATE_THIRD func_115030
#define FRAME_UPDATE_FOURTH func_115548
#define FRAME_UPDATE_FIFTH func_1159C0
#define FRAME_UPDATE_SIXTH func_117450
#define FRAME_UPDATE_SEVENTH func_117C90
#include "multiplayer_frame.h" /* sha256: a5d8ffff7419e8f42ea83d6f33e5fae80c750b970a9c2da2496ab1ce95eb8b71 */

void func_112288(float delta_time)
{
    multiplayer_update_frame(delta_time);
}
