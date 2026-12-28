#ifndef MOTION_N3DS_H
#define MOTION_N3DS_H
#include "port.h"
typedef struct { float at[3][4]; int in_stage; } View3;     /* the camera: from the world to its space */
extern View3 view_now;
void read_turning(Turning *t, u32 a);
u32 turning_table(int which);
int sky_place(float *x, float *y);
#endif
