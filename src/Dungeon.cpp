#include "stdafx.h"
#include "Homeland.h"

//#include "Object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include "angband.h"
#include "DungeonMap.h"


/*
 * Note that Level generation is *not* an important bottleneck,
 * though it can be annoyingly slow on older machines...  Thus
 * we emphasize "simplicity" and "correctness" over "speed".
 *
 * This entire file is only needed for generating levels.
 * This may allow smart compilers to only load it when needed.
 *
 * Consider the "v_info.txt" file for vault generation.
 *
 * In this file, we use the "special" granite and perma-wall sub-types,
 * where "basic" is normal, "inner" is inside a room, "outer" is the
 * outer wall of a room, and "solid" is the outer wall of the dungeon
 * or any walls that may not be pierced by corridors.  Thus the only
 * wall type that may be pierced by a corridor is the "outer granite"
 * type.  The "basic granite" type yields the "actual" corridors.
 *
 * Note that we use the special "solid" granite wall type to prevent
 * multiple corridors from piercing a wall in two adjacent locations,
 * which would be messy, and we use the special "outer" granite wall
 * to indicate which walls "surround" rooms, and may thus be "pierced"
 * by corridors entering or leaving the room.
 *
 * Note that a tunnel which attempts to leave a room near the "edge"
 * of the dungeon in a direction toward that edge will cause "silly"
 * wall piercings, but will have no permanently incorrect effects,
 * as long as the tunnel can *eventually* exit from another side.
 * And note that the wall may not come back into the room by the
 * hole it left through, so it must bend to the left or right and
 * then optionally re-enter the room (at least 2 grids away).  This
 * is not a problem since every room that is large enough to block
 * the passage of tunnels is also large enough to allow the tunnel
 * to pierce the room itself several times.
 *
 * Note that no two corridors may enter a room through adjacent grids,
 * they must either share an entryway or else use entryways at least
 * two grids apart.  This prevents "large" (or "silly") doorways.
 *
 * To create rooms in the dungeon, we first divide the dungeon up
 * into "blocks" of 11x11 grids each, and require that all rooms
 * occupy a rectangular group of blocks.  As long as each room type
 * reserves a sufficient number of blocks, the room building routines
 * will not need to check bounds.  Note that most of the normal rooms
 * actually only use 23x11 grids, and so reserve 33x11 grids.
 *
 * Note that the use of 11x11 blocks (instead of the old 33x11 blocks)
 * allows more variability in the horizontal placement of rooms, and
 * at the same time has the disadvantage that some rooms (two thirds
 * of the normal rooms) may be "split" by panel boundaries.  This can
 * induce a situation where a player is in a room and part of the room
 * is off the screen.  It may be annoying enough to go back to 33x11
 * blocks to prevent this visual situation.
 *
 * Note that the dungeon generation routines are much different (2.7.5)
 * and perhaps "DUN_ROOMS" should be less than 50.
 *
 * XXX XXX XXX Note that it is possible to create a room which is only
 * connected to itself, because the "tunnel generation" code allows a
 * tunnel to leave a room, wander around, and then re-enter the room.
 *
 * XXX XXX XXX Note that it is possible to create a set of rooms which
 * are only connected to other rooms in that set, since there is nothing
 * explicit in the code to prevent this from happening.  But this is less
 * likely than the "isolated room" problem, because each room attempts to
 * connect to another room, in a giant cycle, thus requiring at least two
 * bizarre occurances to create an isolated section of the dungeon.
 *
 * Note that (2.7.9) monster pits have been split into monster "nests"
 * and monster "pits".  The "nests" have a collection of monsters of a
 * given type strewn randomly around the room (jelly, animal, or undead),
 * while the "pits" have a collection of monsters of a given type placed
 * around the room in an organized manner (orc, troll, giant, dragon, or
 * demon).  Note that both "nests" and "pits" are now "level dependant",
 * and both make 16 "expensive" calls to the "get_mon_num()" function.
 *
 * Note that the cave grid flags changed in a rather drastic manner
 * for Angband 2.8.0 (and 2.7.9+), in particular, dungeon terrain
 * features, such as doors and stairs and traps and rubble and walls,
 * are all handled as a set of 64 possible "terrain features", and
 * not as "fake" objects (440-479) as in pre-2.8.0 versions.
 *
 * The 64 new "dungeon features" will also be used for "visual display"
 * but we must be careful not to allow, for example, the user to display
 * hidden traps in a different way from floors, or secret doors in a way
 * different from granite walls, or even permanent granite in a different
 * way from granite.  XXX XXX XXX
 */


