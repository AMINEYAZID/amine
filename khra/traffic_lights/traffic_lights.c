#include "traffic_lights.h"

void init(unsigned char *lights)
{
    *lights ^= *lights;
}

void turn_on(unsigned char *lights, unsigned char light_num)
{
    *lights |= (1u << (light_num - 1));
}

void turn_off(unsigned char *lights, unsigned char light_num)
{
    *lights &= ~(1u << (light_num - 1));
}

void next_step(unsigned char *lights)
{
    *lights = ((*lights << 1) | (*lights >> 3)) & 0x0Fu;
}

void reverse(unsigned char *lights)
{
    *lights = (~*lights) & 0x0Fu;
}

void swap(unsigned char *lights_1, unsigned char *lights_2)
{
    unsigned char tmp = *lights_1;
    *lights_1 = *lights_2;
    *lights_2 = tmp;
}
