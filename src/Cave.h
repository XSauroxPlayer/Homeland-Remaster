#ifndef _CAVE_H_
#define _CAVE_H_

#include "rand.h"

// class Cave
class Cave {
public:

	int fdat;		/* Hack -- cave flags */

	int ftyp;		/* Hack -- feature type */

	int i_idx;		/* Item index (in i_list) or zero	*/

	int m_idx;		/* Monster index (in m_list) or zero	*/

	Cave() { 
		fdat = 0x00;
		ftyp = 0x00;
		i_idx = m_idx = 0;
	}
	void place_rubble();
	void place_up_stairs();
	void place_down_stairs();
	void place_random_stairs();
	void place_locked_door();
	void place_secret_door();
	void place_random_door();
	void place_object(bool, bool );
	void place_trap();
	void place_gold();
	void place_monster(bool, bool );
	void place_monster_aux(int, bool, bool);
	/*
 * Determine if a "legal" grid is a "floor" grid
 *
 * Line 1 -- forbid doors, rubble, seams, walls
 *
 * Note that the terrain features are split by a one bit test
 * into those features which block line of sight and those that
 * do not, allowing an abusively fast single bit check below.
 */
	int floor_grid_bold() { return !(ftyp & 0x20); }

/*
 * Determine if a "legal" grid is a "clean" floor grid
 *
 * Line 1 -- forbid doors, rubble, seams, walls
 * Line 2 -- forbid terrain features
 * Line 3 -- forbid normal objects
 */
	int clean_grid_bold() { return
    (floor_grid_bold() && 
     (ftyp == 0x01) //&& 
     //(!i_idx) item index
	 ); }

/*
 * Determine if a "legal" grid is an "empty" floor grid
 *
 * Line 1 -- forbid doors, rubble, seams, walls
 * Line 2 -- forbid normal monsters
 * Line 3 -- forbid the player
 */
	int empty_grid_bold() { return
    (floor_grid_bold() //&& 
	//!(m_idx) monster index
	); }

/*
 * Determine if a "legal" grid is an "naked" floor grid
 *
 * Line 1 -- forbid doors, rubble, seams, walls
 * Line 2 -- forbid terrain features
 * Line 3 -- forbid normal objects
 * Line 4 -- forbid normal monsters
 * Line 5 -- forbid the player
 */
	int naked_grid_bold() { return 
    (floor_grid_bold() && 
     (ftyp == 0x01) //&& 
     //!(i_idx) && item index
     //!(m_idx) monster index
	 ) ; }


#ifdef MONSTER_FLOW

  int cost;		/* Hack -- cost of flowing		*/
  int when;		/* Hack -- when cost was computed	*/

#endif

};

#endif