#include "Dungeon.h"

/*
 * Generates a random dungeon level			-RAK-	
 *
 * Hack -- regenerate any "overflow" levels
 *
 * Hack -- allow auto-scumming via a gameplay option.
 */
Dungeon::Dungeon( int iCurWid, int iCurHgt)
{
    int num;


    /* Generate */
    for (num = 0; TRUE; num++)
    {
        bool okay = TRUE;

        char *why = NULL;


        /* Hack -- Reset heaps */
        int i_max = 1;
        int m_max = 1;


        /* Mega-Hack -- no panel yet */
        int panel_row_min = 0;
        int panel_row_max = 0;
        int panel_col_min = 0;
        int panel_col_max = 0;


        /* Reset the monster generation level */
		dun_level = monster_level = 1;

        /* Reset the object generation level */
        object_level = dun_level;

        /* Build a real level */
        {
            /* Big dungeon */
            cur_hgt = iCurHgt;
            cur_wid = iCurWid;
			cave = new Cave * [cur_wid];
			for (int i=0; i<cur_wid; i++) cave[i] = new Cave [cur_hgt];

			room_map = new bool * [cur_wid/ BLOCK_WID];
			for (i=0; i<cur_wid/BLOCK_WID; i++) room_map[i] = new bool [cur_hgt / BLOCK_HGT ];

            /* Determine number of panels */
            int max_panel_rows = (cur_hgt / SCREEN_HGT) * 2 - 2;
            int max_panel_cols = (cur_wid / SCREEN_WID) * 2 - 2;

            /* Assume illegal panel */
            int panel_row = max_panel_rows;
            int panel_col = max_panel_cols;

            /* Make a dungeon */
            cave_gen();
        }


        /* Prevent object over-flow */
        if (i_max >= MAX_I_IDX)
        {
            /* Message */
            why = "too many objects";

            /* Message */
            okay = FALSE;
        }

        /* Prevent monster over-flow */
        if (m_max >= MAX_M_IDX)
        {
            /* Message */
            why = "too many monsters";

            /* Message */
            okay = FALSE;
        }

        /* Accept */
        if (okay) break;


        /* Message */
        if (why) {
			char msg[80];
			sprintf(msg, "Generation restarted (%s)", why );
			AfxMessageBox( msg );
		}

        /* Wipe the objects */
        //wipe_i_list();

        /* Wipe the monsters */
        //wipe_m_list();
    }

    /* Remember when this level was "created" */
    //old_turn = turn;
}

Dungeon::~Dungeon() {
	for (int i=0; i<cur_wid; i++) delete[] cave[i];
	delete[] cave;

	for (i=0; i<cur_wid/BLOCK_WID; i++) delete[] room_map[i];
	delete[] room_map;
}

/*
 * Array of room types (assumes 11x11 blocks)
 */
static Room room[ROOM_MAX] =
{
    { 0, 0, 0, 0, 0 },		/* 0 = Nothing */
    { 0, 0, -1, 1, 1 },		/* 1 = Simple (33x11) */
    { 0, 0, -1, 1, 1 },		/* 2 = Overlapping (33x11) */
    { 0, 0, -1, 1, 3 },		/* 3 = Crossed (33x11) */
    { 0, 0, -1, 1, 3 },		/* 4 = Large (33x11) */
    { 0, 0, -1, 1, 5 },		/* 5 = Monster nest (33x11) */
    { 0, 0, -1, 1, 5 },		/* 6 = Monster pit (33x11) */
    { 0, 1, -1, 1, 5 },		/* 7 = Lesser vault (33x22) */
    { -1, 2, -2, 3, 10 }	/* 8 = Greater vault (66x44) */
};

/*
 * Global array for looping through the "keypad directions"
 */
int ddd[9] = { 2, 8, 6, 4, 3, 1, 9, 7, 5 };

/*
 * Global arrays for converting "keypad direction" into offsets
 */
