#ifndef _PLAYER_H_
#define _PLAYER_H_

#include "CrashPath.h"
#include "Member.h"
#include <MMSystem.h>
#include <DSound.h>
//#include "manip.h"

enum PlayerType {NOPLAYER, DOG, FLOATING_EYE, GEL, GIANT, GIANT_CHILD, 
	GIANT_RAT, GIANT_RAT_GREY, GIANT_RAT_BROWN, GOBLIN, HUMAN, 
	MUSHROOM, MUSHROOM_WHITE, MUSHROOM_RED, MUSHROOM_GREY, NIGHTRUNNER, 
	SCORPION, SHAMBLES, SKELETON, SNAKE, SNAKE_HUGE, TRAVELLER, UNDEAD, ZOMBIE, SLIME_GREEN,
	GOLEM_STONE, SNOWPUFF, SNOWCAT, MOLD_YELLOW, DARKHOUND, INVIS_STALKER, FIREHOUND, CLEARHOUND, WATCH_SPIDER,
	CHANGELING, UG, CHOMPER, DOTHRAKI, ICE_BROTHER, DRAKE, DRAGON, DEADLORD, DEMON, FIRE_SISTER, MUMMY, MASKIM,
	GUARDIAN, SPIDER_BLACK };


// definitions when creating or modifying a player
#define DEFAULT 0
#define DESIGN 1
#define MODIFY 2
#define PLAY 3

//class Occupation;
class Money;
class Useable;
class ObjectEventQueue;
class ObjectHolder;
class MapMaster;
class CPlayerStats;
class NPCWrapper;
class Magic;
class Spell;
class Weapon;
class SkillList;
class PlayerImages;
class LightSource;
class CBag;
class CDSound;
class Land;
class CPropertySheet;
class Player;

class Player:public Member {
	DECLARE_SERIAL( Player )
public:
	int m_iInactive; // hide the player to appear suddenly later
	BOOL m_bSelected;
	// constructors
	Player();
	Player( const Player &player ) ;
	Player &operator=(const Player &p);
	void Init();
	void ResetStats();
	virtual void ModifyPlayer();
	virtual Object *Duplicate();
	virtual int SetLevel( int iLevel );
	int SetLevelFromEnemy();
	double GetLevel() { this->CalculateLevels();  return m_dLevel; }

	// destructor
	virtual ~Player();

	virtual int OnProperties();
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	int m_iPlayerNum;
	int m_iRadius;  // the size of the player in pixels for collision purposes
	int m_bCanNamePlayer;  // flag for whether player can be named
	Land *m_pLand; // to keep track of what land a non-mapped player is in
	enum {MALE, FEMALE, CHILD, IT, GENDERS };
	int m_iGender; // male, female, it, child (same as 'it' really)
	virtual void SetGender( const int &iGender ) { m_iGender = iGender; }
	virtual int IsContainer() { return (living <=0); } // whether the item acts as a container
	virtual CBag *GetBag() { return m_pBag; }

	CPlayerStats *m_stats; // show status to screen

	// player gets pointer to object holder so it can update its map
	// position frequently
	int control_player;

	// noticed contians the other players which this player has noticed.
	// Player cannot interact with players which have not been noticed.
	//Group noticed, Friends;
	// These are supporting info for noticed which probably should not
	// be used.
	//Group *Local, *search_group;
	// whether or not the Player actively searches for others
	int actively_searching;
	int m_iAlertedAction;
	enum { NO_ACTION, ATTACK, TALK, WAIT_EVENT };
	CObList m_Defenders;
	BOOL m_bAttackRandoms;
	CPoint m_ptCellGuard;
	CObList m_MovesList; // NPC quasi-random moves

