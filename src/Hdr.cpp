#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include <math.h> 

//#define PI 3.1415926 
 
double drand() { 
   return ( double(rand()) / (double(RAND_MAX)+double(1)) ); 
} 

double drand2() {
   return ( double(rand() + double(1)) / (double(RAND_MAX)+double(1)) ); 
}
 
double OneWayGauss(const double &aver, const double &stdv) { 
   double tmp = stdv * stdv; 
   tmp = - 2 * tmp * log(drand2()); 
   tmp = sqrt(tmp); 
   return aver - tmp; 
} 
 
double TwoWayGauss(const double &aver, const double &stdv) { 
   double tmp = stdv * stdv; 
   //tmp = - tmp * log(2.0 * PI * stdv) - 2 * tmp * log(drand2()); 
   double dr = drand2();
   tmp = - 2 * tmp * log( dr );
   tmp = sqrt(tmp); 
   if (drand() > 0.5) tmp = -tmp; 
   return aver - tmp; 
}

