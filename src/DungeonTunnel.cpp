#include "stdafx.h"
//#include "Homeland.h"
#define NOMC
//#include "Object.h"


#include "angband.h"
#include "Dungeon.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/*
 * Pick a random direction
 */
static void rand_dir(int &rdir, int &cdir)
{
    /* Pick a random direction */
    int i = rand_int(4);

    /* Extract the dy/dx components */
    rdir = ddy_ddd[i];
    cdir = ddx_ddd[i];
}


/*
 * Constructs a tunnel between two points
 *
 * This function must be called BEFORE any streamers are created,
 * since we use the special "granite wall" sub-types to keep track
 * of legal places for corridors to pierce rooms.
 *
 * We use "door_flag" to prevent excessive construction of doors
 * along overlapping corridors.
 *
 * We queue the tunnel grids to prevent door creation along a corridor
 * which intersects itself.
 *
 * We queue the wall piercing grids to prevent a corridor from leaving
 * a room and then coming back in through the same entrance.
 *
 * We "pierce" grids which are "outer" walls of rooms, and when we
 * do so, we change all adjacent "outer" walls of rooms into "solid"
 * walls so that no two corridors may use adjacent grids for exits.
 *
 * The "solid" wall check prevents corridors from "chopping" the
 * corners of rooms off, as well as "silly" door placement, and
 * "excessively wide" room entrances.
 */
void Dungeon::build_tunnel(int row1, int col1, int row2, int col2)
{
    int			i, y, x;
    int			tmp_row, tmp_col;
    int         row_dir, col_dir;
    int         start_row, start_col;
    int			main_loop_count = 0;

    bool		door_flag = FALSE;

    /* Reset the arrays */
    tunn_n = 0;
    wall_n = 0;

    /* Save the starting location */
    start_row = row1;
    start_col = col1;

    /* Start out in the correct direction */
    correct_dir(row_dir, col_dir, row1, col1, row2, col2);

    /* Keep going until done (or bored) */
    while ((row1 != row2) || (col1 != col2))
    {
        /* Mega-Hack -- Paranoia -- prevent infinite loops */
        if (main_loop_count++ > 2000) break;

        /* Allow bends in the tunnel */
        if (rand_int(100) < DUN_TUN_CHG)
        {
            /* Acquire the correct direction */
            correct_dir(row_dir, col_dir, row1, col1, row2, col2);

            /* Random direction */
            if (rand_int(100) < DUN_TUN_RND)
            {
                rand_dir(row_dir, col_dir);
            }
        }

        /* Get the next location */
        tmp_row = row1 + row_dir;
        tmp_col = col1 + col_dir;


        /* Extremely Important -- do not leave the dungeon */
        while (!in_bounds(tmp_col, tmp_row))
        {
            /* Acquire the correct direction */
            correct_dir(row_dir, col_dir, row1, col1, row2, col2);

            /* Random direction */
            if (rand_int(100) < DUN_TUN_RND)
            {
                rand_dir(row_dir, col_dir);
            }

            /* Get the next location */
            tmp_row = row1 + row_dir;
            tmp_col = col1 + col_dir;
        }


        /* Access the location */
        Cave *c_ptr = &cave[tmp_col][tmp_row];


        /* Avoid the edge of the dungeon */
        if (c_ptr->ftyp == 0x3F) continue;

        /* Avoid the edge of vaults */
        if (c_ptr->ftyp == 0x3E) continue;

        /* Avoid "solid" granite walls */
        if (c_ptr->ftyp == 0x3B) continue;

        /* Pierce "outer" walls of rooms */
        if (c_ptr->ftyp == 0x3A)
        {
            /* Acquire the "next" location */
            y = tmp_row + row_dir;
            x = tmp_col + col_dir;

            /* Hack -- Avoid outer/solid permanent walls */
            if (cave[x][y].ftyp == 0x3F) continue;
            if (cave[x][y].ftyp == 0x3E) continue;

            /* Hack -- Avoid outer/solid granite walls */
            if (cave[x][y].ftyp == 0x3A) continue;
            if (cave[x][y].ftyp == 0x3B) continue;

            /* Accept this location */
            row1 = tmp_row;
            col1 = tmp_col;

            /* Save the wall location */
            if (wall_n < WALL_MAX)
            {
                wall[wall_n].y = row1;
                wall[wall_n].x = col1;
                wall_n++;
            }

            /* Forbid re-entry near this piercing */
            for (y = row1 - 1; y <= row1 + 1; y++)
            {
                for (x = col1 - 1; x <= col1 + 1; x++)
                {
                    /* Convert adjacent "outer" walls as "solid" walls */
                    if (cave[x][y].ftyp == 0x3A)
                    {
                        /* Change the wall to a "solid" wall */
                        cave[x][y].ftyp = 0x3B;
                    }
                }
            }
        }

        /* Travel quickly through rooms */
        else if (c_ptr->fdat & CAVE_ROOM)
        {
            /* Accept the location */
            row1 = tmp_row;
            col1 = tmp_col;
        }

        /* Tunnel through all other walls */
        else if (c_ptr->ftyp >= 0x38)
        {
            /* Accept this location */
            row1 = tmp_row;
            col1 = tmp_col;

            /* Save the tunnel location */
            if (tunn_n < TUNN_MAX)
            {
                tunn[tunn_n].y = row1;
                tunn[tunn_n].x = col1;
                tunn_n++;
            }

            /* Allow door in next grid */
            door_flag = FALSE;
        }

        /* Handle corridor intersections or overlaps */
        else
        {
            /* Accept the location */
            row1 = tmp_row;
            col1 = tmp_col;

            /* Collect legal door locations */
            if (!door_flag)
            {
                /* Save the door location */
                if (door_n < DOOR_MAX)
                {
                    door[door_n].y = row1;
                    door[door_n].x = col1;
                    door_n++;
                }

                /* No door in next grid */
                door_flag = TRUE;
            }

            /* Hack -- allow pre-emptive tunnel termination */
            if (rand_int(100) >= DUN_TUN_CON)
            {
                /* Distance between row1 and start_row */
                tmp_row = row1 - start_row;
                if (tmp_row < 0) tmp_row = (-tmp_row);

                /* Distance between col1 and start_col */
                tmp_col = col1 - start_col;
                if (tmp_col < 0) tmp_col = (-tmp_col);

                /* Terminate the tunnel */
                if ((tmp_row > 10) || (tmp_col > 10)) break;
            }
        }
    }


    /* Turn the tunnel into corridor */
    for (i = 0; i < tunn_n; i++)
    {
        /* Access the grid */
        y = tunn[i].y;
        x = tunn[i].x;

        /* Clear previous contents, add a floor */
        cave[x][y].ftyp = 0x01;
    }


    /* Apply the piercings that we found */
    for (i = 0; i < wall_n; i++)
    {
        /* Access the grid */
        y = wall[i].y;
        x = wall[i].x;

        /* Clear previous contents, add up floor */
        cave[x][y].ftyp = 0x01;

        /* Occasional doorway */
        if (rand_int(100) < DUN_TUN_PEN)
        {
            /* Place a random door */
            cave[x][y].place_random_door();
        }
    }
}



