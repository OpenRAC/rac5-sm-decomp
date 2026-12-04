#define FRAME_GUARD_WORD D_1172E4
#define FRAME_FIRST_GUARD_BYTE D_1172F0
#define FRAME_SECOND_GUARD_BYTE D_1172F1
#define FRAME_TIMED_UPDATE func_0E6320
#define FRAME_UPDATE_SECOND func_0E78A0
#define FRAME_UPDATE_THIRD func_0E8B88
#define FRAME_UPDATE_FOURTH func_0E90A0
#define FRAME_UPDATE_FIFTH func_0E94E8
#define FRAME_UPDATE_SIXTH func_0EA940
#define FRAME_UPDATE_SEVENTH func_0EB048
#include "multiplayer_frame.h" /* sha256: a5d8ffff7419e8f42ea83d6f33e5fae80c750b970a9c2da2496ab1ce95eb8b71 */

void func_0E6040(float delta_time)
{
    multiplayer_update_frame(delta_time);
}
