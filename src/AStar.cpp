#include "stdafx.h"
#include "Homeland.h"

#include "Object.h"
#include "AStar.h"
#include "Map.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <afx.h> 


// this size will need to change with map dimensions
Node *Path::MapCellsClosed[51][48];

UINT Path::GetTerrainPenalty( const CPoint &p, const int & ) {
	return m_pMapMaster->GetTerrainPenalty( p );
}

BOOL Path::IsTileFree(const int &x, const int &y,const int &xprev, const int &yprev)   
// returns 1 if tile is free(nothing on it).
{
	CPoint point(x, y);    
    
    if (m_pMapMaster == NULL) return 1;

	CPoint ptPrev(xprev, yprev );
    return !m_pMapMaster->CellCollision( point, ptPrev, m_iClosed );
}

UINT PointPath::GetTerrainPenalty( const CPoint &p, const int &i ) {
	return i*10+1;
}


void PointPath::Init(const int &x1, const int &y1, const int &x2, const int &y2, 
					 Player *pFrom, MapMaster *pMapMaster, Object *pTo, int iClosed) {
	m_pFrom = pFrom;
	m_pTo = pTo;
	Path::Init( x1, y1, x2, y2, pMapMaster, iClosed);
}

void Path::Init(const int &x1, const int &y1, const int &x2, const int &y2, MapMaster *pMapMaster, int iClosed) {
	if (pMapMaster != NULL) m_pMapMaster = pMapMaster;
	m_iClosed = iClosed;
    
	Clear();

	origin = CPoint( x1, y1 );
    path = FindPath( x1, y1, x2, y2 );
	
	if (path == NULL || (path->p.x != x2 && path->p.y != y2)) { // Path Not Found
		// fill in a short set of path points identical to the origin
		pForward = pStoreForward = new Node();
		for (int i=0; i<3; i++) {
			pForward->p = CPoint(x1, y1);
			pForward->NextNode = new Node();
			pForward = pForward->NextNode;
		}
		m_iPathLength = 1;
		m_bValidPath = FALSE;
		return;
	}

	m_bValidPath = TRUE;

	// scan thru to reverse order
	pForward = new Node();
	m_iPathLength = 0;
	while (path->Parent != NULL) {
		pForward->p = path->p;
		path = path->Parent;
		Node *tmp = pForward;
		pForward = new Node();
		pForward->NextNode = tmp;
		m_iPathLength++;
	}
	pStoreForward = pForward;
}

int Path::operator!() {
	if (pForward == NULL) return 0;
    return (pForward->NextNode != NULL) ? 1 : 0 ;
}
 
CPoint Path::operator++(int) {
    pForward=pForward->NextNode;
    return pForward->p;
}

void Path::Clear() {

	ZeroMemory( MapCellsClosed, sizeof( Node * ) * 51 * 48 );

    // Free Nodes up
    Node *node=OPEN;
    while (node != NULL)
    {
        Node *nDel = node;
        node=node->NextNode;
        delete nDel;
    }
    node=CLOSED;
    while (node != NULL)
    {
        Node *nDel = node;
        node=node->NextNode;
        delete nDel;
    }

	node = pStoreForward;
	while (node != NULL)
	{
        Node *nDel = node;
        node=node->NextNode;
        delete nDel;
	}

    // free up stack
    if (sStack != NULL) delete sStack;
}

Path::~Path() {
	Clear();
}

/////////////////////////////////////////////////////////////////////////
// Algorithm to find shortest path (A*)
/////////////////////////////////////////////////////////////////////////