int ddx[10] = { 0, -1, 0, 1, -1, 0, 1, -1, 0, 1 };
int ddy[10] = { 0, 1, 1, 1, 0, 0, 0, -1, -1, -1 };

/*
 * Global arrays for optimizing "ddx[ddd[i]]" and "ddy[ddd[i]]"
 */
int ddx_ddd[9] = { 0, 0, 1, -1, 1, -1, 1, -1, 0 };
int ddy_ddd[9] = { 1, -1, 0, 0, 1, 1, -1, -1, 0 };

/*
 * Always picks a correct direction		
 */
void Dungeon::correct_dir(int &rdir, int &cdir, int y1, int x1, int y2, int x2)
{
    /* Extract vertical and horizontal directions */
    rdir = (y1 == y2) ? 0 : (y1 < y2) ? 1 : -1;
    cdir = (x1 == x2) ? 0 : (x1 < x2) ? 1 : -1;

    /* Never move diagonally */
    if (rdir && cdir)
    {
        if (rand_int(100) < 50)
        {
            rdir = 0;
        }
        else
        {
            cdir = 0;
        }
    }
}



/*

/*
 * Count the number of walls adjacent to the given grid.
 *
 * Note -- Assumes "in_bounds(y, x)"
 *
 * We count only granite walls and permanent walls.
 */
int Dungeon::next_to_walls(const int &x, const int &y)
{
    int        k = 0;

    if (cave[x][y+1].ftyp >= 0x38) k++;
    if (cave[x][y-1].ftyp >= 0x38) k++;
    if (cave[x+1][y].ftyp >= 0x38) k++;
    if (cave[x-1][y].ftyp >= 0x38) k++;

    return (k);
}


/*
 * Places "streamers" of rock through dungeon
 *
 * Note that their are actually six different terrain features used
 * to represent streamers.  Three each of magma and quartz, one for
 * basic vein, one with hidden gold, and one with known gold.  The
 * hidden gold types are currently unused.
 */
void Dungeon::build_streamer(int ftyp, int chance)
{
    int		i, tx, ty;
    int		y, x, dir;

    Cave *c_ptr;

    /* Hack -- Choose starting point */
    y = rand_spread(cur_hgt / 2, 10);
    x = rand_spread(cur_wid / 2, 15);

    /* Choose a random compass direction */
    dir = ddd[rand_int(8)];

    /* Place streamer into dungeon */
    while (TRUE)
    {
        /* One grid per density */
        for (i = 0; i < DUN_STR_DEN; i++)
        {
            int d = DUN_STR_RNG;

            /* Pick a nearby grid */
            while (1)
            {
                ty = rand_spread(y, d);
                tx = rand_spread(x, d);
                if (!in_bounds2(tx, ty)) continue;
                break;
            }

            /* Access the grid */
            c_ptr = &cave[tx][ty];

            /* Only convert "granite" walls */
            if (c_ptr->ftyp < 0x38) continue;
            if (c_ptr->ftyp > 0x3B) continue;

            /* Clear previous contents, add proper vein type */
            c_ptr->ftyp = ftyp;

            /* Hack -- Add some treasure XXX XXX XXX */
            if (rand_int(chance) == 0) c_ptr->ftyp |= 0x04;
        }

        /* Advance the streamer */
        y += ddy[dir];
        x += ddx[dir];

        /* Quit before leaving the dungeon */
        if (!in_bounds(y, x)) break;
    }
}



/*
 * Create up to "num" objects near the given coordinates
 * Only really called by some of the "vault" routines.
 */
void Dungeon::vault_objects(int y, int x, int num)
{
    int        i, j, k;

    /* Attempt to place 'num' objects */
    for (; num > 0; --num)
    {
        /* Try up to 11 spots looking for empty space */
        for (i = 0; i < 11; ++i)
        {
            /* Pick a random location */
            while (1)
            {
				j = rand_spread(x, 3);
				k = rand_spread(y, 2);
                if (!in_bounds(j,k)) continue;
                break;
            }

            /* Require "clean" floor space */
            if (!cave[j][k].clean_grid_bold()) continue;

            /* Place an item */
            if (rand_int(100) < 75)
            {
                cave[j][k].place_object(FALSE, FALSE);
            }

            /* Place gold */
            else
            {
                cave[j][k].place_gold();
            }

            /* Placement accomplished */
            break;
        }
    }
}


