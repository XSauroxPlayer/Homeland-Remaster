#ifndef _DUNGEON_H_
#define _DUNGEON_H_

#include "rand.h"

/*
 * Dungeon generation values
 */
#define DUN_ROOMS	50	/* Number of rooms to attempt */
#define DUN_UNUSUAL	200	/* Level/chance of unusual room */	

/*
 * Dungeon tunnel generation values
 */
#define DUN_TUN_RND	10	/* Chance of random direction */
#define DUN_TUN_CHG	30	/* Chance of changing direction */
#define DUN_TUN_CON	15	/* Chance of extra tunneling */
#define DUN_TUN_PEN	25	/* Chance of doors at room entrances */
#define DUN_TUN_JCT	90	/* Chance of doors at tunnel junctions */

/*
 * Dungeon streamer generation values
 */
#define DUN_STR_DEN	5	/* Density of streamers */
#define DUN_STR_RNG	2	/* Width of streamers */
#define DUN_STR_MAG	3	/* Number of magma streamers */
#define DUN_STR_MC	90	/* 1/chance of treasure per magma */
#define DUN_STR_QUA	2	/* Number of quartz streamers */
#define DUN_STR_QC	40	/* 1/chance of treasure per quartz */

/*
 * Dungeon treausre allocation values
 */
#define DUN_AMT_ROOM	9	/* Amount of objects for rooms */
#define DUN_AMT_ITEM	3	/* Amount of objects for rooms/corridors */
#define DUN_AMT_GOLD	3	/* Amount of treasure for rooms/corridors */

/*
 * Hack -- Dungeon allocation "places"
 */
#define ALLOC_SET_CORR		1	/* Hallway */
#define ALLOC_SET_ROOM		2	/* Room */
#define ALLOC_SET_BOTH		3	/* Anywhere */

/*
 * Hack -- Dungeon allocation "types"
 */
#define ALLOC_TYP_RUBBLE	1	/* Rubble */
#define ALLOC_TYP_TRAP		3	/* Trap */
#define ALLOC_TYP_GOLD		4	/* Gold */
#define ALLOC_TYP_OBJECT	5	/* Object */



/*
 * Number of grids used to display the dungeon (vertically).
 * Must be a multiple of 11, probably hard-coded to 22.
 */
#define SCREEN_HGT	22

/*
 * Number of grids used to display the dungeon (horizontally).
 * Must be a multiple of 33, probably hard-coded to 66.
 */
#define SCREEN_WID	66


/*
 * Maximum dungeon height in grids, must be a multiple of SCREEN_HGT,
 * probably hard-coded to SCREEN_HGT * 3.
 */
#define MAX_HGT		66

/*
 * Maximum dungeon width in grids, must be a multiple of SCREEN_WID,
 * probably hard-coded to SCREEN_WID * 3.
 */

#define MAX_WID		198
/*
 * The "size" of a "generation block" in grids
 */
#define BLOCK_HGT	11
#define BLOCK_WID	11

/*
 * Maximum numbers of rooms along each axis (currently 6x6)
 */
//#define MAX_ROOMS_ROW	(MAX_HGT / BLOCK_HGT)
//#define MAX_ROOMS_COL	(MAX_WID / BLOCK_WID)


/*
 * Bounds on some arrays used in the "dun_data" structure.
 * These bounds are checked, though usually this is a formality.
 */
#define CENT_MAX	100
#define DOOR_MAX	200
#define WALL_MAX	500
#define TUNN_MAX	900


/*
 * Maximal number of room types
 */
#define ROOM_MAX	9

/*
 * Maximum array bounds for entity list arrays
 */
#define MAX_I_IDX	256	/* Max size for "i_list[]" */
#define MAX_M_IDX	512	/* Max size for "m_list[]" */

/*
 * Maximum dungeon level.  The player can never reach this level
 * in the dungeon, and this value is used for various calculations
 * involving object and monster creation.  It must be at least 100.
 * Setting it below 128 may prevent the creation of some objects.
 */
#define MAX_DEPTH	128

/*
 * Normal levels get at least 14 monsters
 */
#define MIN_M_ALLOC_LEVEL	14

/*
 * Global array for looping through the "keypad directions"
 */
