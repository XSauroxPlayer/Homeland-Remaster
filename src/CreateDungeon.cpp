// CreateDungeon.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "CreateDungeon.h"
#include "Dungeon.h"
#include "DungeonMap.h"
#include "Object.h"
#include "Obj_Hold.h"
#include "Land.h"
#include "Map.h"
#include "Walls.h"
#include "BMInfo.h"
#include "DIBitmap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCreateDungeon dialog


CCreateDungeon::CCreateDungeon(CWnd* pParent /*=NULL*/)
	: CDialog(CCreateDungeon::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCreateDungeon)
	m_szName = _T("");
	m_iXSize = 0;
	m_iYSize = 0;
	//}}AFX_DATA_INIT
}


void CCreateDungeon::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCreateDungeon)
	DDX_Text(pDX, IDC_WORLDNAME, m_szName);
	DDX_Text(pDX, IDC_XSize, m_iXSize);
	DDX_Text(pDX, IDC_YSIZE, m_iYSize);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCreateDungeon, CDialog)
	//{{AFX_MSG_MAP(CCreateDungeon)
	ON_BN_CLICKED(IDC_BUILD_DUNGEON, OnBuildDungeon)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCreateDungeon message handlers
void AddWall( Land *pLand, Object *pObj, const CPoint &cell ) {
	// get corner of cell
	CPoint3D newpos = CPoint3D( cell.x, cell.y, 0 );
	newpos.x *= CELLX;
	newpos.y *= CELLY;

	// modify position
	if (pObj->Type() == WALL) {
		Wall *wall = (Wall *) pObj;
		WallType wt = wall->GetWallType();
		if ( wt == FRONT) {
			newpos.x = newpos.x + CELLXHALF;
			newpos.y = newpos.y;
		} else if (wt == SIDE) {
			newpos.x = newpos.x;
			newpos.y = newpos.y + CELLYHALF;
		} else if (wt == PEG) {
			newpos.x = newpos.x;
			newpos.y = newpos.y;
		} else if (wt == TILE) {
			newpos.x = newpos.x;
			newpos.y = newpos.y;
			newpos.z = 45;
		}
	}

	// make sure this entry isn't already there
	/*
	CObList &part = pLand->part;
	POSITION POS = part.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) part.GetNext( POS );
		if (newpos == pOH->pos) return; // already there
	}
	*/

	// create object holder
	ObjectHolder *pOH = new ObjectHolder( newpos,  pObj);
	
	// add to parts list
	pLand->part.AddHead( pOH );
}


bool IsClear( const short int &wall) {
	return (wall == 0x01) // clear
		|| (wall == 0x04) // open door
		|| (wall == 0x05) // broken door
		|| (wall == 0x30) // secret door
		|| (wall == 0x20) // closed door
		|| (wall > 0x20 && wall < 0x27) // locked door
		|| (wall > 0x27 && wall < 0x30) // jammed door
		|| (wall == 0x31) // rubble
		|| (wall == 0x06) // up stairs
		|| (wall == 0x07) // down stairs
		;
}	

bool IsDoor( const short int &cave ) {
	return (cave == 0x04) // open door
		|| (cave == 0x04) // open door
		|| (cave == 0x05) // broken door
		|| (cave == 0x30) // secret door
		|| (cave == 0x20) // closed door
		|| (cave > 0x20 && cave < 0x27) // locked door
		|| (cave > 0x27 && cave < 0x30) // jammed door
		;
}


