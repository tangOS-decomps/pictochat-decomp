#include "include/comm_channel.h"

int CommChannel_GetHostCount(CommChannel *channel)
{
    return channel->hostCount;
}
