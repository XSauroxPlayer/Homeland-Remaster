#include "stdafx.h"
#include "Homeland.h"
#include "LightSource.h"
#include "math.h"
#include "DSound.h"
#include "Globals.h"
#include "Map.h"
#include "Explosion.h"
#include "mapcell.h"
#include "MainFrm.h"
#include "Player.h"
#include "line.h"
#include "Colors.h"
#include "Group.h"
#include "Dragon.h"
#include "Useables.h"
#include "math.h"
#include "DSound.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


Explosion::Explosion(int iNumDir) : LightSource( "Explosion" )
{
	m_iHidden = 1; // keep it hidden until drawn
	m_iRad = 500;
	m_iDamBase = 75, m_iDamRange = 150;
	m_iPlayerNum = -1;

	m_iIntensity = m_iTempIntensity = m_iBaseIntensity = 1000;
	m_bFlicker = TRUE;
	m_iBlast = 1;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_iOn = 2;
	m_iMinRad = m_iMaxRad = 0;
	m_iWidth = 71, m_iHeight = 88;

	count_particles=iNumDir;
	count_frames=	10;
	radius_all=		40;
	radius=			15;
	save=			0;
	blur=			3; // 3;
	center_particle=1;
	ring=			0;
	expl=			1;

	offscreen = new WORD [ m_iWidth * m_iHeight ];
	blur_buff = new WORD [ m_iWidth * m_iHeight ];

	// fill them with background color
	ZeroMemory( offscreen, m_iWidth * m_iHeight * 2 /* word to byte */ );
	ZeroMemory( blur_buff, m_iWidth * m_iHeight * 2 /* word to byte */ );
	for (int i=0; i< m_iWidth * m_iHeight; i++ ) {
		//offscreen[i] = blur_buff[i] = wBackground;
	};

	m_pCloud = new Particle * [ count_particles ];
	for (i=0; i<count_particles; i++) 
		m_pCloud[i] = CreateParticle();

	dr = radius_all / count_frames;
	dr++;
	r=1;
	X1=0; Y1=0;
	X0=m_iWidth -1;
	Y0=m_iHeight -1;
	pixel_count = 0;
	tick = 0;
}

void Explosion::SetBlast( const int &iBlast ) // damage done by blast
{ 
	if (iBlast == 0) {
		m_iBlast = iBlast; 
		m_iIntensity = m_iTempIntensity = m_iBaseIntensity = 20;
		m_pCloud[0]->m_iStartTick = 0; // start it now
		m_iHidden = 1;
		//for (int i=0; i<4; i++) UpdateImage(); // get the explosion started
	} else if (iBlast == 2) {
		m_iIntensity = m_iTempIntensity = m_iBaseIntensity = 50;
	}
} 

int Explosion::UpdateImage() {

	if (m_iHidden) return 0;

	WORD wForeground = (WORD) GetColor( 255, 255, 255 );
	if (expl)
	{
		for (int b=0; b < count_particles; b++)
		{
			if (tick >= m_pCloud[b]->m_iStartTick) {
				int iGreen = ::rand() % 200;
				int iRed = iGreen + ::rand() % ( 255 - iGreen );
				WORD wForeground = (WORD) GetColor( iRed, iGreen, ::rand() % 100 );
				buff_spray(	offscreen,
						m_pCloud[b]->x, m_pCloud[b]->y,
						m_pCloud[b]->r, m_pCloud[b]->d, wForeground);

				particle_iterate(m_pCloud[b]);
			}
		}
	}


	if (ring)
	{
		int wr=10+tick*2;

		for (int w=r; wr >=0 && w >=0; w--, wr--)
		{
			Circle(offscreen, w ,wForeground, 2, (2*wr+6)-tick*6);
			if (w < (wr /2))
			{
				w--;
			}
		}
	}

	r+=dr;

	for (int b=0; b<blur; b++)
	{
		buff_blur(offscreen, X0-1, Y0-1, X1+1, Y1+1);
        WORD *dummy     = offscreen;
        offscreen = blur_buff;
		blur_buff = dummy;

		if (pixel_count ==0 && tick>3)
		{
			b= blur;
			tick= count_frames;
		}
	}

	tick++;
	return TRUE;
}