/*
 * Place a trap with a given displacement of point
 */
void Dungeon::vault_trap_aux(int y, int x, int yd, int xd)
{
    int		count, y1, x1;

    /* Place traps */
    for (count = 0; count <= 5; count++)
    {
        /* Get a location */
        while (1)
        {
            x1 = rand_spread(x, xd);
            y1 = rand_spread(y, yd);
            if (!in_bounds(x1, y1)) continue;
            break;
        }

        /* Require "naked" floor grids */
        if (!cave[x1][y1].naked_grid_bold()) continue;

        /* Place the trap */
        cave[x1][y1].place_trap();

        /* Done */
        break;
    }
}


/*
 * Place some traps with a given displacement of given location
 */
void Dungeon::vault_traps(int y, int x, int yd, int xd, int num)
{
    int i;

    for (i = 0; i < num; i++)
    {
        vault_trap_aux(y, x, yd, xd);
    }
}

/*
 * Approximate Distance between two points.
 *
 * When either the X or Y component dwarfs the other component,
 * this function is almost perfect, and otherwise, it tends to
 * over-estimate about one grid per fifteen grids of distance.
 *
 * Algorithm: hypot(dy,dx) = max(dy,dx) + min(dy,dx) / 2
 */
int distance(int y1, int x1, int y2, int x2)
{
    int dy, dx, d;

    /* Find the absolute y/x distance components */
    dy = (y1 > y2) ? (y1 - y2) : (y2 - y1);
    dx = (x1 > x2) ? (x1 - x2) : (x2 - x1);

    /* Hack -- approximate the distance */
    d = (dy > dx) ? (dy + (dx>>1)) : (dx + (dy>>1));

    /* Return the distance */
    return (d);
}
/*
 * A simple, fast, integer-based line-of-sight algorithm.  By Joseph Hall,
 * 4116 Brewster Drive, Raleigh NC 27606.  Email to jnh@ecemwl.ncsu.edu.
 *
 * Returns TRUE if a line of sight can be traced from (x1,y1) to (x2,y2).
 *
 * The LOS begins at the center of the tile (x1,y1) and ends at the center of
 * the tile (x2,y2).  If los() is to return TRUE, all of the tiles this line
 * passes through must be floor tiles, except for (x1,y1) and (x2,y2).
 *
 * We assume that the "mathematical corner" of a non-floor tile does not
 * block line of sight.
 *
 * Because this function uses (short) ints for all calculations, overflow may
 * occur if dx and dy exceed 90.
 *
 * Once all the degenerate cases are eliminated, the values "qx", "qy", and
 * "m" are multiplied by a scale factor "f1 = abs(dx * dy * 2)", so that
 * we can use integer arithmetic.
 *
 * We travel from start to finish along the longer axis, starting at the border
 * between the first and second tiles, where the y offset = .5 * slope, taking
 * into account the scale factor.  See below.
 *
 * Also note that this function and the "move towards target" code do NOT
 * share the same properties.  Thus, you can see someone, target them, and
 * then fire a bolt at them, but the bolt may hit a wall, not them.  However,
 * by clever choice of target locations, you can sometimes throw a "curve".
 *
 * Note that "line of sight" is not "reflexive" in all cases.
 *
 * Use the "projectable()" routine to test "spell/missile line of sight".
 *
 * Use the "update_view()" function to determine player line-of-sight.
 */
