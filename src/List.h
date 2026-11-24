#ifndef _LIST_H_
#define _LIST_H_

#include "object.h"
#include "obj_hold.h"

class SortedOHList : public CObject
{
public:
	struct Node
	{
		ObjectHolder *Element;
		Node *Next;
		Node( ObjectHolder *E = NULL, Node *N = NULL) :
		Element( E ), Next( N ) {}
	};

	Node *List_Head, *Current_Pos;
	void Delete_List();
	void Clear();
	SortedOHList(): List_Head( new Node ), Current_Pos( List_Head ) {}
	SortedOHList( SortedOHList &Value) {operator=( Value );}
	virtual ~SortedOHList() { Delete_List(); }
	virtual const SortedOHList &operator=(const SortedOHList & Value );
	//const SortedOHList &operator++();
	//const SortedOHList &operator++(int x);
	//int operator ! () const;
	//ObjectHolder * operator () ();
	ObjectHolder * operator () (int n);
	int Is_Empty() const {return List_Head->Next == NULL; }
	virtual int Find(ObjectHolder *X);
	virtual int Find_Previous(ObjectHolder *X);
	int In_List(ObjectHolder *X) ;
	//void First() { if (List_Head->Next != NULL)
	//	Current_Pos = List_Head->Next;}
	void Header() { Current_Pos = List_Head; }
	int Count();
	virtual int Remove(ObjectHolder *X);
	virtual SortedOHList &Insert( ObjectHolder *X, 
										  const int &iCellx, const int &iCelly );
	virtual void Serialize( CArchive &ar );
	void Delete_Entries();
	int Delete();
	POSITION GetHeadPosition() { return (POSITION) List_Head->Next; }
	ObjectHolder *GetNext( POSITION &POS ) { 
		Node *pNode = (Node *) POS;
		POS = (POSITION) pNode->Next;
		return pNode->Element;
	}
};

/*
inline const SortedOHList &SortedOHList::operator++()
{
   if (Current_Pos != NULL) Current_Pos = Current_Pos->Next;
   return *this;
}

inline const SortedOHList &SortedOHList::operator++(int x)
{
   if (Current_Pos != NULL) Current_Pos = Current_Pos->Next;
   return *this;
}

inline ObjectHolder *SortedOHList::operator() ()
{
   if (Current_Pos != NULL) return Current_Pos->Element;
   else return List_Head->Element;
}
*/

inline ObjectHolder *SortedOHList::operator() (int n)
{
   int i=0;
   for (Node *P=List_Head->Next; P!=NULL; P = P->Next ) {
      if (i==n) {
	 return P->Element;
      }
      else i++;
   }
   return List_Head->Element;
}

inline int
SortedOHList::Count() 
{
   int i=0;
   for (Node *P=List_Head->Next; P!=NULL; P = P->Next ) {
      i++;
   }
   return i;
}

/*
inline int
SortedOHList::operator!() const
{
   if (List_Head->Next == NULL) return 0;
   return Current_Pos !=NULL;
}
*/

inline int SortedOHList::Find(ObjectHolder *X)
{
   Node *P;
   for (P=List_Head->Next; P!=NULL; P = P->Next )
      if (P->Element == X ) {
	 Current_Pos = P;
	 return 1;
   }
   return 0;
}

inline int SortedOHList::Find_Previous(ObjectHolder *X)
{
   Node *P;
   for (P=List_Head; P->Next!=NULL; P = P->Next )
      if (P->Next->Element == X ) {
	 Current_Pos = P; 
	 return 1; 
      }
   return 0; 
}

inline int SortedOHList::Remove(ObjectHolder *X)
{
   Node *Cell_To_Delete;
   if (Find_Previous(X)) {
      Cell_To_Delete = Current_Pos->Next;
      Current_Pos->Next = Cell_To_Delete->Next;
      delete Cell_To_Delete;
      return 1;
   }
   return 0;
}

inline void SortedOHList::Delete_List() {
   Clear();
   delete List_Head;
}

inline const SortedOHList & SortedOHList::operator=(const SortedOHList &Value)
{
   if (this==&Value) return *this;

   Current_Pos = List_Head = new Node();
   Node *Pos = NULL;
   if (Value.List_Head->Next != NULL) Pos = Value.List_Head->Next;
   for (; Pos!=NULL; Pos = Pos->Next) {
      Current_Pos->Next = new Node( Pos->Element, Current_Pos->Next);
      Current_Pos = Current_Pos->Next;
   }
   Current_Pos->Next = NULL;
   if (List_Head->Next != NULL)
	Current_Pos = List_Head->Next;

   return *this;
}

inline void SortedOHList::Clear() {
   Node *P = List_Head->Next, *Temp;

   while(P != NULL) {
      Temp = P->Next;
      delete P;
      P = Temp;
   }
   Current_Pos = List_Head;
   List_Head->Next = NULL;
}


inline void SortedOHList::Delete_Entries() {
   Node *P = List_Head->Next;

   while(P != NULL) {
      if (P->Element) delete P->Element;
      P = P->Next;
   }
}

inline int SortedOHList::Delete() {
   Node *Cell_To_Delete = Current_Pos, *P;

   for (P=List_Head; P->Next!=NULL; P = P->Next )
      if (P->Next == Cell_To_Delete) {
	 P->Next = Cell_To_Delete->Next;
	 delete Cell_To_Delete->Element;
	 delete Cell_To_Delete;
	 Current_Pos = P;
	 return 1;
      }
   return 0;
}


inline SortedOHList &SortedOHList::Insert( ObjectHolder *X, 
										  const int &iCellx, const int &iCelly ) {

	if (iCellx == 35 && iCelly == 54) {
		int i = 0;
		i = 1;
	}
	Node *which = NULL, *loop = NULL;
	for (Node *P = List_Head ;  P->Next != NULL; P = P->Next ) { 
		if ( X->Preceeds( *(P->Next->Element), iCellx, iCelly, 0 ) ) {
			which = P;
			break;
		}
	}
	if (which == NULL) which = P;

	// insert at first point
	Node *previous = which;
	P = new Node( X, which->Next );
	if (P==NULL) ; //nrerror("Out of space");
	else {
		which->Next = P;
		which = which->Next;
	}

	for (P = which; P->Next != NULL && loop == NULL; P = P->Next ) {
		if ( X->Proceeds( *(P->Next->Element), iCellx, iCelly, 0 ) ) {
			// form a loop
			loop = P->Next;
		}
	}

	if (loop != NULL) { // find leftmost entry in loop
		// connect end of loop
		Node *end = loop->Next;
		loop->Next = which;

		// subset sort
		Node *left = which;
		for (P = which->Next; P != which; P = P->Next ) {
			//if ( P->Element->x( left->Element->y() ) < left->Element->x( P->Element->y() ) ) left = P;
			if ( P->Element->Preceeds( *(left->Element), iCellx, iCelly ) ) left = P;
		}

		// connect to loop
		previous->Next = left;

		// break before left
		for (P = which; P->Next != which; P = P->Next)
			if (P->Next == left) break;
		P->Next = end;
	}
	 
	return *this;
}

#endif