Explosion::~Explosion() {
	if (m_DDImage.m_iNumInUse == 1) {
		for (int i=0; i<5; i++)
			delete m_pSound[i], m_pSound[i] = NULL;
	}

	delete [] offscreen;
	delete [] blur_buff;
	for (int i=0; i<count_particles; i++) 
		delete m_pCloud[i], m_pCloud[i] = NULL;
	delete [] m_pCloud, m_pCloud = NULL;
}


IMPLEMENT_SERIAL( Explosion, LightSource, VERSIONABLE_SCHEMA|2 );

void Explosion::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
		ar << m_iPlayerNum;
	} else {
		m_iOn = 2; // restart it
		if (nVersion > 1) ar >> m_iPlayerNum;
		else m_iPlayerNum = -1;
	}
}

Image Explosion::m_DDImage;
CDSound *Explosion::m_pSound[5];

int Explosion::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 71, 88 );
		m_DDImage.SetHotPoint( 36, 74 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_EXPLOSION, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_pSound[0] = new CDSound( "Explosion1.wav" );
		m_pSound[1] = new CDSound( "Explosion2.wav" );
		m_pSound[2] = new CDSound( "Explosion3.wav" );
		m_pSound[3] = new CDSound( "Explosion2.wav" );
		m_pSound[4] = new CDSound( "Explosion3.wav" );
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

void Explosion::ScrambleSounds() {
	CDSound *pTmp = m_pSound[0];
	m_pSound[0] = m_pSound[1];
	m_pSound[1] = m_pSound[2];
	m_pSound[2] = m_pSound[3];
	m_pSound[3] = m_pSound[4];
	m_pSound[4] = pTmp;
}

/* Change the value <i> by (+/-) p percent */
long change_value_a_little(int i, int p)
{
	int rp;
	rp= 100+ ((::rand() %(2*p) )-p);

	return ((i*rp)/100);
}

Particle *Explosion::CreateParticle()
{
	static int center=0;
	static int count=0;
	int radius, speedx, speedy;
	int sign_x[5]={+0, -1, +1, -1, +1},
		sign_y[5]={-1, +1, -1, -0, +0};

	Particle *pCloud = new Particle();

	radius=radius_all / count_frames;
	if (radius<1)
		radius=2;
	radius=change_value_a_little(radius,10);

	speedx=radius- (rand() % (radius/2+1));
	speedy=radius- speedx+1;
	speedx = (((int) sqrt(speedx)+1)+ (::rand()%3))* sign_x[count];
	speedy = (((int) sqrt(speedy)+1)+ (::rand()%3))* sign_y[count];


	pCloud->x  = m_iWidth/2+ ::rand()%3* sign_x[count];
	pCloud->y  = m_iHeight/2+ ::rand()%3* sign_y[count];
	pCloud->m_iStartTick = ::rand()%5;


	count++;
	count %=5;


	if (!center && center_particle)
	{
		center=1;
		
		pCloud->d  = 50;
		pCloud->r  = 25;
		pCloud->dr = (this->radius - pCloud->r) / count_frames;
		pCloud->dx = 0;
		pCloud->dy = 0;
		pCloud->dd = -65 / count_frames;

	}
	else
	{
		pCloud->d  = 85;
		pCloud->r  = 10;
		pCloud->dr = (this->radius - pCloud->r) / count_frames;
		pCloud->dx = speedx;
		pCloud->dy = speedy;
		pCloud->dd = -85 / count_frames;

	}


	return pCloud;
}


#define PI 3.1415926

void Explosion::buff_spray(WORD *buff, int x, int y, int r, int density, WORD col)
{
	int i, x_, y_, X, Y;
	int r2=r*2, rr=r*r;
	if (density<0) density=0;

	int num= (int) (PI *rr*density)/100;

	for (i=0; i < num; i++)
	{
		x_=(::rand()%r2)-r;
		y_=(::rand()%r2)-r;

        X= x+x_;
        Y= y+y_;

		if (x_* x_ + y_* y_ <=rr)
		{
			buff_set_point( buff, X, Y, col );
		}
	}
}

void Explosion::particle_iterate(Particle *p)
{
	p->x+=p->dx;
	p->y+=p->dy;
	p->r+=p->dr;
	p->d+=p->dd;

    p->dd=(p->dd * 12) / 10;
}


void Explosion::Circle(WORD *buff, int rad, int col, int dx, int percent)
{
	int X, Y,p;
	double deg = 0;

	do
	{
		p = ::rand() % 100;
		if (p<=percent)
		{
			X = int(rad * cos(deg))+160;
			Y = int(rad * sin(deg))+100;
			buff_set_point( buff, X-dx*(Y-100), Y, col );
		}

		deg += 0.005;
	}
	while (deg <= 6.4);

}

WORD *Explosion::buff_blur(WORD *buff, int x, int y, int xmax, int ymax)
{
	int xs, ys, my;


    if (x<0) x=0;
    if (y<0) y=0;

	pixel_count=0;
	for (ys =y+1; ys<= ymax; ys++)
	{
		for (xs =x+1; xs <= xmax; xs++)
		{

			int iRed = 0, iGreen = 0, iBlue = 0;
			int iFetchRed, iFetchGreen, iFetchBlue;

			for (my=-1; my <2; my++)
			{
				int msy = ys+my;
				if (msy >= 1 && msy < m_iHeight-1) {
					if (xs-1>=1) {
						FetchColor( buff[ xs-1 + msy*m_iWidth ], iFetchRed, iFetchGreen, iFetchBlue );
						iRed += iFetchRed;
						iGreen += iFetchGreen;
						iBlue += iFetchBlue;
					}
					
					if (xs >=1 && xs < m_iWidth-1) {
						FetchColor( buff[ xs + msy*m_iWidth ], iFetchRed, iFetchGreen, iFetchBlue );
						iRed += iFetchRed;
						iGreen += iFetchGreen;
						iBlue += iFetchBlue;
					}

					if (xs+1 < m_iWidth-1) {
						FetchColor( buff[ xs+1 + msy*m_iWidth ], iFetchRed, iFetchGreen, iFetchBlue );
						iRed += iFetchRed;
						iGreen += iFetchGreen;
						iBlue += iFetchBlue;
					}
				}
			}
			iRed /= 9;
			iGreen /= 9;
			iBlue /= 9;
			WORD wColor = (WORD) GetColor( iRed, iGreen, iBlue );
			buff_set_point( blur_buff, xs, ys, wColor );
		}
	}

	return blur_buff;
}

void Explosion::buff_set_point(WORD *buff, int x, int y, WORD col)
{
	if (x < 1 || x >= m_iWidth-1) return;
	if (y < 1 || y >= m_iHeight-1) return;

    buff[ x + y *m_iWidth ] = col;

    if (col == 0) return;
            
    if (x< X0) X0 = x;
    else if (x > X1) X1 = x;

    if (y < Y0) Y0 = y;
    else if (y > Y1) Y1 = y;

	pixel_count++;
}




int Explosion::UpdateFlicker( const unsigned long int &iTime ) {
	int iUpdate = 0;

	int iKaBlooie = 0;
	if (m_iOn == 2) { // just turned on
		m_iLastTime = m_iInitTime = iTime;
		m_iOn = 1;
		iUpdate = 1;
		int i=0;
		iKaBlooie = 1;
		ScrambleSounds();
		BoomSound();
	} else if (m_iOn == 1) { // been on
		if (iTime - m_iLastTime >= 100) {
			iUpdate = 1;
			m_iLastTime = iTime;
		}
	}

	if (!iUpdate) return 0;

	UpdateImage();

	unsigned long int iTimeTaken = iTime - m_iInitTime;
	if (iTimeTaken > 3000) return -3;  // done... destroy it after returning

	double dTime = double( iTimeTaken );
	double dCos = cos( dTime / 2000 * 3.1415926 );
	m_iIntensity = int( dCos * double(m_iBaseIntensity) * (3000.0 - dTime) / 3000.0 );

	if (!m_iBlast) return 0;
	if (!iKaBlooie) return 0;

	// go thru cells and see if anyone is in the path
	m_iMinRad = m_iMaxRad;
	m_iMaxRad = iTimeTaken / 10;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *map_master = pMainFrame->map_master;
	MapMaster *pMapMaster = map_master;
	CPoint3D pt = m_ptPos;
	map_master->UpdatePos( pt );
	CPoint c = map_master->SetCell( pt );

	if (!map_master->RelativeCell( c, c )) return 0;
	for (int cx = c.x-1; cx <= c.x+1; cx++) {
		for (int cy = c.y-1; cy <= c.y+1; cy++) {
			if (cx < 0 || cy < 0) continue;
			if (cx >= map_master->wide || cy >= map_master->high) continue;

			// search this cell for players
			MapCell &cell = map_master->cellarray[cx][cy];

			SortedOHList &ploh = map_master->cellarray[cx][cy].celllist;
			POSITION POS = ploh.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = (ObjectHolder *) ploh.GetNext( POS );
				if (pOH->Type() != PLAYER) continue;

				Player *pPlayer = (Player *) (*pOH)();
				POSITION POS = m_PlayersHit.Find( pPlayer );
				if (POS != NULL) continue;

				// make sure there's no obstructions
				CPoint3D ptTarget = pPlayer->pos;
				if (ptTarget.x - m_ptPos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
				if (ptTarget.y - m_ptPos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
				if (ptTarget.x - m_ptPos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
				if (ptTarget.y - m_ptPos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;
				CPoint3D ptOffset = map_master->Offset( ptTarget, m_ptPos );
				double dDist = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
				double dRelRad = m_iRad * m_iRad;
				dRelRad = dDist / dRelRad;
				if ( dRelRad > 1.0 ) continue;

				Line line( m_ptPos, ptTarget );
				int empty_space = 1, iDone = 0;
				CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( defender );
				while (!line.Done() && !iDone) {
					CPoint point = line.Iterate();
					CPoint3D p3D(point.x, point.y, 0);
					ObjectHolder *pCollide = NULL;
					if ( pCollide = pMainFrame->map_master->GetCollisionPartner( NULL, p3D, Ignore, 1 ) )  {
						if (pCollide->Type() == USEABLE) continue;
						iDone = 1; // reached something
						if (pCollide->ob != pPlayer) empty_space = 0; // its not the defender
					}
				}
				if (!empty_space) continue;

				double dDamage = m_iDamBase + ::rand()%m_iDamRange;
				dDamage *= ( 1.0 - sqrt(dRelRad) );
				
				pPlayer->Hit( (int) dDamage, Player::FIRE_HIT );
				// make friends mad
				Player *pCause = NULL;
				if (m_iPlayerNum >=0 ) pCause = FindPlayer( m_iPlayerNum );
				if (pCause) {
					if (pCause->Parent != NULL && pPlayer->Parent != NULL && pCause->Parent != pPlayer->Parent) {
						pCause->Parent->SetHostile( 2, pPlayer->Parent );
						pPlayer->Parent->SetHostile( 1, pCause->Parent );
						pCause->Parent->Attack( pPlayer->Parent );
					}
				}
				m_PlayersHit.AddHead( pPlayer );

			}
		}
	}

	return 1;
}

// in story.cc
extern void LightningHitShip( const int &iHit );

int Lightning::UpdateFlicker( const unsigned long int &iTime ) {
	int iUpdate = 0;

	if (m_iOn == 2) { // just turned on
		m_iLastTime = m_iInitTime = iTime;
		m_iOn = 1;
		iUpdate = 1;
		ScrambleSounds();
		BoomSound();
	} else if (m_iOn == 1) { // been on
		if (iTime - m_iLastTime >= 100) {
			iUpdate = 1;
			m_iLastTime = iTime;
		}
	}

	if (!iUpdate) return 0;
	unsigned long int iTimeTaken = iTime - m_iInitTime;
	if (iTimeTaken > 500) {
		return -3;  // done... destroy it after returning
	}

	double dTime = double( iTimeTaken );
	double dCos = cos( dTime / 1000 * 3.1415926 );
	m_iIntensity = int( dCos * 50.0 );

	// go thru cells and see if anyone is in the path
	m_iMinRad = m_iMaxRad;
	m_iMaxRad = iTimeTaken / 10;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *map_master = pMainFrame->map_master;
	MapMaster *pMapMaster = map_master;
	CPoint3D pt = m_ptPos;
	map_master->UpdatePos( pt );
	CPoint c = map_master->SetCell( pt );

	if (!map_master->RelativeCell( c, c )) return 0;
	for (int cx = c.x-1; cx <= c.x+1; cx++) {
		for (int cy = c.y-1; cy <= c.y+1; cy++) {
			if (cx < 0 || cy < 0) continue;
			if (cx >= map_master->wide || cy >= map_master->high) continue;

			// search this cell for players
			MapCell &cell = map_master->cellarray[cx][cy];

			SortedOHList &ploh = map_master->cellarray[cx][cy].celllist;
			POSITION POS = ploh.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = (ObjectHolder *) ploh.GetNext( POS );
				if (pOH->Type() != PLAYER) continue;

				Player *pPlayer = (Player *) (*pOH)();
				POSITION POS = m_PlayersHit.Find( pPlayer );
				if (POS != NULL) continue;

				// make sure there's no obstructions
				CPoint ptTarget = pPlayer->pos;
				if (ptTarget.x - m_ptPos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
				if (ptTarget.y - m_ptPos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
				if (ptTarget.x - m_ptPos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
				if (ptTarget.y - m_ptPos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

				Line line( m_ptPos, ptTarget );
				int empty_space = 1, iDone = 0;
				CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( defender );
				while (!line.Done() && !iDone) {
					CPoint point = line.Iterate();
					CPoint3D p3D(point.x, point.y, 0);
					ObjectHolder *pCollide = NULL;
					if ( pCollide = pMainFrame->map_master->GetCollisionPartner( NULL, p3D, Ignore, 1 ) )  {
						if (pCollide->Type() == USEABLE) continue;
						iDone = 1; // reached something
						if (pCollide->ob != pPlayer) empty_space = 0; // its not the defender
					}
				}
				if (!empty_space) continue;

				// go thru list and see if anyone is 'Driving'
				int iHit = 1;
				if (pPlayer->Parent != NULL) {
					POSITION POS2 = pPlayer->Parent->GetHeadPosition();
					while (POS2 != NULL) {
						Member *pMem = (Member *) pPlayer->Parent->GetNext( POS2 );
						if (pMem->Type() != PLAYER) continue;

						Player *pPlayer2 = (Player *) pMem;
						if (pPlayer2->m_pDriving != NULL) {
							if (pPlayer2->m_pDriving->Type() == PLAYER) { // a dragon is the only ridible player for now
								ObjectHolder *pOHDragon = pPlayer2->m_pDriving->m_pHolder;
								Dragon *pDragon = (Dragon *) pPlayer2->m_pDriving;
								iHit = 0; // no strikes when on dragon
							} else if (pPlayer2->m_pDriving->Type() == TRAVERSABLE) {
								ObjectHolder *pOHShip = pPlayer2->m_pDriving->m_pHolder;
								Ship *pShip = (Ship *) pPlayer2->m_pDriving;
								SortedOHList &Traversing = pShip->m_Traversing;
								POSITION POS3 = Traversing.GetHeadPosition();
								iHit = 2;
								while (POS3 != NULL) {
									ObjectHolder *pOH = Traversing.GetNext( POS3 );
									Object *pObj = (*pOH)();

									if (pObj->Type() == PLAYER) {
										// no hit if changling on board
										Player *pRiding = (Player *) pObj;
										if (pRiding->PType() == CHANGELING) {
											iHit = 3; 
										}
									}
								}
							}
						}

						if (pPlayer2->PType() == CHANGELING) {
							iHit = 3;
						}
					}

				}
				if (iHit == 2 || iHit == 3) LightningHitShip( iHit );
				if (iHit==1) pPlayer->Hit( 10+::rand()%20, Player::AIR_HIT );
				m_PlayersHit.AddHead( pPlayer );

			}
		}
	}

	return 1;
}

int Explosion::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &ptScreen, 
						  CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) {
	// copy the internal image over, then call the normal routine
	HRESULT hResult;
	// lets give the surface back

	// lock image
	DDSURFACEDESC ddsdDesc3;
	::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
	ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
	ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
	ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
	if ((hResult=m_DDImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
		return FALSE;
	WORD *pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
	int iLineSize2 = ddsdDesc3.lPitch >> 1;
	// copy to temp memory
	WORD *pPixelLine = pPixelsTemp;
	WORD *pSaveLine = offscreen;
	for (int i=0; i<m_iHeight; i++) {
		::CopyMemory( pPixelLine, pSaveLine, m_iWidth * 2 );  // *2 b/c bytes, not WORDS
		pSaveLine += m_iWidth;
		pPixelLine += iLineSize2;

	}

	// unlock surfaces
	if ((hResult = m_DDImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
	// delete allocated memory.. should do this for the return FALSES above too

	return Object::DrawObject( pDDSurface, ptScreen, rScreen, ptTrue, iOpaque );
}