bool Dungeon::los(int y1, int x1, int y2, int x2)
{
    /* Delta */
    int dx, dy;

    /* Absolute */    
    int ax, ay;

    /* Signs */
    int sx, sy;
        
    /* Fractions */
    int qx, qy;
        
    /* Scanners */
    int tx, ty;
    
    /* Scale factors */
    int f1, f2;

    /* Slope, or 1/Slope, of LOS */
    int m;


    /* Extract the offset */
    dy = y2 - y1;
    dx = x2 - x1;

    /* Extract the absolute offset */
    ay = abs(dy);
    ax = abs(dx);


    /* Handle adjacent (or identical) grids */
    if ((ax < 2) && (ay < 2)) return (TRUE);


    /* Paranoia -- require "safe" origin */
    /* if (!in_bounds(y1, x1)) return (FALSE); */


    /* Directly South/North */
    if (!dx)
    {
        /* South -- check for walls */
        if (dy > 0)
        {
            for (ty = y1 + 1; ty < y2; ty++)
            {
                if (!cave[x1][ty].floor_grid_bold()) return (FALSE);
            }
        }

        /* North -- check for walls */
        else
        {
            for (ty = y1 - 1; ty > y2; ty--)
            {
                if (!cave[x1][ty].floor_grid_bold()) return (FALSE);
            }
        }

        /* Assume los */
        return (TRUE);
    }

    /* Directly East/West */
    if (!dy)
    {
        /* East -- check for walls */
        if (dx > 0)
        {
            for (tx = x1 + 1; tx < x2; tx++)
            {
                if (!cave[tx][y1].floor_grid_bold()) return (FALSE);
            }
        }

        /* West -- check for walls */
        else
        {
            for (tx = x1 - 1; tx > x2; tx--)
            {
                if (!cave[tx][y1].floor_grid_bold()) return (FALSE);
            }
        }

        /* Assume los */
        return (TRUE);
    }


    /* Extract some signs */
    sx = (dx < 0) ? -1 : 1;
    sy = (dy < 0) ? -1 : 1;


    /* Vertical "knights" */
    if (ax == 1)
    {
        if (ay == 2)
        {
            if (cave[x1][y1 + sy].floor_grid_bold()) return (TRUE);
        }
    }

    /* Horizontal "knights" */
    else if (ay == 1)
    {
        if (ax == 2)
        {
            if (cave[x1 + sx][y1].floor_grid_bold()) return (TRUE);
        }
    }


    /* Calculate scale factor div 2 */
    f2 = (ax * ay);

    /* Calculate scale factor */
    f1 = f2 << 1;


    /* Travel horizontally */
    if (ax >= ay)
    {
        /* Let m = dy / dx * 2 * (dy * dx) = 2 * dy * dy */
        qy = ay * ay;
        m = qy << 1;
        
        tx = x1 + sx;

        /* Consider the special case where slope == 1. */
        if (qy == f2)
        {
            ty = y1 + sy;
            qy -= f1;
        }
        else
        {
            ty = y1;
        }

        /* Note (below) the case (qy == f2), where */
        /* the LOS exactly meets the corner of a tile. */
        while (x2 - tx)
        {
            if (!cave[tx][ty].floor_grid_bold()) return (FALSE);
            
            qy += m;

            if (qy < f2)
            {
                tx += sx;
            }
            else if (qy > f2)
            {
                ty += sy;
                if (!cave[tx][ty].floor_grid_bold()) return (FALSE);
                qy -= f1;
                tx += sx;
            }
            else
            {
                ty += sy;
                qy -= f1;
                tx += sx;
            }
        }
    }

    /* Travel vertically */
    else
    {
        /* Let m = dx / dy * 2 * (dx * dy) = 2 * dx * dx */
        qx = ax * ax;
        m = qx << 1;

        ty = y1 + sy;
        
        if (qx == f2)
        {
            tx = x1 + sx;
            qx -= f1;
        }
        else
        {
            tx = x1;
        }

        /* Note (below) the case (qx == f2), where */
        /* the LOS exactly meets the corner of a tile. */
        while (y2 - ty)
        {
            if (!cave[tx][ty].floor_grid_bold()) return (FALSE);
            
            qx += m;
            
            if (qx < f2)
            {
                ty += sy;
            }
            else if (qx > f2)
            {
                tx += sx;
                if (!cave[tx][ty].floor_grid_bold()) return (FALSE);
                qx -= f1;
                ty += sy;
            }
            else
            {
                tx += sx;
                qx -= f1;
                ty += sy;
            }
        }
    }

    /* Assume los */
    return (TRUE);
}



/*
 * Standard "find me a location" function
 *
 * Obtains a legal location within the given distance of the initial
 * location, and with "los()" from the source to destination location
 *
 * This function is often called from inside a loop which searches for
 * locations while increasing the "d" distance.
 *
 * Currently the "m" parameter is unused.
 */
