#ifndef _RAND_H_
#define _RAND_H_

inline int rand_int(const int &m) {
	return (::rand() % m); 
}

/*
 * Generates a random long integer X where A<=X<=B
 * The integer X falls along a uniform distribution.
 * Note: rand_range(0,N-1) == rand_int(N)
 */
//#define rand_range(A,B) \
//	((A) + (rand_int(1+(B)-(A))))
inline int rand_range( const int &a, const int &b ) {
	return a + rand_int( 1 + b - a);
}

/*
 * Generate a random long integer X where A-D<=X<=A+D
 * The integer X falls along a uniform distribution.
 * Note: rand_spread(A,D) == rand_range(A-D,A+D)
 */
//#define rand_spread(A,D) \
//	((A) + (rand_int(1+(D)+(D))) - (D))
inline int rand_spread( const int &a, const int &d) {
	return a + rand_int( 1 + d + d ) - d;
}


/*
 * Generate a random long integer X where 1<=X<=M
 * Also, "correctly" handle the case of M<=1
 */
//#define randint(M) \
//	(rand_int(M) + 1)
inline int randint( const int &m ) {
	return (::rand() % m) + 1; 
}
#endif
