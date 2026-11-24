#ifndef _POINT3D_H_
#define _POINT3D_H_

class CPoint3D : public CPoint {
public:
	int z;
	CPoint3D() { x = y = z = 0; }
	CPoint3D( const int &x1, const int &y1, const int &z1) {
		x = x1;  y = y1;  z = z1;
	}
	CPoint3D &operator=(const CPoint3D &p2) {
		x = p2.x;  y = p2.y;  z = p2.z;
		return *this;
	}
	CPoint3D &operator=(const CPoint &p2) {
		x = p2.x;  y = p2.y;  z = 0;
		return *this;
	}
	CPoint3D operator+(const CPoint3D &p2) {
		int xn = x + p2.x, yn = y + p2.y, zn = z + p2.z;
		return CPoint3D( xn, yn, zn );
	}
	CPoint3D operator-(const CPoint3D &p2) {
		int xn = x - p2.x, yn = y - p2.y, zn = z - p2.z;
		return CPoint3D( xn, yn, zn );
	}
	CPoint3D &operator+=(const CPoint3D &p2) {
		x += p2.x;  y += p2.y;  z += p2.z;
		return *this;
	}
	CPoint3D &operator-=(const CPoint3D &p2) {
		x -= p2.x;  y -= p2.y;  z -= p2.z;
		return *this;
	}
	CPoint3D operator+(const CPoint &p2) {
		int xn = x + p2.x, yn = y + p2.y;
		return CPoint3D( xn, yn, z );
	}
	CPoint3D operator-(const CPoint &p2) {
		int xn = x - p2.x, yn = y - p2.y;
		return CPoint3D( xn, yn, z );
	}
	CPoint3D &operator+=(const CPoint &p2) {
		x += p2.x;  y += p2.y; 
		return *this;
	}
	CPoint3D &operator-=(const CPoint &p2) {
		x -= p2.x;  y -= p2.y;
		return *this;
	}
	friend CPoint3D operator+(const CPoint &p2D, const CPoint3D &p3D) {
		CPoint3D p;
		p.x = p2D.x + p3D.x;
		p.y = p2D.y + p3D.y;
		p.z = p3D.z;
		return p;
	}
	friend CPoint3D operator-(const CPoint &p2D, const CPoint3D &p3D) {
		CPoint3D p;
		p.x = p2D.x - p3D.x;
		p.y = p2D.y - p3D.y;
		p.z = p3D.z;
		return p;
	}
	virtual void Serialize(CArchive& ar);
};
	
#endif
