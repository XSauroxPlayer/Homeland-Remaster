// HomelandDoc.cpp : implementation of the CHomelandDoc class
//

#include "stdafx.h"
#include "Homeland.h"

#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "useables.h"
#include "armour.h"
#include "weapon.h"
#include "objects.h"
#include "walls.h"
#include "player.h"
#include "Spells.h"
#include "Sign.h"
#include "Traps.h"
#include "LightSource.h"
#include "Globals.h"
#include "Bag.h"
#include "Money.h"
#include "Potions.h"
#include "Scroll.h"
#include "PowerCube.h"
#include "Caltrops.h"
#include "Colors.h"
#include "Container.h"
#include "Junk.h"
#include "DDString.h"
#include "SpriteTest.h"
#include "MonsterGenerator.h"
#include "Explosion.h"
#include "FireBomb.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// set up some globals

//extern int s_iRed, s_iGreen, s_iBlue;

void DrawProgressBar( const int &iPercent, int iColor ) {
	LPDDSURFACEVERSION pDDSPrimary = GetPrimaryDDSurface();
	if (pDDSPrimary == NULL) return;

	CRect rBorder( 570, 450, 630, 470 );
	CRect rInner( 570+3, 450+3, 630-3, 470-3 );
	double dProgress = double( 630 - 570-6 ) * double( iPercent ) * double( 0.01 );
	CRect rProgress( 570+3, 450+3, 570+3+ int(dProgress), 470-3 );

	// blit these three rectangles to the screen
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	ddbltfx.dwFillColor = GetColor( CCREAM );

	HRESULT hresult;
	if ((hresult=pDDSPrimary->Blt( rBorder, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			pDDSPrimary->Restore();
			if ((hresult=pDDSPrimary->Blt( rBorder, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return;
		}
	}
	ddbltfx.dwFillColor = GetColor( CGREY );

	if (pDDSPrimary->Blt( rInner, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx) != DD_OK)
		return;
	ddbltfx.dwFillColor = GetColor( iColor );
	if (pDDSPrimary->Blt( rProgress, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx) != DD_OK)
		return;

}

CObList weaponlist, armourlist, scenerylist, FurnitureList, SpellList, MagicList, TrapList, MiscList;
static int iTrap, iWeapon, iArmour, iFurniture, iScenery, iSpell, iMagic, iMisc;

void MakeTrapList() {
	if (iTrap) return;
	TrapList.AddHead( new Caltrops() );
	TrapList.AddHead( new WeightTrigger() );
	TrapList.AddHead( new Stairs() );
	TrapList.AddHead( new Teleporter() );
	TrapList.AddHead( new MissileShooter() );
	TrapList.AddHead( new FloorChange() );
	TrapList.AddHead( new Gas() );
	iTrap = 1;
}

void MakeWeaponList() { 
	// Weapons
	if (iWeapon) return;

	weaponlist.AddHead( new WhipBarbed() );
	weaponlist.AddHead( new Zapper() );
	weaponlist.AddHead( new Whip() );
	weaponlist.AddHead( new SwordLong() );
	weaponlist.AddHead( new DemonSlayer() );
	weaponlist.AddHead( new FrostBite() );
	weaponlist.AddHead( new Jolt() );
	weaponlist.AddHead( new FlamingSword() );
	weaponlist.AddHead( new Sword() );
	weaponlist.AddHead( new Spear() );
	weaponlist.AddHead( new Scythe() );
	weaponlist.AddHead( new Pitchfork() );
	weaponlist.AddHead( new Mace() );
	weaponlist.AddHead( new HammerWar() );
	weaponlist.AddHead( new ForgeFire() );
	weaponlist.AddHead( new HammerForge() );
	weaponlist.AddHead( new Flail() );
	weaponlist.AddHead( new IcePick() );
	weaponlist.AddHead( new Dagger() );
	weaponlist.AddHead( new AxeBattle() );
	weaponlist.AddHead( new IceBreaker() );
	weaponlist.AddHead( new Axe() );

	weaponlist.AddHead( new ShockBow() );
	weaponlist.AddHead( new ColdBow() );
	weaponlist.AddHead( new FireBow() );
	weaponlist.AddHead( new Longbow() );
	weaponlist.AddHead( new Bow() );
	weaponlist.AddHead( new BowTraining() );
	iWeapon = 1;
};

void MakeArmourList() {
	if (iArmour) return;

	// Armour
    armourlist.AddHead( new Shirt( Armour::CLOTH ) );
	armourlist.AddHead( new Leggings( Armour::CLOTH ) );
    armourlist.AddHead( new Boots( Armour::CLOTH ) );
	armourlist.AddHead( new Helm( Armour::CLOTH ) );
    //armourlist.AddHead( new Cape( Armour::CLOTH ) );
	armourlist.AddHead( new Gloves( Armour::CLOTH ) );
	armourlist.AddHead( new Shield( Shield::SMALL_WOOD ) );
	armourlist.AddHead( new Doggie( Armour::CLOTH ) );

    armourlist.AddHead( new Shirt( Armour::LEATHER ) );
	armourlist.AddHead( new Leggings( Armour::LEATHER ) );
    armourlist.AddHead( new Boots( Armour::LEATHER ) );
	armourlist.AddHead( new Helm( Armour::LEATHER ) );
	armourlist.AddHead( new Gloves( Armour::LEATHER ) );
	armourlist.AddHead( new Shield( Shield::LARGE_WOOD ) );
	armourlist.AddHead( new Doggie( Armour::LEATHER ) );

    armourlist.AddHead( new Shirt( Armour::SNAKESKIN ) );
	armourlist.AddHead( new Leggings( Armour::SNAKESKIN ) );
    armourlist.AddHead( new Boots( Armour::SNAKESKIN ) );
	armourlist.AddHead( new Helm( Armour::SNAKESKIN ) );
	armourlist.AddHead( new Gloves( Armour::SNAKESKIN ) );
	armourlist.AddHead( new Shield( Shield::SNAKESKIN ) );
	armourlist.AddHead( new Doggie( Armour::SNAKESKIN ) );

    armourlist.AddHead( new Shirt( Armour::CHAIN ) );
	armourlist.AddHead( new Leggings( Armour::CHAIN ) );
    armourlist.AddHead( new Boots( Armour::CHAIN ) );
	armourlist.AddHead( new Helm( Armour::CHAIN ) );
	armourlist.AddHead( new Gloves( Armour::CHAIN ) );
	armourlist.AddHead( new Shield( Shield::SMALL_METAL ) );
	armourlist.AddHead( new Doggie( Armour::CHAIN ) );

    armourlist.AddHead( new Shirt( Armour::PLATE ) );
	armourlist.AddHead( new Leggings( Armour::PLATE ) );
    armourlist.AddHead( new Boots( Armour::PLATE ) );
	armourlist.AddHead( new Helm( Armour::PLATE ) );
	armourlist.AddHead( new Gloves( Armour::PLATE ) );
	armourlist.AddHead( new Shield( Shield::LARGE_METAL ) );

    armourlist.AddHead( new HelmOfInsightMinor() );
    armourlist.AddHead( new HelmOfInsightMajor() );
    armourlist.AddHead( new GlovesOfPower() );
    armourlist.AddHead( new Grounders() );
    armourlist.AddHead( new DancingShoes() );
    armourlist.AddHead( new HeartOfIce() );
	armourlist.AddHead( new HotPants() );
	armourlist.AddHead( new DragonArmour );

    armourlist.AddHead( new Amulet( Amulet::NECKLACE3 ) );
    armourlist.AddHead( new Amulet( Amulet::NECKLACE2 ) );
    armourlist.AddHead( new Amulet( Amulet::AMULET_OF_PROTECTION ) );
    armourlist.AddHead( new Amulet( Amulet::NECKLACE ) );

    armourlist.AddHead( new Ring( Ring::RING_OF_PROTECTION ) );
    armourlist.AddHead( new Ring( Ring::RING ) );
	iArmour = 1;
}

void MakeFurnitureList() {
	if (iFurniture) return;

 	FurnitureList.AddHead( new Column() );
	FurnitureList.AddHead( new Harp() );
	FurnitureList.AddHead( new Bucket() );
	FurnitureList.AddHead( new Broom() );
	FurnitureList.AddHead( new Well() );
	FurnitureList.AddHead( new WaterTower() );
	FurnitureList.AddHead( new Logs() );
	Object *pObj = new Logs2();
	pObj->special_name = CString("Logs2");
	FurnitureList.AddHead( pObj );
	pObj = new WeaponRackLong();
	pObj->special_name = CString("WeapRack-Long");
	FurnitureList.AddHead( pObj );
	pObj = new WeaponRackWide();
	pObj->special_name = CString("WeapRack-Wide");
	FurnitureList.AddHead( pObj );
	FurnitureList.AddHead( new Cauldron() );
	FurnitureList.AddHead( new Crate() );
	FurnitureList.AddHead( new Target() );
	FurnitureList.AddHead( new TrainingDummy() );
	FurnitureList.AddHead( new TV() );
	FurnitureList.AddHead( new TigerSkin() );
	FurnitureList.AddHead( new Sofa() );
	FurnitureList.AddHead( new HighBoy() );
	//FurnitureList.AddHead( new Computer() );
	FurnitureList.AddHead( new Rack() );
	FurnitureList.AddHead( new Clock() );
	FurnitureList.AddHead( new Globe() );
	FurnitureList.AddHead( new Bed() );
	FurnitureList.AddHead( new Table() );
	pObj = new TableDesk();
	FurnitureList.AddHead( pObj );
	pObj = new TableDinner();
	pObj->special_name = CString("Dinner Table");
	FurnitureList.AddHead( pObj );
	FurnitureList.AddHead( new Bench() );
	FurnitureList.AddHead( new WineCask() );
	FurnitureList.AddHead( new Rug() );
	FurnitureList.AddHead( new Rug2() );
	FurnitureList.AddHead( new Rug3() );
	FurnitureList.AddHead( new Rug4() );
	FurnitureList.AddHead( new Candelabra() );
	FurnitureList.AddHead( new Candelabra2() );
	DisplayCase *pCase = new DisplayCase();
	FurnitureList.AddHead( pCase );
	pCase = new DisplayCase();
	pCase->SetImageNum( 0, 1 );
	FurnitureList.AddHead( pCase );
	iFurniture = 1;
}

void MakeSceneryList() {
	if (iScenery) return;

	Flowers *pFlowers = new Flowers();
	pFlowers->moveable = 1;
	scenerylist.AddHead( pFlowers );
	scenerylist.AddHead( new Net() );
	scenerylist.AddHead( new Rope() );
	scenerylist.AddHead( new Gravestone() );
	scenerylist.AddHead( new Coffin() );
	scenerylist.AddHead( new DrakeNest() );
	scenerylist.AddHead( new LivePine() );
	scenerylist.AddHead( new TreeWithWeb() );
	scenerylist.AddHead( new LivePineSmall() );
	scenerylist.AddHead( new Shrub( 4 ) );
	scenerylist.AddHead( new Shrub( 3 ) );
	scenerylist.AddHead( new Shrub( 2 ) );
	scenerylist.AddHead( new Shrub( 1 ) );
	scenerylist.AddHead( new Shrub( 0 ) );
	scenerylist.AddHead( new Throne() );
	scenerylist.AddHead( new RockBlue() );
	scenerylist.AddHead( new RockBlue2() );
	scenerylist.AddHead( new RockBlueFormation() );
	scenerylist.AddHead( new BigMountain() );
	scenerylist.AddHead( new IceMountainCave() );
	scenerylist.AddHead( new Rocks() );
	scenerylist.AddHead( new Rocks2() );
	scenerylist.AddHead( new DarkPatch() );
	scenerylist.AddHead( new Flower() );
	scenerylist.AddHead( new Sign() );
	scenerylist.AddHead( new PegBrick() );
	scenerylist.AddHead( new FrontWallBrick() );
	scenerylist.AddHead( new FrontDoorBrick() );
	scenerylist.AddHead( new SideWallBrick() );
	scenerylist.AddHead( new SideDoorBrick() );
	scenerylist.AddHead( new Key() );
	scenerylist.AddHead( new StateMachine() );
	scenerylist.AddHead( new Lever() );
	scenerylist.AddHead( new Chest() );
	scenerylist.AddHead( new Barrel() );
	scenerylist.AddHead( new MarkerStone() );
	iScenery = 1;
}

void MakeMiscList() {
	if (iMisc) return;

	MiscList.AddHead( new Hourglass() );
	MiscList.AddHead( new StoneOfNight() );
	MiscList.AddHead( new BlueStone() );
	Picture *pPicture = new Picture();
	MiscList.AddHead( pPicture );
	pPicture = new Picture();
	pPicture->SetImage( 1 ); // horizontal picture
	MiscList.AddHead( pPicture );
	pPicture = new Picture();
	pPicture->SetImage( 2 ); // horizontal chalkboard
	MiscList.AddHead( pPicture );
	pPicture = new Picture();
	pPicture->SetImage( 3 ); // horizontal melcor
	MiscList.AddHead( pPicture );
	pPicture = new Picture();
	pPicture->SetImage( 4 ); // stretched yakky guy
	MiscList.AddHead( pPicture );
	pPicture = new Picture();
	pPicture->SetImage( 5 ); // Melcors wife
	MiscList.AddHead( pPicture );
	MiscList.AddHead( new CoatOfArms() );
	Object *pObj = new CoatOfArms2();
	pObj->special_name = CString( "Coat of Arms2" );
	MiscList.AddHead( pObj );
	pObj = new CoatOfArmsLong();
	pObj->special_name = CString( "Coat of Arms - Long" );
	MiscList.AddHead( pObj );
	pObj = new CoatOfArmsLong2();
	pObj->special_name = CString( "Coat of Arms - Long2" );
	MiscList.AddHead( pObj );
	MiscList.AddHead( new Anvil() );
	MiscList.AddHead( new Scales() );
	MiscList.AddHead( new Gong() );
	MiscList.AddHead( new Whistle() );
	MiscList.AddHead( new SulpherChunk() );
	MiscList.AddHead( new SnakeSkin() );
	MiscList.AddHead( new DragonScale() );
	MiscList.AddHead( new Sextant() );
	//MiscList.AddHead( new Gold( 1000000 ) ); // one-million gold
	MiscList.AddHead( new Money() );
	MiscList.AddHead( new BookCase() );
	MiscList.AddHead( new Book() );
	MiscList.AddHead( new Letter() );
	MiscList.AddHead( new DrawBridge( 0 ) );
	MiscList.AddHead( new DrawBridge( 1 ) );
	MiscList.AddHead( new Ship() );
	MiscList.AddHead( new CampFire() );
	MiscList.AddHead( new Brazier() );
	MiscList.AddHead( new DarkPillar() );
	MiscList.AddHead( new Torch() );
	MiscList.AddHead( new FloatingLight() );
	MiscList.AddHead( new Candle() );
	//MiscList.AddHead( new Explosion() );
	MiscList.AddHead( new WallTorch() );
	MiscList.AddHead( new Hearth() );
	MiscList.AddHead( new IceCrystal() );
	MiscList.AddHead( new Shard() );
	MiscList.AddHead( new StatueBow() );
	Object *pStatue = new StatueArcher();
	pStatue->special_name = CString("Statue - Archer");
	MiscList.AddHead( pStatue );
	pStatue = new StatueAxeor();
	pStatue->special_name = CString("Statue - Axeor");
	MiscList.AddHead( pStatue );
	pStatue = new StatueDancer();
	pStatue->special_name = CString("Statue - Dancer");
	MiscList.AddHead( pStatue );
	pStatue = new StatueMelcor();
	pStatue->special_name = CString("Statue - Melcor");
	MiscList.AddHead( pStatue );
	pStatue = new StatueSacrifice();
	pStatue->special_name = CString("Statue - Sacrifice");
	MiscList.AddHead( pStatue );
	pStatue = new StatueUg();
	pStatue->special_name = CString("Statue - Ug");
	MiscList.AddHead( pStatue );
	pStatue = new StatueIceBrother();
	pStatue->special_name = CString("Statue - IceBrother");
	MiscList.AddHead( pStatue );
	pStatue = new StatueSnowCat();
	pStatue->special_name = CString("Statue - SnowCat");
	MiscList.AddHead( pStatue );
	MiscList.AddHead( new StatueDragon() );
	MiscList.AddHead( new ComputerDesk() );
	MiscList.AddHead( new StatueChangeling() );
	MiscList.AddHead( new Fountain() );
	MiscList.AddHead( new Forge() );
	MiscList.AddHead( new Sulpher() );
	MiscList.AddHead( new Altar() );
	MiscList.AddHead( new LightSource() );
	MiscList.AddHead( new CBag() );
	Flowers *pFlowers = new Flowers();
	pFlowers->moveable = 1;
	MiscList.AddHead( pFlowers );
	MiscList.AddHead( new Blocks() );
	MiscList.AddHead( new Trash() );
	MiscList.AddHead( new Gem( Gem::LARGE_DIAMOND ) );
	MiscList.AddHead( new Gem( Gem::SMALL_DIAMOND ) );
	MiscList.AddHead( new Gem( Gem::LARGE_EMERALD ) );
	MiscList.AddHead( new Gem( Gem::SMALL_EMERALD ) );
	MiscList.AddHead( new Gem( Gem::LARGE_SAPPHIRE ) );
	MiscList.AddHead( new Gem( Gem::SMALL_SAPPHIRE ) );
	MiscList.AddHead( new Gem( Gem::LARGE_RUBY ) );
	MiscList.AddHead( new Gem( Gem::SMALL_RUBY ) );
	MiscList.AddHead( new Bones() );
	MiscList.AddHead( new Bones2() );
	iMisc = 1;
	//MiscList.AddHead( new SpriteTest() );
}

void MakeMagicList() {
	if (iMagic) return;

	MagicList.AddHead( new MonsterGenerator() );
	MagicList.AddHead( new Token() );
	MagicList.AddHead( new TokenTaker() );
	MagicList.AddHead( new MagicReceiver() );
	MagicList.AddHead( new MagicActivator() );
	MagicList.AddHead( new Spiral() );
	MagicList.AddHead( new Void() );

	MagicList.AddHead( new BandAid() );
	PowerCube *pCube = new PowerCube();
	pCube->m_iType = PowerCube::CHILDS;
	MagicList.AddHead( pCube );
	pCube = new PowerCube();
	pCube->m_iType = PowerCube::STANDARD;
	MagicList.AddHead( pCube );

	PowerCubeStand *pStand = new PowerCubeStand();
	pStand->m_iType = PowerCubeStand::HEAL;
	MagicList.AddHead( pStand );
	pStand = new PowerCubeStand();
	pStand->m_iType = PowerCubeStand::STRENGTH;
	MagicList.AddHead( pStand );
	pStand = new PowerCubeStand();
	pStand->m_iType = PowerCubeStand::SPEED;
	MagicList.AddHead( pStand );
	pStand = new PowerCubeStand();
	pStand->m_iType = PowerCubeStand::TOUGHSKIN;
	MagicList.AddHead( pStand );

	Potion *pPotion = new Potion();  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::HEAL );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::RESTORE_MANA );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::STRENGTH );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::SPEED );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::TOUGHSKIN );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::CURE_POISON );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::ELIXIR_STR );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::ELIXIR_INT );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::ELIXIR_DEX );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::ELIXIR_POWER );  MagicList.AddHead( pPotion );
	pPotion = new Potion();  pPotion->SetType( Potion::RESTORE_ALERTNESS );  MagicList.AddHead( pPotion );
	Scroll *pScroll = new Scroll();  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::HEAL );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::RESTORE_MANA );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::STRENGTH );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::SPEED );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::TOUGHSKIN );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::SUNLIGHT );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->SetType( Scroll::INVISIBLE );  MagicList.AddHead( pScroll );
	pScroll = new Scroll();  pScroll->m_iGroup = 1;  pScroll->SetType( Scroll::INVISIBLE );  MagicList.AddHead( pScroll );

	MagicList.AddHead( new FireBomb() );

	iMagic = 1;
}