BOOL SaveBitmap(const CString &sFileName, int iWidth, int iHeight, 
				BYTE *bmBits = NULL)
{
	// Open the DIB file
	CFile fileDIB;
	if (!fileDIB.Open(sFileName, CFile::modeCreate | CFile::modeWrite))
	return FALSE;

	// Read the file header
	BITMAPFILEHEADER  Header;
	Header.bfType = 0x4D42;
	Header.bfSize = 0;
	Header.bfReserved1 = Header.bfReserved2 = 0;
	Header.bfOffBits = sizeof(BITMAPFILEHEADER) 
		+ sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD)*256;

	fileDIB.Write(&Header, sizeof(BITMAPFILEHEADER));

	// Read and verify the DIB information
	//pbiInfo = (PBITMAPINFO)(new BITMAPINFO_N<256>);
	PBITMAPINFO pbiInfo = (PBITMAPINFO)(new BITMAPINFO_N<256>);
	pbiInfo->bmiHeader.biSize = 40;
	pbiInfo->bmiHeader.biWidth = iWidth;
	pbiInfo->bmiHeader.biHeight = iHeight;
	pbiInfo->bmiHeader.biPlanes = 1;
	pbiInfo->bmiHeader.biBitCount = 8;
	pbiInfo->bmiHeader.biCompression = 0;
	int m_LineSize = (pbiInfo->bmiHeader.biWidth + 3) & ~3;
	int h = pbiInfo->bmiHeader.biHeight;
	pbiInfo->bmiHeader.biSizeImage = m_LineSize * h;
	pbiInfo->bmiHeader.biXPelsPerMeter = 0;
	pbiInfo->bmiHeader.biYPelsPerMeter = 0;
	pbiInfo->bmiHeader.biClrUsed = 256;
	pbiInfo->bmiHeader.biClrImportant = 0;
	fileDIB.Write(pbiInfo, sizeof(BITMAPINFOHEADER));

	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);
	CDIBitmap bmColors;
	bmColors.Create( &dcScreen, "continen.bmp", 0 );

	/*
	for (int i=0; i<256; i++) {
		pbiInfo->bmiColors[i].rgbBlue = 0;
		pbiInfo->bmiColors[i].rgbGreen = 0;
		pbiInfo->bmiColors[i].rgbRed = 0;
		pbiInfo->bmiColors[i].rgbReserved = 0;
	}
	*/

    // Write the color info
    fileDIB.Write(bmColors.GetBitmapInfo()->bmiColors, 256 * sizeof(RGBQUAD));

	// Write bits
	fileDIB.Write(bmBits, m_LineSize * h);

	// close
	fileDIB.Close();

	delete pbiInfo;

	return TRUE;
}