void Dungeon::scatter(int *yp, int *xp, int y, int x, int d, int m)
{
    int nx, ny;

    /* Unused */
    m = m;

    /* Pick a location */
    while (TRUE)
    {
        /* Pick a new location */
        ny = rand_spread(y, d);
        nx = rand_spread(x, d);

        /* Ignore illegal locations and outer walls */
        if (!in_bounds(y, x)) continue;

        /* Ignore "excessively distant" locations */
        if ((d > 1) && (distance(y, x, ny, nx) > d)) continue;

        /* Require "line of sight" */
        if (los(y, x, ny, nx)) break;
    }

    /* Save the location */
    (*yp) = ny;
    (*xp) = nx;
}

/*
 * Hack -- Place some sleeping monsters near the given location
 */
void Dungeon::vault_monsters(int y1, int x1, int num)
{
    int          k, i, y, x;

    /* Try to summon "num" monsters "near" the given location */
    for (k = 0; k < num; k++)
    {
        /* Try nine locations */
        for (i = 0; i < 9; i++)
        {
            int d = 1;

            /* Pick a nearby location */
            scatter(&y, &x, y1, x1, d, 0);

            /* Require "empty" floor grids */
            if (!cave[x][y].empty_grid_bold()) continue;

            /* Place the monster (allow groups) */
            monster_level = dun_level + 2;
            cave[x][y].place_monster(TRUE, TRUE);
            monster_level = dun_level + 2;
        }
    }
}







/*
 * Count the number of "corridor" grids adjacent to the given grid.
 *
 * Note -- Assumes "in_bounds(y1, x1)"
 *
 * XXX XXX This routine currently only counts actual "empty floor"
 * grids which are not in rooms.  We might want to also count stairs,
 * open doors, closed doors, etc.
 */
int Dungeon::next_to_corr(int y1, int x1)
{
    int i, y, x, k = 0;

    Cave *c_ptr;

    /* Scan adjacent grids */
    for (i = 0; i < 4; i++)
    {
        /* Extract the location */
        x = x1 + ddx_ddd[i];
        y = y1 + ddy_ddd[i];

        /* Skip non floors */		
        if (!cave[x][y].floor_grid_bold()) continue;

        /* Access the grid */
        c_ptr = &cave[x][y];

        /* Skip non "empty floor" grids */
        if (c_ptr->ftyp != 0x01) continue;

        /* Skip grids inside rooms */
        if (c_ptr->fdat & CAVE_ROOM) continue;

        /* Count these grids */
        k++;
    }

    /* Return the number of corridors */
    return (k);
}


/*
 * Determine if the given location is "between" two walls,
 * and "next to" two corridor spaces.
 *
 * Assumes "in_bounds(y,x)"
 */
bool Dungeon::possible_doorway(int y, int x)
{
    /* Count the adjacent corridors */
    if (next_to_corr(y, x) >= 2)
    {
        /* Check Vertical */
        if ((cave[x][y-1].ftyp >= 0x32) &&
            (cave[x][y+1].ftyp >= 0x32))
        {
            return (TRUE);
        }

        /* Check Horizontal */
        if ((cave[x-1][y].ftyp >= 0x32) &&
            (cave[x+1][y].ftyp >= 0x32))
        {
            return (TRUE);
        }
    }

    /* No doorway */
    return (FALSE);
}


/*
 * Places door at y, x position if at least 2 walls found	
 */
void Dungeon::try_door(int y, int x)
{
    /* Paranoia */
    if (!in_bounds(x, y)) return;

    /* Ignore walls */
    if (cave[x][y].ftyp >= 0x32) return;

    /* Ignore room grids */
    if (cave[x][y].fdat & CAVE_ROOM) return;

    /* Occasional door (if allowed) */
    if ((rand_int(100) < DUN_TUN_JCT) && possible_doorway(y, x))
    {
        /* Place a door */
        cave[x][y].place_random_door();
    }
}




/*
 * Attempt to build a room of the given type at the given block
 *
 * Note that we restrict the number of "crowded" rooms to reduce
 * the chance of overflowing the monster list during level creation.
 */
