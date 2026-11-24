// LightSource.h  Light Source class


#ifndef _EXPLOSION_H_
#define _EXPLOSION_H_

#include "Point3D.h"
#include "Object.h"
#include "LightSource.h"

class CDSound;

class Particle {
public:
	int x, y, r;
	int dx, dy, dr, dd, d;
	int m_iStartTick;
};


class Explosion: public LightSource {
	DECLARE_SERIAL( Explosion )
public:
	Explosion(int iNumDir=5);
	~Explosion();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	int UpdateImage();
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &ptScreen, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CreateBitmap();
	void SetBlast( const int &iBlast );
	unsigned long int m_iInitTime;
	void SetRadius( const int &iRad ) { m_iRad = iRad; }
	void SetDamage( const int &iDamBase, const int &iDamRange ) { m_iDamBase = iDamBase, m_iDamRange = iDamRange; }
	void SetIntensity( const int &iIntensity ) { m_iBaseIntensity = iIntensity; }
	void SetPlayerNumber( const int &iPlayerNum ) { m_iPlayerNum = iPlayerNum; }
private:
	int		m_iRad; // radius of explosion in map distance
	int		m_iDamBase, m_iDamRange; // damage inflicted
	int		m_iPlayerNum; // player which caused explosion... not used much
	int		count_particles,
			count_frames;
	int		radius_all,
			radius;
	int		save,
			blur,
			ring,
			expl,
			center_particle;
	int		r, dr;
	int		X0, X1, Y0, Y1; // blur parameters
	int		tick;

	int m_iWidth, m_iHeight;
	Particle **m_pCloud;
	Particle *CreateParticle();
	void buff_spray(WORD *buff, int x, int y, int r, int density, WORD col);
	void particle_iterate(Particle *p);
	void Circle(WORD *buff, int rad, int col, int dx, int percent);
	WORD *buff_blur(WORD *buff, int x, int y, int xmax, int ymax);
	WORD *offscreen, *blur_buff;
	void buff_set_point(WORD *buff, int x, int y, WORD col);
	int pixel_count;

	int m_iBlast, m_iBaseIntensity;
	CObList m_PlayersHit;
	static Image m_DDImage;
	friend class CMainFrame;
	
	virtual int BoomSound() { return PlaySound( 0, 5 ); }
	void ScrambleSounds();
	static CDSound *m_pSound[5];
	virtual CDSound **GetSound() { return m_pSound; }
};

#endif