	// the speed of the player and the time it takes the player to move
	int m_iBaseSpeed, m_iCurrentSpeed;
	void CalcBurden();
	int m_iBurden;
	int m_iStrength, m_iDexterity, m_iIntelligence;
	int m_iStrengthTemp, m_iDexterityTemp, m_iIntelligenceTemp;
	int m_iAlertTime;
	double m_dAlertness;
	unsigned long int m_iAlertNext;
	double RestoreAlertness( const int &iHours, double dAmt=0.0 );
	enum { ALERT, ALERT_COMBAT, ALERT_SPELL };
	double UseAlertness( double dAmt, int iType=ALERT );
	int move_time, m_iCatchUpTime, m_iRunSpeed;
	short int direction, m_iDirectionIter;
	int m_iFollowingNPC, m_iFollowingNPCTalk;
	CString m_szFollowingNPCTalkNode;
	CList< int, int > m_Familiars;
	// Added in 1.03z (schema 55): initialised to 0, saved and loaded, but read
	// nowhere else in the 1.03z code. Kept so the save format matches.
	int m_iUnknown55;

	// A message file contains the talking info for a player.
	// The message node contains the node in the message file at which
	// communication should begin.
	CString MessageFileName, MessageNodeName, m_szDeathNodeName;
	int m_iChatImageNum;
	CString m_szChatFileName;

	// speed and time it takes to attack
	int fight_speed, attack_time;

	// experience and fighting skill
	//UINT m_iExperienceLongRange;
	//UINT m_iExperienceShortRange;
	//UINT m_iExperienceMagic;
	double m_dExpLongRange, m_dExpShortRange, m_dExpMagic;
	double m_dRelExpLR, m_dRelExpSR, m_dRelExpM;
	double m_dExpKludge, m_dExpTot;
	double m_dLevel;

	UINT m_iHPBase;
	UINT m_iHPRegenPercent;
	int m_iGhost;
	double m_dRunFactor;
	int m_iRunning, m_iIgnoreEnemy;
	int m_iChasing, m_iChasePlayerNum;
	void SpeedUp() { m_iRunning = 1; }
	void SlowDown() { m_iRunning = 0; }
	unsigned long int m_iHPRegenTime, m_iHPRegenNext;
	double m_dLevelLR, m_dLevelSR, m_dLevelM;
	virtual void CalculateLevels();
	double m_dHPInc, m_dSRLevelInc, m_dLRLevelInc, m_dMLevelInc;

	// increase Player's experience
	virtual void ReceiveExperience(double dExp, const int &iType, int iGroup = 0);

	CObList m_CombatPlayerInfo;
	UINT m_iCombatPref;
	UINT m_iCombatMode;
	UINT m_iCombatFlee;
	UINT m_iCombatSpell;
	UINT m_iCombatCommand;
	UINT m_iCombatWhom;
	UINT m_iCombatMethod;
	float m_fDamageAbsorbed;
	int m_iBaseDamageAbsorption;
	int m_iWeightCarried;
	int m_iDodgeFoe;
	int IsPlayerVisible( Player * );

	// If not presently doing anything, move is the default move
	ObjectEvent *move;
	ObjectEvent *m_pOverride, *m_pOneTimeOverride;
	int m_iForward, m_iMovementCount;

	// I don't know how this differs from move above
	int default_action;

	// its common enough for the players to be moving that its useful
	// to store the moveto position.
	CPoint moveto, last_moveto, ptLeaderPos;
	CPoint m_ptStayInCell;
	int m_iStayInCell;
	virtual int SetPath( CPoint ptTarget, MapMaster *map_master, unsigned long true_time, int &iMoveFast, Object *pIgnore = NULL, int iForce = 0 );
	int IsInReach( MapMaster *map_master, Object *pObj, const CPoint &pos2, const int &dist_sqr, int iIgnoreCounters=0 );
	Object *m_pOnObject; // object you are on... like boat

	// the object and KeyNum of the object you are driving/riding
	Object *m_pDriving;
	int m_iDrivingNum;


	// a list of skills and skills presently being used
	SkillList *m_pSkillList;