void MakeSpellList () {
	if (iSpell) return;

	SpellList.AddHead( new Light() );
	SpellList.AddHead( new Dazzle() );
	SpellList.AddHead( new FlameDart() );
	SpellList.AddHead( new FlameWeapon() );
	SpellList.AddHead( new ProtectFromFire() );
	SpellList.AddHead( new Sunlight() );
	SpellList.AddHead( new Aurasight() );
	SpellList.AddHead( new Incinerate() );
	SpellList.AddHead( new FireAura() );
	SpellList.AddHead( new Fireball() );
	SpellList.AddHead( new MajorDazzle() );
	SpellList.AddHead( new Immolation() );
	SpellList.AddHead( new InvokeDaemon() );
	SpellList.AddHead( new Alertness() );
	SpellList.AddHead( new DispelThirst() );
	SpellList.AddHead( new WaterWalk() );
	SpellList.AddHead( new Hesitation() );
	SpellList.AddHead( new Translation() );
	SpellList.AddHead( new MindSense() );
	SpellList.AddHead( new MindShield() );
	SpellList.AddHead( new ColdRay() );
	SpellList.AddHead( new FreezeMonster() );
	SpellList.AddHead( new WaterBreathing() );
	SpellList.AddHead( new QuenchFire() );
	SpellList.AddHead( new Confusion() );
	SpellList.AddHead( new CharmMonster() );
	SpellList.AddHead( new MajorFreeze() );
	SpellList.AddHead( new Mindshatter() );
	SpellList.AddHead( new Shock() );
	SpellList.AddHead( new CallDragon() );
	SpellList.AddHead( new Familiar() );
	SpellList.AddHead( new Telekinesis() );
	SpellList.AddHead( new Shelter() );
	SpellList.AddHead( new Dispel() );
	SpellList.AddHead( new Blink() );
	SpellList.AddHead( new SummonAnimals() );
	SpellList.AddHead( new LightningBolt() );
	SpellList.AddHead( new SheetLightning() );
	SpellList.AddHead( new Invisibility() );
	SpellList.AddHead( new Levitate() );
	SpellList.AddHead( new ForceBarrier() );
	SpellList.AddHead( new WeatherChange() );
	SpellList.AddHead( new Teleport() );
	SpellList.AddHead( new ForceBlast() );
	SpellList.AddHead( new Heal() );
	SpellList.AddHead( new GroupHeal() );
	SpellList.AddHead( new Weaken() );
	SpellList.AddHead( new Materialize() );
	SpellList.AddHead( new Toughskin() );
	SpellList.AddHead( new CurePoison() );
	SpellList.AddHead( new Haste() );
	SpellList.AddHead( new Grounding() );
	SpellList.AddHead( new Strength() );
	SpellList.AddHead( new Stoneskin() );
	SpellList.AddHead( new Etherealize() );
	SpellList.AddHead( new MajorHeal() );
	SpellList.AddHead( new Revive() );
	SpellList.AddHead( new Depetrification() );
	SpellList.AddHead( new Petrify() );
	SpellList.AddHead( new Earthquake() );
	iSpell = 1;
}

