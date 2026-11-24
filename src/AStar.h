
#ifndef _ASTAR_H_
#define _ASTAR_H_

class Node {
public:
	Node() {
		Parent = NextNode = NULL;
		for (int i=0; i<4; i++) Child[i] = NULL; 
	}
    long f,h;
    UINT g;
    CPoint p;
    CPoint NodeElement;
    Node *Parent;
    Node *Child[4];       /* a node may have upto 4+(NULL) children. */
    Node *NextNode;       /* for filing purposes */
};

class Stack {
public:
    Node *NodePtr;
    Stack *NextStackPtr;
};

class MapMaster;

static const int Offset[4][2] =
    {
    {  0,  1 },
    {  1,  0 },
    {  0, -1 },
    { -1,  0 }
};

static const int Direction[4][4] = {
	{ 1, 0, 2, 3 },
	{ 0, 1, 3, 2 },
	{ 3, 2, 0, 1 },
	{ 2, 3, 1, 0 }
};



class Path {
protected:
	int m_iPathLength;
	// Algorithm stuff
    Node *OPEN;
    Node *CLOSED;
	Node *pForward, *pStoreForward;
    Stack *sStack;
    Node *path; // stores final path
    MapMaster *m_pMapMaster; // used to check if tile is free
	int iDir; // order of directions to try
	CPoint origin;
	BOOL m_bValidPath;

	// these will need to change based on map size
	static Node *MapCellsClosed[51][48];
public:
	// Algorithm stuff
    Path( MapMaster *pMapMaster = NULL) {
		m_pMapMaster = pMapMaster; 
		OPEN = CLOSED = pForward = pStoreForward = path = NULL;
		sStack = NULL;
	}
    virtual ~Path();
	void Clear();
    void Init(const int &x1, const int &y1, const int &x2, const int &y2, MapMaster *pMapMaster = NULL, int iClosed = 0);
    int operator!();
    CPoint operator++(int);
    Node* FindPath(int sx, int sy, int dx, int dy);
    Node* ReturnBestNode(void);
    virtual void GenerateSuccessors(Node *BestNode, int dx, int dy);
    void GenerateSucc(Node *BestNode, int x, int y, int dx, int dy, const int &i);
    Node *CheckOPEN(int x, int y);
    Node *CheckCLOSED(int x, int y);
    void Insert(Node *Successor);
    void PropagateDown(Node *Old);
    void Push(Node *node);
    Node *Pop(void);
	int GetLength() { return m_iPathLength; }
    virtual BOOL IsTileFree(const int &x, const int &y, const int &xprev, const int &yprev);
	virtual UINT GetTerrainPenalty( const CPoint &p, const int &i );
	BOOL IsValidPath() { return m_bValidPath; }
	int m_iClosed;
};


class Player;
class Object;

class PointPath : public Path {
public:
	Player *m_pFrom;
	Object *m_pTo;
	PointPath( MapMaster *pMapMaster = NULL) { m_pMapMaster = pMapMaster; }
	void Init(const int &x1, const int &y1, const int &x2, const int &y2, 
		Player *pFrom, MapMaster *pMapMaster = NULL, Object *pTo = NULL, int iClosed = 0 );
    virtual BOOL IsTileFree(const int &x, const int &y, const int &xprev, const int &yprev);
	virtual UINT GetTerrainPenalty( const CPoint &p, const int &i );
};

#endif