bool Dungeon::room_build(int y0, int x0, int typ)
{
    int y, x, y1, x1, y2, x2;


    /* Restrict level */
    if (dun_level < room[typ].level) return (FALSE);

    /* Restrict "crowded" rooms */
    if (crowded && ((typ == 5) || (typ == 6))) return (FALSE);

    /* Extract blocks */
    x1 = x0 + room[typ].dx1;
    x2 = x0 + room[typ].dx2;
    y1 = y0 + room[typ].dy1;
    y2 = y0 + room[typ].dy2;

    /* Never run off the screen */
    if ((x1 < 0) || (x2 >= col_rooms)) return (FALSE);
    if ((y1 < 0) || (y2 >= row_rooms)) return (FALSE);

    /* Verify open space */
    for (y = y1; y <= y2; y++)
    {
        for (x = x1; x <= x2; x++)
        {
            if (room_map[x][y]) return (FALSE);
        }
    }

    /* XXX XXX XXX It is *extremely* important that the following */
    /* calculation is *exactly* correct to prevent memory errors */

    /* Acquire the location of the room */
    y = ((y1 + y2 + 1) * BLOCK_HGT) / 2;
    x = ((x1 + x2 + 1) * BLOCK_WID) / 2;

    /* Build a room */
    switch (typ)
    {
        /* Build an appropriate room */
        case 6: BuildPits(y, x); break;
        case 5: BuildNests(y, x); break;
        case 4: BuildLargeRoom(y, x); break;
        case 3: BuildCrossShaped(y, x); break;
        case 2: BuildOverlapping(y, x); break;
        case 1: BuildNormal(y, x); break;

        /* Paranoia */
        default: return (FALSE);
    }

    /* Save the room location */
    if (cent_n < CENT_MAX)
    {
        cent[cent_n].y = y;
        cent[cent_n].x = x;
        cent_n++;
    }

    /* Reserve some blocks */
    for (y = y1; y <= y2; y++)
    {
        for (x = x1; x <= x2; x++)
        {
            room_map[x][y] = TRUE;
        }
    }

    /* Count "crowded" rooms */
    if ((typ == 5) || (typ == 6)) crowded = TRUE;

    /* Success */
    return (TRUE);
}


/*
 * Generate a new dungeon level
 */
