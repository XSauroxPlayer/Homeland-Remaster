#ifndef _H_LINE_
#define _H_LINE_

class Line {
public:
	int dx, dy, c1, c2, x, y, x2, y2, d, dx0, dy0, which;
	CPoint m_ptEnd;
	Line() {};
	Line( const CPoint &p1, const CPoint &p2 ) { Init( p1, p2 ); }
	CPoint GetEnd() { return CPoint( x2, y2 ); }
	void Init( const CPoint &p1, const CPoint &p2 ) {
		dx = p2.x - p1.x;
		dy = p2.y - p1.y;
		dx = (dx/2)*2; // move in increments of 2
		dy = (dy/2)*2;
		x2 = p1.x + dx;
		y2 = p1.y + dy;
		int DX = (dx < 0) ? -dx : dx;
		int DY = (dy < 0) ? -dy : dy;
		which = (DY > DX) ? 1 : 0;
		dx0 = (dx < 0) ? -2 : 2; // again, move in increments of 2
		dy0 = (dy < 0) ? -2 : 2;
		c1 = 2 * (DX - DY);
		if (which) {
			c2 = 2 * DX;
			d = 2*DX - DY;
		} else {
			c2 = -2*DY;
			d = DX - 2*DY;
		}
		y = p1.y;
		x = p1.x;
	};
	CPoint Iterate() {
		if (which) return IterateHigh();
		else return IterateLow();
	}
	CPoint IterateLow() {
		if (d>0) d += c2;
		else {
			y += dy0;
			d += c1;
		}
		x += dx0;
		return CPoint( x, y );
	}
	CPoint IterateHigh() {
		if (d>0) {
			x += dx0;
			d += c1;
		} else d += c2;
		y += dy0;
		return CPoint( x, y );
	}
	int Done() {
		if (which && (y==y2)) return 1;
		if (!which && (x==x2)) return 1;
		return 0;
	}
};

class Line1 {
public:
	int dx, dy, c1, c2, x, y, x2, y2, d, dx0, dy0, which;
	CPoint m_ptEnd;
	Line1() {};
	Line1( const CPoint &p1, const CPoint &p2 ) { Init( p1, p2 ); }
	CPoint GetEnd() { return CPoint( x2, y2 ); }
	void Init( const CPoint &p1, const CPoint &p2 ) {
		dx = p2.x - p1.x;
		dy = p2.y - p1.y;
		x2 = p1.x + dx;
		y2 = p1.y + dy;
		int DX = (dx < 0) ? -dx : dx;
		int DY = (dy < 0) ? -dy : dy;
		which = (DY > DX) ? 1 : 0;
		dx0 = (dx < 0) ? -1 : 1; // again, move in increments of 2
		dy0 = (dy < 0) ? -1 : 1;
		c1 = 2 * (DX - DY);
		if (which) {
			c2 = 2 * DX;
			d = 2*DX - DY;
		} else {
			c2 = -2*DY;
			d = DX - 2*DY;
		}
		y = p1.y;
		x = p1.x;
	};
	CPoint Iterate() {
		if (which) return IterateHigh();
		else return IterateLow();
	}
	CPoint IterateLow() {
		if (d>0) d += c2;
		else {
			y += dy0;
			d += c1;
		}
		x += dx0;
		return CPoint( x, y );
	}
	CPoint IterateHigh() {
		if (d>0) {
			x += dx0;
			d += c1;
		} else d += c2;
		y += dy0;
		return CPoint( x, y );
	}
	int Done() {
		if (which && (y==y2)) return 1;
		if (!which && (x==x2)) return 1;
		return 0;
	}
};


#endif