void PrintProps() {
	char* pFileName = "test.dat";
	CFile f;
TRY
{
    f.Open( pFileName, CFile::modeCreate | CFile::modeWrite );
}
CATCH( CFileException, e )
{
    #ifdef _DEBUG
        afxDump << "File could not be opened " << e->m_cause << "\n";
    #endif
}
END_CATCH

	CArchive fout( &f, CArchive::store );
	CString WholeStr, str;

	POSITION POS = MiscList.GetHeadPosition();
	WholeStr.Format("Name\tWeight\tValue\n");
	while (POS != NULL) {
		Object *pObj = (Object *) MiscList.GetNext( POS );
		str.Format("%s:\t%d\t%d\n", pObj->GetSpecialName(), pObj->m_iWeight, pObj->m_iValue );
		WholeStr += str;
	}
	fout.WriteString( WholeStr );

	WholeStr.Format("Name\tWeight\tValue\tSpeed\tRange\tDamage\tStun\tToHit\tDamType\n");
	POS = weaponlist.GetHeadPosition();
	while (POS != NULL) {
		Weapon *pWeapon = (Weapon *) weaponlist.GetNext( POS );
		CString damtype;
		if (pWeapon->m_iDamageType == Object::NON_MAGIC) damtype = CString("Normal");
		if (pWeapon->m_iDamageType == Object::FIRE_HIT) damtype = CString("Fire");
		if (pWeapon->m_iDamageType == Object::WATER_HIT) damtype = CString("Water");
		if (pWeapon->m_iDamageType == Object::EARTH_HIT) damtype = CString("Earth");
		if (pWeapon->m_iDamageType == Object::AIR_HIT) damtype = CString("Air");
		if (pWeapon->m_iDamageType == Object::POISON_HIT) damtype = CString("Poison");
		if (pWeapon->m_iDamageType == Object::LIFE_FORCE_HIT) damtype = CString("LifeForce");
		str.Format("%s:\t%d\t%d\t%d\t%d\t%d-%d\t%d\t%d\t%s\n", pWeapon->GetSpecialName(), pWeapon->m_iWeight, 
			pWeapon->m_iValue, pWeapon->m_iSpeed, pWeapon->m_iRange, pWeapon->m_iDamBase, pWeapon->m_iDamRange, 
			pWeapon->m_iStun, pWeapon->m_iToHit, damtype );
		WholeStr += str;
	}
	fout.WriteString( WholeStr );
	WholeStr = CString("");

	POS = armourlist.GetHeadPosition();
	WholeStr.Format("Name\tWeight\tValue\tSpeed\tDamAbs\n");
	while (POS != NULL) {
		Armour *pArmour = (Armour *) armourlist.GetNext( POS );
		str.Format("%s:\t%d\t%d\t%d\t%d\n", pArmour->GetSpecialName(), pArmour->m_iWeight, pArmour->m_iValue,
			pArmour->m_iSpeed, pArmour->m_iDamageAbsorption);
		WholeStr += str;
	}
	fout.WriteString( WholeStr );

	fout.Close();
	f.Close();
}