// A* Algorithm
Node* Path::FindPath(int sx, int sy, int dx, int dy)
{
    
    Node *node, *BestNode;
    UINT deltaX, deltaY;
    
    OPEN = new Node();
    CLOSED = new Node();
    // Setup the Stack.
    sStack = new Stack();

    node = new Node();
    OPEN->g = node->g = 0;    
    deltaX = abs(sx-dx);
    deltaY = abs(sy-dy);
    OPEN->h = node->h = (deltaX > deltaY) ? deltaX : deltaY; 
    OPEN->f = node->f = node->g + node->h;  
    OPEN->p.x = node->p.x = sx;
    OPEN->p.y = node->p.y = sy;

	// set order for checking
	if (deltaX > deltaY) {
		if (dx > sx) iDir = 0;
		else iDir = 2;
	} else {
		if (dy > sy) iDir = 3;
		else iDir = 1;
	}

    OPEN->NextNode = node;        // make Open List point to first node 
    for(int i=0; i<1000; i++) // limit the number of tests to 40.  This'll keep the time shorter.
    {
        BestNode = ReturnBestNode();	    
        // if we've found the end, break and finish 
		if (BestNode == NULL) return NULL;
        if (BestNode->p.x == dx && BestNode->p.y == dy)
            break;
        GenerateSuccessors(BestNode, dx, dy);
    }
    return (BestNode);
}

Node* Path::ReturnBestNode(void)
{
    Node *tmp;

    if (OPEN->NextNode == NULL)
    {
        return NULL;
    }

	// Pick Node with lowest f, in this case it's the first node in list
	//  because we sort the OPEN list wrt lowest f. Call it BESTNode. 
    tmp = OPEN->NextNode;   // point to first node on OPEN
    OPEN->NextNode = tmp->NextNode;    // Make OPEN point to nextnode or NULL.
	

	// Next take BESTNode (or temp in this case) and put it on CLOSED
    tmp->NextNode = CLOSED->NextNode;
    CLOSED->NextNode = tmp;
	CPoint pMapped;
	if (!m_pMapMaster->RelativeCell( pMapped, CPoint( tmp->p.x, tmp->p.y ) ) ) { // gets cell relative to top left
		// not in loaded reagion
		app_assert( FALSE /* AStar mapping outside of map */ );
	}
	MapCellsClosed[ pMapped.x ][ pMapped.y ] = tmp;

    return(tmp);
}

void Path::GenerateSuccessors(Node *BestNode, int dx, int dy)
{
    int x, y;

	for (int i=0; i<4; i++) {
		if (IsTileFree(x = BestNode->p.x + Offset[Direction[iDir][i]][0], 
			y = BestNode->p.y + Offset[Direction[iDir][i]][1],
			BestNode->p.x, BestNode->p.y) )
			GenerateSucc(BestNode, x, y, dx, dy, i);
	}
}

void Path::GenerateSucc(Node *BestNode, int x, int y, int dx, int dy, const int &i)
{
    UINT g;  // total path cost - as stored in the linked lists.
    int c = 0;
    UINT nTerrainCost;   // Movement cost of this terrain.
    UINT deltaX, deltaY;
    Node *Old, *Successor;

    // g(Successor)=g(BestNode)+cost of getting from BestNode to Successor 
    nTerrainCost = GetTerrainPenalty( CPoint(x, y), i );

    g = BestNode->g + nTerrainCost;    

    if ((Old = CheckOPEN(x, y)) != NULL) // if equal to NULL then not in OPEN list, else it returns the Node in Old 
    {
    	for(c = 0; c < 4; c++)
    	    if(BestNode->Child[c] == NULL) // Add Old to the list of BestNode's Children (or Successors). 
    	        break;
    	BestNode->Child[c] = Old;

    	if (g < Old->g)  // if our new g value is < Old's then reset Old's parent to point to BestNode
    	{
    	    Old->Parent = BestNode;
    	    Old->g = g;
    	    Old->f = g + Old->h;
    	}
    }
    else if ((Old = CheckCLOSED(x, y)) != NULL) // if equal to NULL then not in OPEN list, else it returns the Node in Old
    {
        for(c = 0; c < 4; c++)
	        if (BestNode->Child[c] == NULL) // Add Old to the list of BestNode's Children (or Successors).
	            break;
	    BestNode->Child[c] = Old;

    	if (g < Old->g)  // if our new g value is < Old's then reset Old's parent to point to BestNode
    	{
    	    Old->Parent = BestNode;
    	    Old->g = g;
    	    Old->f = g + Old->h;
    	    PropagateDown(Old);       // Since we changed the g value of Old, we need
    					 // to propagate this new value downwards, i.e.
    					 // do a Depth-First traversal of the tree! 
    	}
    }
    else
    {
        Successor = new Node();
        Successor->Parent = BestNode;
        Successor->g = g;    	
        deltaX = abs(x-dx);
        deltaY = abs(y-dy);
        Successor->h = (deltaX > deltaY) ? deltaX : deltaY;
        Successor->f = g + Successor->h;
        Successor->p.x = x;
        Successor->p.y = y;    
        Insert(Successor);     // Insert Successor on OPEN list wrt f
        for(c = 0; c < 4; c++)
            if (BestNode->Child[c] == NULL) // Add Old to the list of BestNode's Children (or Successors).
    	  break;
        BestNode->Child[c] = Successor;
    }
}