	// current and default weapon skills
	Weapon *m_pShortRange, *m_pLongRange;
	int m_iSize;
	int m_iStay;
	int m_iRange;
	enum { MELEE, RANGED, BOTH };
	enum { RANDOM, LARGEST, SMALLEST };
	enum { MOVE_, STAY };

	// lists of armour being worn, items being carried, and those being used
	CObList ArmourWorn, Using, CanEverUse;
	CBag *m_pBag;
	void GetAllItems( CObList &Items );
	Money *GetMoney();

	// a list of manipulators the player has, i.e. hands
	CObList manipulator;

	// the object of this Players attack, NULL if not attacking
	Member *defender, *pDefGroup;

	// store the list of ObjectEvents
	ObjectEventQueue *event_queue;

	// list of body parts, used for armour coverage
	// this will be recast into type BodyPart elsewhere
	CObList bodyparts;

	// is player alive and should he be deleted over time
	short int living, keepdead;
	unsigned long int time_dead;


	// Type information
	virtual ObjectType Type() { return PLAYER; }
	virtual PlayerType PType() { return NOPLAYER; }

	// get hit points of player
	virtual int CheckStatus() { return m_iHPRem; }

	// set up player characteristics... for designing players
	//virtual int MakeInterface(EntryMaster *em, int type=PLAY);

	// try Finite State Machine
	//NPCWrapper *pNPCWrapper;
	//int save_NPC;
	//virtual char Interpret( char &move, const UINT &time );

	// players Do alot
	virtual int Do(unsigned long time, MapMaster *map_master);
	int m_iSleepLevel, m_iSleepLoc;

	// figure out what to do next
	virtual int FigureDo(unsigned long, MapMaster *map_master);

	// a default action... needs work
	virtual int DefaultDo(unsigned long, MapMaster *map_master);
	virtual CPoint TargetPosition( int &iMoveFast );

	ObjectHolder *m_pTargetHolder;
	void SetAsTarget( ObjectHolder *pOH );
	void UnsetAsTarget();
	virtual void ActivateTarget();
	Spell *m_pSpellToCast;

	// try to move the Player
	virtual int MoveDo(unsigned long, CPoint, MapMaster *map_master, int iNumCalls=0);

	// so common to move Player, this is designed to add the move action
	// to the ObjectEventQueue
	virtual int AddMove(unsigned long, CPoint, unsigned long mt = 0);

	// "Notice" new players... kind of weird.
	virtual int NoticeDo(unsigned long, Player *, MapMaster *map_master);

	char m_cView; // view from last move... 'C'lear or 'B'locked
	CrashPath m_Path;
	void ClearPath();
	virtual int CombatDefaultDo(unsigned long, MapMaster *map_master);
	int IsCombatDone();
	virtual int ShortRangeAttack( unsigned long, MapMaster *map_master );
	virtual int LongRangeAttack( unsigned long, MapMaster *map_master );
	int m_iCombatAction;
	enum { LONG_RANGE, SHORT_RANGE, MOVE, WAIT, MAGIC, USE };

	// begin an attack on another Member
	virtual int CastAttack(unsigned long, Player *, Weapon *w);

	// receive an attack by another Member
	virtual int DeliverAttack(Player *, Weapon *w);

	// special event
	virtual int SpecialEvent( unsigned long, const int &iEventNum );

	// determine some constants for fighting
	virtual void FightingInfo();

	// Luck can affect many things
	virtual double Luck() { return 1.0; }

