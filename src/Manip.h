#ifndef _MANIP_H_
#define _MANIP_H_


enum ManipulatorType {NOMANIPULATOR, MHAND, LRHAND, MFIGHTHAND, LRFIGHTHAND, MOUTH}; 
class Useable;
 
class Manipulator: public CObject { 
	int in_use, mark; 
	ManipulatorType mt; 
public: 
	Useable *useable; 
	Manipulator(ManipulatorType m = NOMANIPULATOR, int i=0) { 
		mt = m; 
		in_use = i; 
		mark = 0; 
		useable = NULL; 
	} 
	Manipulator(int i) { mt = NOMANIPULATOR;  in_use = i;  mark = 0; 
	   useable = NULL; } 
	int operator==(const Manipulator &m) { 
		if (mt == m.mt) return 1;
		return 0;
	} 
	~Manipulator() {}; 
	int Mark() { return mark = 1;} 
	int ClearMark() { return mark = 0;} 
	int Marked() { return mark; } 
	int InUse() { if (in_use) return 1;  else return 0; } 
	ManipulatorType Type() { return mt; } 
	void Use(Useable *u) { in_use = 1;  useable = u; } 
	Useable * Using() { return useable; } 
	void UnUse() { in_use = 0; useable = NULL; } 
}; 
 
 
#endif


