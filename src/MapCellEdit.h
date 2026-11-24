// MapCellEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMapCellEdit dialog

class MapCellTerrain;
class CMapCellEdit : public CDialog
{
// Construction
public:
	CMapCellEdit(MapCellTerrain *im, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMapCellEdit)
	enum { IDD = IDD_MAPCELL_EDIT };
	CComboBox	m_ImageType;
	int		m_Supercell;
	int		m_XPos;
	int		m_YPos;
	//}}AFX_DATA
	int m_itype;
	MapCellTerrain *images;
	void OnOK();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMapCellEdit)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMapCellEdit)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
