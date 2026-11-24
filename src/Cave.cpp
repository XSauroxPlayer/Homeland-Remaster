#include "stdafx.h"
//#include "Homeland.h"

//#include "Object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include "angband.h"
#include "cave.h"

/*
 * Convert existing terrain type to rubble
 */
void Cave::place_rubble()
{
    /* Clear previous contents, add rubble */
    ftyp = 0x31;
}



/*
 * Convert existing terrain type to "up stairs"
 */
void Cave::place_up_stairs()
{
    /* Clear previous contents, add up stairs */
    ftyp = 0x06;
}


/*
 * Convert existing terrain type to "down stairs"
 */
void Cave::place_down_stairs()
{
    /* Clear previous contents, add down stairs */
    ftyp = 0x07;
}





/*
 * Place an up/down staircase at given location
 */
void Cave::place_random_stairs()
{
    /* Paranoia */
    if (!clean_grid_bold()) return;

    /* Choose a staircase */
    if (rand_int(100) < 50)
    {
        place_down_stairs();
    }
    else
    {
        place_up_stairs();
    }
}


/*
 * Place a locked door at the given location
 */
void Cave::place_locked_door()
{
    /* Clear previous contents, add locked door */
    ftyp = 0x20 + randint(7);
}


/*
 * Place a secret door at the given location
 */
void Cave::place_secret_door()
{
    /* Clear previous contents, add up stairs */
    ftyp = 0x30;
}


/*
 * Place a random type of door at the given location
 */
void Cave::place_random_door()
{
    /* Choose an object */
    int tmp = rand_int(1000);

    /* Open doors (300/1000) */
    if (tmp < 300)
    {
        /* Clear previous contents, add open door */
        ftyp = 0x04;
    }

    /* Broken doors (100/1000) */
    else if (tmp < 400)
    {
        /* Clear previous contents, add broken door */
        ftyp = 0x05;
    }

    /* Secret doors (200/1000) */
    else if (tmp < 600)
    {
        /* Clear previous contents, add secret door */
        ftyp = 0x30;
    }

    /* Closed doors (300/1000) */
    else if (tmp < 900)
    {
        /* Clear previous contents, add closed door */
        ftyp = 0x20;
    }

    /* Locked doors (99/1000) */
    else if (tmp < 999)
    {
        /* Clear previous contents, add locked door */
        ftyp = 0x20 + randint(7);
    }

    /* Stuck doors (1/1000) */
    else
    {
        /* Clear previous contents, add jammed door */
        ftyp = 0x28 + rand_int(8);
    }
}


void Cave::place_object(bool, bool ) {};
void Cave::place_trap() {};
void Cave::place_gold() {};
void Cave::place_monster(bool, bool ) {};
void Cave::place_monster_aux(int, bool, bool) {};
