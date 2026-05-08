#include "main.h"

unsigned int read_synchsafe(unsigned char size[4])
{
    return (size[0] << 21)|(size[1] << 14)|(size[2] << 7)|size[3];
}
