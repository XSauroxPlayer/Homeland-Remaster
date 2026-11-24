#include "stdafx.h"
//#include "Homeland.h"

//#include "Object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include "angband.h"
#include "Dungeon.h"

/*
 * Places some staircases near walls
 */
void Dungeon::alloc_stairs(int ftyp, int num, int walls)
{
    int                 y, x, i, j, flag;

    Cave		*c_ptr;


    /* Place "num" stairs */
    for (i = 0; i < num; i++)
    {
        /* Place some stairs */
        for (flag = FALSE; !flag; )
        {
            /* Try several times, then decrease "walls" */
            for (j = 0; !flag && j <= 3000; j++)
            {
                /* Pick a random grid */
                y = rand_int(cur_hgt);
                x = rand_int(cur_wid);

                /* Require "naked" floor grid */
                if (!cave[x][y].naked_grid_bold()) continue;

                /* Require a certain number of adjacent walls */
                if (next_to_walls(x, y) < walls) continue;

                /* Access the grid */
                c_ptr = &cave[x][y];

                /* Town -- must go down */
                if (!dun_level)
                {
                    /* Clear previous contents, add down stairs */
                    c_ptr->ftyp = 0x07;
                }

                /* Quest -- must go up */
                else if (dun_level >= MAX_DEPTH-1)
                {
                    /* Clear previous contents, add up stairs */
                    c_ptr->ftyp = 0x06;
                }

                /* Requested type */
                else
                {
                    /* Clear previous contents, add stairs */
                    c_ptr->ftyp = ftyp;
                }

                /* All done */
                flag = TRUE;
            }

            /* Require fewer walls */
            if (walls) walls--;
        }
    }
}




/*
 * Allocates some objects (using "place" and "type")
 */
void Dungeon::alloc_object(int set, int typ, int num)
{
    int y, x, k;

    /* Place some objects */
    for (k = 0; k < num; k++)
    {
        /* Pick a "legal" spot */
        while (TRUE)
        {
            bool room;

            /* Location */
            y = rand_int(cur_hgt);
            x = rand_int(cur_wid);

            /* Require "naked" floor grid */
            if (!cave[x][y].naked_grid_bold()) continue;

            /* Check for "room" */
            room = (cave[x][y].fdat & CAVE_ROOM) ? TRUE : FALSE;

            /* Require corridor? */
            if ((set == ALLOC_SET_CORR) && room) continue;

            /* Require room? */
            if ((set == ALLOC_SET_ROOM) && !room) continue;

            /* Accept it */
            break;
        }

        /* Place something */
        switch (typ)
        {
            case ALLOC_TYP_RUBBLE:
                cave[x][y].place_rubble();
                break;

            case ALLOC_TYP_TRAP:
                cave[x][y].place_trap();
                break;

            case ALLOC_TYP_GOLD:
                cave[x][y].place_gold();
                break;

            case ALLOC_TYP_OBJECT:
                cave[x][y].place_object(FALSE, FALSE);
                break;
        }
    }
}