Node* Path::CheckOPEN(int x, int y)
{
    Node *tmp;

    tmp = OPEN->NextNode;

    while (tmp != NULL)
    {
    	if (tmp->p.x == x && tmp->p.y == y)
    	    return (tmp);
    	else
    	    tmp = tmp->NextNode;
    }
    return (NULL);
}

Node* Path::CheckCLOSED(int x, int y)
{
    Node *tmp;

	CPoint pMapped;
	if (!m_pMapMaster->RelativeCell( pMapped, CPoint( x, y ) ) ) { // gets cell relative to top left
		// not in loaded reagion
		return NULL;
	}
	return MapCellsClosed[ pMapped.x ][ pMapped.y ];

    tmp = CLOSED->NextNode;

    while (tmp != NULL)
    {
    	if (tmp->p.x == x && tmp->p.y == y)
    	    return (tmp);
    	else
    	    tmp = tmp->NextNode;
    }
    return (NULL);
}

void Path::Insert(Node *Successor)
{
    Node *tmp1, *tmp2;
    long f;

    if (OPEN->NextNode == NULL)
    {
	    OPEN->NextNode = Successor;
	    return;
    }

    // insert into OPEN successor wrt f
    f = Successor->f;
    tmp1 = OPEN;
    tmp2 = OPEN->NextNode;

    while ((tmp2 != NULL) && (tmp2->f < f))
    {
        tmp1 = tmp2;
        tmp2 = tmp2->NextNode;
    }
	Successor->NextNode = tmp2;
	tmp1->NextNode = Successor;
}

void Path::PropagateDown(Node *Old)
{
    int     c;
    UINT    g;
    UINT    nTerrainCost;
    Node *Child, *Father;    

    g = Old->g;            // alias.
    for(c = 0; c < 4; c++)
    {
        Child = Old->Child[c];  // Create alias for faster access.
        if (Child == NULL)
            break;
        nTerrainCost = GetTerrainPenalty( Child->p, c );
        if (g + nTerrainCost < Child->g)
        {
            Child->g = g + nTerrainCost;
            Child->f = Child->g + Child->h;
            Child->Parent = Old;          // reset parent to new path.
            Push(Child);                  // Now the Child's branch need to be
        }     // checked out. Remember the new cost must be propagated down.
    }

    while (sStack->NextStackPtr != NULL)
    {
    	Father = Pop();
    	for(c = 0; c < 4; c++)
    	{
    	    Child = Father->Child[c];
            if (Child == NULL)       // we may stop the propagation 2 ways: either
    	        break;
            nTerrainCost = GetTerrainPenalty( Child->p, c );
    	    if (Father->g + nTerrainCost < Child->g) // there are no children, or that the g value of
    	    {   // the child is equal or better than the cost we're propagating
                Child->g = Father->g + nTerrainCost;
                Child->f = Child->g + Child->h;
    	        Child->Parent = Father;
    	        Push(Child);
    	    }
    	}
    }
}

///////////////////////////////////////////////////////////////////////////
// Stack Functions
///////////////////////////////////////////////////////////////////////////

void Path::Push(Node *node)
{
    Stack *tmp;

    tmp = new Stack();
	app_assert( tmp == NULL );

    tmp->NodePtr = node;
    tmp->NextStackPtr = sStack->NextStackPtr;
    sStack->NextStackPtr = tmp;
}

Node* Path::Pop()
{
    Node *tmp;
    Stack *tmpSTK;

    tmpSTK = sStack->NextStackPtr;
    tmp = tmpSTK->NodePtr;

    sStack->NextStackPtr = tmpSTK->NextStackPtr;
    delete tmpSTK;
    return tmp;
}