extern int ddd[9];

/*
 * Global arrays for converting "keypad direction" into offsets
 */
extern int ddx[10];
extern int ddy[10];

/*
 * Global arrays for optimizing "ddx[ddd[i]]" and "ddy[ddd[i]]"
 */
extern int ddx_ddd[9];
extern int ddy_ddd[9];

/*
 * Room type information
 */

class Room
{
public:
    /* Required size in blocks */
    int dy1, dy2, dx1, dx2;

    /* Hack -- minimum level */
    int level;
};


/*
 * Dungeon generation data -- see "cave_gen()"
 */
//static dun_data *dun;



// Simple structure to hold a map location
//#define coord 
class coord
{
public:
    int y;
    int x;
};

#include "Cave.h"
extern Room room[ROOM_MAX];

// Structure to hold all "dungeon generation" data
class Dungeon
{
public:
    /* Array of centers of rooms */
    int cent_n;
    coord cent[CENT_MAX];

    /* Array of possible door locations */
    int door_n;
    coord door[DOOR_MAX];

    /* Array of wall piercing locations */
    int wall_n;
    coord wall[WALL_MAX];

    /* Array of tunnel grids */
    int tunn_n;
    coord tunn[TUNN_MAX];

    /* Number of blocks along each axis */
    int row_rooms;
    int col_rooms;

	// level of dungeon and monsters
	int dun_level, monster_level, object_level;
	int rating;

	// flag for wether to report room type
	int cheat_room;

    /* Array of which blocks are used */
    bool **room_map; //[MAX_ROOMS_COL][MAX_ROOMS_ROW];

    /* Hack -- there is a pit/nest on this level */
    bool crowded;

	int cur_hgt;
    int cur_wid;
	Dungeon( int iCurWid = MAX_WID, int iCurHgt = MAX_HGT);
	~Dungeon();
	void alloc_stairs(int ftyp, int num, int walls);
	void alloc_object(int set, int typ, int num);
	void cave_gen();
	void build_streamer(int ftyp, int chance);
	void vault_objects(int y, int x, int num);
	bool room_build(int y0, int x0, int typ);
    void BuildNormal(const int &y, const int &x); 
    void BuildOverlapping(const int &y, const int &x); 
    void BuildCrossShaped(const int &y, const int &x);
    void BuildLargeRoom(const int &y, const int &x);
    void BuildNests(const int &y, const int &x);
    void BuildPits(const int &y, const int &x);
	int next_to_walls(const int &x, const int &y);
	void vault_trap_aux(int y, int x, int yd, int xd);
	void vault_traps(int y, int x, int yd, int xd, int num);
	void vault_monsters(int y1, int x1, int num);
	int next_to_corr(int y1, int x1);
	bool possible_doorway(int y, int x);
	void try_door(int y, int x);
	void build_tunnel(int row1, int col1, int row2, int col2);
	void build_vault(int yval, int xval, int ymax, int xmax, char *data);
	void scatter(int *yp, int *xp, int y, int x, int d, int m);
	bool los(int y1, int x1, int y2, int x2);
	void correct_dir(int &rdir, int &cdir, int y1, int x1, int y2, int x2);
	Cave **cave;
	int in_bounds( const int &x, const int &y ) {
		// Determines if a map location is fully inside the outer walls
		return ((y > 0) && (x > 0) && (y<cur_hgt-1) && (x<cur_wid-1));
	}
	int in_bounds2( const int &x, const int &y ) {
		// Determines if a map location is on or inside the outer walls
		return ((y >= 0) && (x >= 0) && (y<cur_hgt) && (x<cur_wid));
	}

};

/*
 * Special cave grid flags
 */
#define CAVE_MARK	0x01 	/* memorized feature */
#define CAVE_GLOW	0x02 	/* self-illuminating */
#define CAVE_ICKY	0x04 	/* part of a vault */
#define CAVE_ROOM	0x08 	/* part of a room */
#define CAVE_LITE	0x10 	/* lite flag  */
#define CAVE_VIEW	0x20 	/* view flag */
#define CAVE_TEMP	0x40 	/* temp flag */
#define CAVE_XTRA	0x80 	/* misc flag */

#endif