#ifndef _DEFS_H_
#define _DEFS_H_

extern int color[256];
//extern void nrerror(const char *s);
extern int ScreenWidth, ScreenHeight;
extern double drand();
extern double OneWayGauss(const double &, const double &);
extern double TwoWayGauss(const double &, const double &);

#define sqr(x) (x)*(x)

#include "object.h"

#endif