	// take a hit
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL, int iFamiliar=0);
	int m_iInvulnerable;

	// kill the Player.  Should rename this Kill().
	int m_iSignalKey, m_iSignalVal;
	virtual int Dead();
	virtual int Activate( int iActivate = 1);

	// try to add (remove) an object to (from) those being used
	CCanUse CanAddUseable( Object *ob, int mode=0 );
	int CanRemoveUseable( Object *ob, int amount =1 );
	void Use( Object *pObj );
	void AddUseable( Object *ob );
	int RemoveUseable( Object *ob, int amount = 1 );

	// try to remove a Useable from the "occupied" manipulator list
	void FreeManip(Useable *u);

	// try to add (remove) an object to (from) the Armour list
	CCanUse CanAddArmour( Object *pOb, int mode = 0);
	void AddArmour( Object *ob );
	void RemoveArmour(Object *, int amount = 1);

	// try to add (remove) an item to (from) the item list
	int CanAddItem( Object *ob, int mode = 0 );
	int CanRemoveItem( Object *pOb, int amount=1 );
	void AddItem(Object *ob, int mode=0);
	void RemoveItem(Object *ob, int amount=1);
	void DropOnScreen( Object *pDroppedObject );

	// try to arm with a weapon
	virtual int Arm();

	// determine which of the noticed players to attack
	//Member *to_attack; // member to attack
	virtual double Attack(Group *pDefenders);
	virtual int AttackSound( Weapon *pWeap = NULL ) { return 0; }
	virtual int HitSound() { return 1; }
	virtual int DieSound() { return 2; }
	//void PlaySound(const int &nIndex);

	// evaluate a given member for attack
	virtual double Evaluate(Member *, MapMaster *);

	// read and write Player from file
	virtual void Serialize( CArchive &ar );
	void AddToPlayerArray( int which = -1 );
	int m_iInTempStorage;

	// Magic
	Magic *magic; // keeps track of skills in each element
	BOOL m_bMagic; // Does this player have magic?
	//CDWordArray m_SpellsCastOnNums;
	//int m_iUnderSpell;
	void DeleteMagic();
	void RemoveSpell( Spell *pSpell );
	int AddSpell( Spell *pSpell );
	int CastSpell ( Spell *pSpell, Object *obj=NULL, int requid=0 );
	int	KillSpellCastBy( const int &iSpell );
	int	KillSpellCastOn( const int &iSpell );
	int m_iPoison;
	/*
	int m_iMageLight, m_iProtectFromFire;
	int m_iPoison, m_iGrounded, m_iStrengthen, m_iShock, m_iLevitate, m_iFrozen;
	int m_iMindSense, m_iHaste, m_iInvisible, m_iEthereal, m_iConfused, m_iCharmed;
	int m_iMindShield;
	*/
	int m_iHostileByMagic;
	int IsUsingVisibleMagic();

	int m_iImmobile;

	// store owners
	int m_iStoreNum;

	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	Image *m_pThisImage; // temp image storage for group formation cursor
	int m_iLightLevel; // player stores its own light level for shadow effects


	// for bitmaps
	int m_iFaceBitmapOn, m_iFaceBitmapOff;
	virtual void SetDirection( const int &iDir );
	enum { stNormal, stStrike, stWounded, stSpell, stDead }; // SOUNDS
	int m_iMovementType; // i.e. MOVE, ATTACK, CAST...
	int m_iImageNum; // which image in the sequence
	int m_iImageUpdateTime; // stores the del time between image updates
	virtual int UpdateMovement( int iChangeType = 0, int iMovementType = Player::stNormal );
	int QuasiRandomMovement(int iForceMove=0);

	int m_iWounded, m_iWoundedTimeCnt;

	CString m_szImages[ GENDERS ];
	virtual PlayerImages *GetPlayerImages() { return NULL; }
	virtual void SetPlayerImages(PlayerImages *pI=NULL) {};
	virtual int TryLoadTestImages( CString szName="", int iForced = 0 );
	int ClearImages();

	virtual int CanInteract();  // whether to highlight the item under mouse cursor

	void FireMissile();

	LightSource *m_pLightSource, *m_pTempLightSource;
	virtual LightSource *GetLightSource() { 
		if (m_pLightSource != NULL) return m_pLightSource;
		else return m_pTempLightSource;
	}

	static int m_iCnt;
};

#endif