void MakeLists() {

	MakeSpellList();

	/*
	MakeWeaponList();
	DrawProgressBar( 10, CGREEN );

	MakeArmourList();
	DrawProgressBar( 20, CGREEN );

	MakeMiscList();
	DrawProgressBar( 30, CGREEN );

	MakeFurnitureList();
	DrawProgressBar( 40, CGREEN );

	MakeTrapList();
	DrawProgressBar( 50, CGREEN );

	MakeSpellList();
	DrawProgressBar( 60, CGREEN );

	MakeSceneryList();
	DrawProgressBar( 70, CGREEN );

	MakeMagicList();
	DrawProgressBar( 80, CGREEN );
	*/

}

void DeleteWeaponList() {
	while (!weaponlist.IsEmpty()) {
		delete weaponlist.RemoveHead();
	}	
	iWeapon = 0;
}
void DeleteArmourList() {
	while (!armourlist.IsEmpty()) {
		delete armourlist.RemoveHead();
	}
	iArmour = 0;
}
void DeleteSceneryList() {
	while (!scenerylist.IsEmpty()) {
		delete scenerylist.RemoveHead();
	}
	iScenery = 0;
}
void DeleteTrapList() {
	while (!TrapList.IsEmpty()) {
		delete TrapList.RemoveHead();
	}
	iTrap = 0;
}
void DeleteSpellList() {
	while (!SpellList.IsEmpty()) {
		delete SpellList.RemoveHead();
	}
	iSpell = 0;
}
void DeleteMagicList() {
	while (!MagicList.IsEmpty()) {
		delete MagicList.RemoveHead();
	}
	iMagic = 0;
}
void DeleteMiscList() {
	while (!MiscList.IsEmpty()) {
		delete MiscList.RemoveHead();
	}
	iMisc = 0;
}


void DeleteLists() {
	DeleteWeaponList();
	DeleteArmourList();
	DeleteSceneryList();
	DeleteTrapList();
	DeleteSpellList();
	DeleteMagicList();
	DeleteMiscList();
}