void CCreateDungeon::OnBuildDungeon() 
{
	UpdateData( TRUE );

	Dungeon *dungeon = new Dungeon(m_iXSize, m_iYSize);

	CDungeonMap dungeon_map;
	CString &szMap = dungeon_map.m_szDungeonMap;

	int &cur_wid = dungeon->cur_wid;
	int &cur_hgt = dungeon->cur_hgt;

	char **msg = new char * [cur_hgt];
	for (int j=0; j<cur_hgt; j++) {
		msg[j] = new char[cur_wid+3];
		for (int i=0; i<cur_wid; i++) {
			msg[j][i] = dungeon->cave[i][j].ftyp;
		}
		msg[j][cur_wid] = '\r';
		msg[j][cur_wid+1] = '\n';
		msg[j][cur_wid+2] = '\0';
		szMap = szMap + CString( msg[j] ) /*+ CString( "\r\n" )*/;
	}

	int id = dungeon_map.DoModal();

	for (j=0; j<cur_hgt; j++) delete[] msg[j];
	delete[] msg;
	
	if (id == IDCANCEL) {
		delete dungeon;
		return;
	}

	// acceptable


	// Load bitmap into m_bitmap, bytes into bitmap
	//CBitmap m_bitmap;
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	int m_LineSize = (cur_wid + 3) & ~3;
	BYTE *bitmap = new BYTE [m_LineSize*cur_hgt];
	for (j=0; j<cur_hgt; j++) {
		for (int i=0; i<cur_wid; i++) {
			BYTE iColor = ( IsClear( dungeon->cave[i][j].ftyp ) ) ? 24 : 8;
			bitmap[(cur_hgt-j-1)*m_LineSize + i] = iColor;
		}
	}
	//m_bitmap.CreateBitmap( cur_wid, cur_hgt, 1, 256, bitmap );

	// write to file
	CString ext = _T("bmp");
	CString name("Dungeon.bmp");
	CString szFilter = CString("Bitmap Files (*.bmp) | *.bmp;*.bmp ||");

	CFileDialog save_dlg_bmp(FALSE, ext, name, 
		OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST, 
		szFilter, NULL );
	CString szBmFileName;
	if (save_dlg_bmp.DoModal() == IDOK) {
		szBmFileName = save_dlg_bmp.GetFileName();
		SaveBitmap(szBmFileName, cur_wid, cur_hgt, bitmap);
	}

	// put image in dc_bitmap
	//dc_bitmap = new CDC;
	//dc_bitmap->CreateCompatibleDC( NULL );
	//dc_bitmap->SelectObject( &m_bitmap );


	// Copy all wall pieces over to the land
	Land *pLand = new Land();

	for (j=1; j<cur_hgt; j++) {
		for (int i=1; i<cur_wid; i++) {
			bool iClear = IsClear( dungeon->cave[i][j].ftyp );
			bool iClearxm = IsClear( dungeon->cave[i-1][j].ftyp );
			bool iClearym = IsClear( dungeon->cave[i][j-1].ftyp );

			// check on adding wall
			if (iClear) {
				if (!iClearxm) AddWall( pLand, new SideWallBrick(), CPoint( i, j ) );
				if (!iClearym) AddWall( pLand, new FrontWallBrick(), CPoint( i, j ) );
				if (!iClearxm || !iClearym)
					AddWall( pLand, new PegBrick(), CPoint( i, j ) );
				else if ( !IsClear( dungeon->cave[i-1][j-1].ftyp ) ) {
					AddWall( pLand, new PegBrick(), CPoint( i, j ) );
				}
			} else {
				if (iClearxm) AddWall( pLand, new SideWallBrick(), CPoint( i, j ) );
				if (iClearym) AddWall( pLand, new FrontWallBrick(), CPoint( i, j ) );
				if (iClearxm || iClearym)
					AddWall( pLand, new PegBrick(), CPoint( i, j ) );
				else if ( IsClear( dungeon->cave[i-1][j-1].ftyp ) ) {
					AddWall( pLand, new PegBrick(), CPoint( i, j ) );
				}
				// special case of corner
			}

			if ( IsDoor( dungeon->cave[i][j].ftyp )) {
				if (dungeon->cave[i-1][j].fdat & CAVE_ROOM) {
					AddWall( pLand, new SideDoorBrick(), CPoint( i, j ) );
				} 
				if (dungeon->cave[i][j-1].fdat & CAVE_ROOM) {
					AddWall( pLand, new FrontDoorBrick(), CPoint( i, j ) );
				}
				if (i+1 < cur_wid && dungeon->cave[i+1][j].fdat & CAVE_ROOM) {
					AddWall( pLand, new SideDoorBrick(), CPoint( i+1, j ) );
				} 
				if (j+1 < cur_wid && dungeon->cave[i][j+1].fdat & CAVE_ROOM) {
					AddWall( pLand, new FrontDoorBrick(), CPoint( i, j+1 ) );
				} 
			}
			// update screen
			//m_iXSize = i;
			m_iYSize = j+1;
			UpdateData( FALSE );
			//GetDlgItem( IDC_XSize )->UpdateWindow();
			GetDlgItem( IDC_YSIZE )->UpdateWindow();

		}
    }

	// set some parameters for the land
	pLand->special_name = m_szName;
	pLand->pTopLeft = CPoint( 0, 0 );
	pLand->BoundingBox = CRect( 0, 0, cur_wid, cur_hgt );
	pLand->filename = szBmFileName;
	pLand->use_bitmap = 1;


	// write to file
	ext = _T("lnd");
	name = CString("Dungeon.lnd");
	szFilter = CString("Land Files (*.lnd) | *.lnd;*.lnd ||");

	CFileDialog save_dlg(FALSE, ext, name, 
		OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST, 
		szFilter, NULL );
	if (save_dlg.DoModal() == IDOK) {
		CString LandFilename = save_dlg.GetFileName();
		CFile f;
		if (!f.Open( LandFilename, CFile::modeCreate | CFile::modeWrite ) ) {
			#ifdef _DEBUG
				afxDump << "Unable to open file " << LandFilename << "\n";
				exit( 1);
			#endif
		}

		CArchive ar( &f, CArchive::store );

		#define new DEBUG_NEW
		ar << pLand;
		ar.Close();
		f.Close();
	}


	delete pLand;
	delete [] bitmap;
	delete dungeon;
	SetCursor( LoadCursor( NULL, IDC_ARROW ) );

}