void Dungeon::cave_gen()
{
    int		i, k, y, x, y1, x1;

    /* Hack -- Start with basic granite */
    for (y = 0; y < cur_hgt; y++)
    {
        for (x = 0; x < cur_wid; x++)
        {
            Cave *c_ptr = &cave[x][y];

            /* Clear all features, set to granite */
            c_ptr->ftyp = 0x38;
        }
    }

    /* Actual maximum number of rooms on this level */
    row_rooms = cur_hgt / BLOCK_HGT;
    col_rooms = cur_wid / BLOCK_WID;

    /* Initialize the room table */
    for (y = 0; y < row_rooms; y++)
    {
        for (x = 0; x < col_rooms; x++)
        {
            room_map[x][y] = FALSE;
        }
    }


    /* No "crowded" rooms yet */
    crowded = FALSE;


    /* No rooms yet */
    cent_n = 0;

    /* Build some rooms */
    for (i = 0; i < DUN_ROOMS; i++)
    {
        /* Pick a block for the room */
        x = rand_int(col_rooms);
        y = rand_int(row_rooms);

        /* Attempt an "unusual" room */
        if (rand_int(DUN_UNUSUAL) < dun_level)
        {
            /* Roll for room type */
            k = rand_int(100);

            /* Attempt a very unusual room */
            if (rand_int(DUN_UNUSUAL) < dun_level)
            {
                /* Type 8 -- Greater vault (10%) */
                //if ((k < 10) && room_build(y,x,8)) continue;

                /* Type 7 -- Lesser vault (15%) */
                //if ((k < 25) && room_build(y,x,7)) continue;

                /* Type 6 -- Monster pit (15%) */
                if ((k < 40) && room_build(y,x,6)) continue;

                /* Type 5 -- Monster nest (10%) */
                if ((k < 50) && room_build(y,x,5)) continue;
            }

            /* Type 4 -- Large room (25%) */
            if ((k < 25) && room_build(y,x,4)) continue;

            /* Type 3 -- Cross room (25%) */
            if ((k < 50) && room_build(y,x,3)) continue;

            /* Type 2 -- Overlapping (50%) */
            if ((k < 100) && room_build(y,x,2)) continue;
        }

        /* Attempt a trivial room */
        if (room_build(y,x,1)) continue;
    }


    /* Special boundary walls -- Top */
    for (x = 0; x < cur_wid; x++)
    {
        /* Clear previous contents, add "solid" perma-wall */
        cave[x][0].ftyp = 0x3F;
    }

    /* Special boundary walls -- Bottom */
    for (x = 0; x < cur_wid; x++)
    {
        /* Clear previous contents, add "solid" perma-wall */
        cave[x][cur_hgt-1].ftyp = 0x3F;
    }

    /* Special boundary walls -- Left */
    for (y = 0; y < cur_hgt; y++)
    {
		/* Clear previous contents, add "solid" perma-wall */
		cave[0][y].ftyp = 0x3F;
    }

    /* Special boundary walls -- Right */
    for (y = 0; y < cur_hgt; y++)
    {
         /* Clear previous contents, add "solid" perma-wall */
		cave[cur_wid-1][y].ftyp = 0x3F;
    }


    /* Hack -- Scramble the room order */
    for (i = 0; i < cent_n; i++)
    {
        int pick1 = rand_int(cent_n);
        int pick2 = rand_int(cent_n);
        y1 = cent[pick1].y;
        x1 = cent[pick1].x;
        cent[pick1].y = cent[pick2].y;
        cent[pick1].x = cent[pick2].x;
        cent[pick2].y = y1;
        cent[pick2].x = x1;
    }

    /* Start with no tunnel doors */
    door_n = 0;

    /* Hack -- connect the first room to the last room */
    y = cent[cent_n-1].y;
    x = cent[cent_n-1].x;

    /* Connect all the rooms together */
    for (i = 0; i < cent_n; i++)
    {
        /* Connect the room to the previous room */
        build_tunnel(cent[i].y, cent[i].x, y, x);

        /* Remember the "previous" room */
        y = cent[i].y;
        x = cent[i].x;
    }

    /* Place intersection doors	 */
    for (i = 0; i < door_n; i++)
    {
        /* Extract junction location */
        y = door[i].y;
        x = door[i].x;

        /* Try placing doors */
        try_door(y, x - 1);
        try_door(y, x + 1);
        try_door(y - 1, x);
        try_door(y + 1, x);
    }


    /* Hack -- Add some magma streamers */
	/*
	for (i = 0; i < DUN_STR_MAG; i++)
    {
        build_streamer(0x32, DUN_STR_MC);
    }
	*/

    /* Hack -- Add some quartz streamers */
	/*
    for (i = 0; i < DUN_STR_QUA; i++)
    {
        build_streamer(0x33, DUN_STR_QC);
    }
	*/


    /* Place 3 or 4 down stairs near some walls */
    alloc_stairs(0x07, rand_range(3,4), 3);

    /* Place 1 or 2 up stairs near some walls */
    alloc_stairs(0x06, rand_range(1,2), 3);


    /* Basic "amount" */
    k = (dun_level / 3);
    if (k > 10) k = 10;
    if (k < 2) k = 2;


    /* Pick a base number of monsters */
    i = MIN_M_ALLOC_LEVEL + randint(8);

    /* Put some monsters in the dungeon */
    for (i = i + k; i > 0; i--)
    {
        //(void)alloc_monster(0, TRUE);
    }


    /* Place some traps in the dungeon */
    //alloc_object(ALLOC_SET_BOTH, ALLOC_TYP_TRAP, randint(k));

    /* Put some rubble in corridors */
    //alloc_object(ALLOC_SET_CORR, ALLOC_TYP_RUBBLE, randint(k));

    /* Put some objects in rooms */
    //alloc_object(ALLOC_SET_ROOM, ALLOC_TYP_OBJECT, randnor(DUN_AMT_ROOM, 3));

    /* Put some objects/gold in the dungeon */
    //alloc_object(ALLOC_SET_BOTH, ALLOC_TYP_OBJECT, randnor(DUN_AMT_ITEM, 3));
    //alloc_object(ALLOC_SET_BOTH, ALLOC_TYP_GOLD, randnor(DUN_AMT_GOLD, 3));
}



