#include "stdafx.h"
//#include "Homeland.h"

//#include "Object.h"

#include "angband.h"
#include "Dungeon.h"
#define NOMC

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/*
 * Room building routines.
 *
 * Six basic room types:
 *   1 -- normal
 *   2 -- overlapping
 *   3 -- cross shaped
 *   4 -- large room with features
 *   5 -- monster nests
 *   6 -- monster pits
 *   7 -- simple vaults
 *   8 -- greater vaults
 */

/*
 * Type 1 -- normal rectangular rooms
 */
void Dungeon::BuildNormal(const int &yval, const int &xval)
{
    int			y, x, y2, x2;
    int                 y1, x1;

    bool		light;

    Cave *c_ptr;


    /* Choose lite or dark */
    light = (dun_level <= randint(25));


    /* Pick a room size */
    y1 = yval - randint(4);
    y2 = yval + randint(3);
    x1 = xval - randint(11);
    x2 = xval + randint(11);


    /* Place a full floor under the room */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        for (x = x1 - 1; x <= x2 + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
            if (light) c_ptr->fdat |= CAVE_GLOW;
        }
    }

    /* Walls around the room */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        cave[x1-1][y].ftyp = 0x3A;
        cave[x2+1][y].ftyp = 0x3A;
    }
    for (x = x1 - 1; x <= x2 + 1; x++)
    {
        cave[x][y1-1].ftyp = 0x3A;
        cave[x][y2+1].ftyp = 0x3A;
    }


    /* Hack -- Occasional pillar room */
    if (rand_int(20) == 0)
    {
        for (y = y1; y <= y2; y += 2)
        {
            for (x = x1; x <= x2; x += 2)
            {
                cave[x][y].ftyp = 0x39;
            }
        }
    }

    /* Hack -- Occasional ragged-edge room */
    else if (rand_int(50) == 0)
    {
        for (y = y1 + 2; y <= y2 - 2; y += 2)
        {
            cave[x1][y].ftyp = 0x39;
            cave[x2][y].ftyp = 0x39;
        }
        for (x = x1 + 2; x <= x2 - 2; x += 2)
        {
            cave[x][y1].ftyp = 0x39;
            cave[x][y2].ftyp = 0x39;
        }
    }
}


/*
 * Type 2 -- Overlapping rectangular rooms
 */
void Dungeon::BuildOverlapping(const int &yval, const int &xval)
{
    int			y, x;
    int			y1a, x1a, y2a, x2a;
    int			y1b, x1b, y2b, x2b;

    bool		light;

    Cave *c_ptr;



    /* Choose lite or dark */
    light = (dun_level <= randint(25));


    /* Determine extents of the first room */
    y1a = yval - randint(4);
    y2a = yval + randint(3);
    x1a = xval - randint(11);
    x2a = xval + randint(10);

    /* Determine extents of the second room */
    y1b = yval - randint(3);
    y2b = yval + randint(4);
    x1b = xval - randint(10);
    x2b = xval + randint(11);


    /* Place a full floor for room "a" */
    for (y = y1a - 1; y <= y2a + 1; y++)
    {
        for (x = x1a - 1; x <= x2a + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
            if (light) c_ptr->fdat |= CAVE_GLOW;
        }
    }

    /* Place a full floor for room "b" */
    for (y = y1b - 1; y <= y2b + 1; y++)
    {
        for (x = x1b - 1; x <= x2b + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
            if (light) c_ptr->fdat |= CAVE_GLOW;
        }
    }


    /* Place the walls around room "a" */
    for (y = y1a - 1; y <= y2a + 1; y++)
    {
        cave[x1a-1][y].ftyp = 0x3A;
        cave[x2a+1][y].ftyp = 0x3A;
    }
    for (x = x1a - 1; x <= x2a + 1; x++)
    {
        cave[x][y1a-1].ftyp = 0x3A;
        cave[x][y2a+1].ftyp = 0x3A;
    }

    /* Place the walls around room "b" */
    for (y = y1b - 1; y <= y2b + 1; y++)
    {
        cave[x1b-1][y].ftyp = 0x3A;
        cave[x2b+1][y].ftyp = 0x3A;
    }
    for (x = x1b - 1; x <= x2b + 1; x++)
    {
        cave[x][y1b-1].ftyp = 0x3A;
        cave[x][y2b+1].ftyp = 0x3A;
    }



    /* Replace the floor for room "a" */
    for (y = y1a; y <= y2a; y++)
    {
        for (x = x1a; x <= x2a; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
        }
    }

    /* Replace the floor for room "b" */
    for (y = y1b; y <= y2b; y++)
    {
        for (x = x1b; x <= x2b; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
        }
    }
}



/*
 * Type 3 -- Cross shaped rooms
 *
 * Builds a room at a row, column coordinate
 *
 * Room "a" runs north/south, and Room "b" runs east/east
 * So the "central pillar" runs from x1a,y1b to x2a,y2b.
 *
 * Note that currently, the "center" is always 3x3, but I think that
 * the code below will work (with "bounds checking") for 5x5, or even
 * for unsymetric values like 4x3 or 5x3 or 3x4 or 3x5, or even larger.
 */
void Dungeon::BuildCrossShaped(const int &yval,const int &xval)
{
    int			y, x, dy, dx, wy, wx;
    int			y1a, x1a, y2a, x2a;
    int			y1b, x1b, y2b, x2b;

    bool		light;

    Cave *c_ptr;



    /* Choose lite or dark */
    light = (dun_level <= randint(25));


    /* For now, always 3x3 */
    wx = wy = 1;

    /* Pick max vertical size (at most 4) */
    dy = rand_range(3, 4);

    /* Pick max horizontal size (at most 15) */
    dx = rand_range(3, 11);


    /* Determine extents of the north/south room */
    y1a = yval - dy;
    y2a = yval + dy;
    x1a = xval - wx;
    x2a = xval + wx;

    /* Determine extents of the east/west room */
    y1b = yval - wy;
    y2b = yval + wy;
    x1b = xval - dx;
    x2b = xval + dx;


    /* Place a full floor for room "a" */
    for (y = y1a - 1; y <= y2a + 1; y++)
    {
        for (x = x1a - 1; x <= x2a + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
            if (light) c_ptr->fdat |= CAVE_GLOW;
        }
    }

    /* Place a full floor for room "b" */
    for (y = y1b - 1; y <= y2b + 1; y++)
    {
        for (x = x1b - 1; x <= x2b + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
            if (light) c_ptr->fdat |= CAVE_GLOW;
        }
    }


    /* Place the walls around room "a" */
    for (y = y1a - 1; y <= y2a + 1; y++)
    {
        cave[x1a-1][y].ftyp = 0x3A;
        cave[x2a+1][y].ftyp = 0x3A;
    }
    for (x = x1a - 1; x <= x2a + 1; x++)
    {
        cave[x][y1a-1].ftyp = 0x3A;
        cave[x][y2a+1].ftyp = 0x3A;
    }

    /* Place the walls around room "b" */
    for (y = y1b - 1; y <= y2b + 1; y++)
    {
        cave[x1b-1][y].ftyp = 0x3A;
        cave[x2b+1][y].ftyp = 0x3A;
    }
    for (x = x1b - 1; x <= x2b + 1; x++)
    {
        cave[x][y1b-1].ftyp = 0x3A;
        cave[x][y2b+1].ftyp = 0x3A;
    }


    /* Replace the floor for room "a" */
    for (y = y1a; y <= y2a; y++)
    {
        for (x = x1a; x <= x2a; x++)
        {
            cave[x][y].ftyp = 0x01;
        }
    }

    /* Replace the floor for room "b" */
    for (y = y1b; y <= y2b; y++)
    {
        for (x = x1b; x <= x2b; x++)
        {
            cave[x][y].ftyp = 0x01;
        }
    }



    /* Special features (3/4) */
    switch (rand_int(4))
    {
        /* Large solid middle pillar */
        case 1:
            for (y = y1b; y <= y2b; y++)
            {
                for (x = x1a; x <= x2a; x++)
                {
                    c_ptr = &cave[x][y];
                    c_ptr->ftyp = 0x39;
                }
            }
            break;

        /* Inner treasure vault */
        case 2:

            /* Build the vault */
            for (y = y1b; y <= y2b; y++)
            {
                cave[x1a][y].ftyp = 0x39;
                cave[x2a][y].ftyp = 0x39;
            }
            for (x = x1a; x <= x2a; x++)
            {
                cave[x][y1b].ftyp = 0x39;
                cave[x][y2b].ftyp = 0x39;
            }

            /* Place a secret door on the inner room */
            switch (rand_int(4))
            {
                case 0: cave[xval][y1b].place_secret_door(); break;
                case 1: cave[xval][y2b].place_secret_door(); break;
                case 2: cave[x1a][yval].place_secret_door(); break;
                case 3: cave[x2a][yval].place_secret_door(); break;
            }

            /* Place a treasure in the vault */
            cave[xval][yval].place_object(FALSE, FALSE);

            /* Let's guard the treasure well */
            vault_monsters(xval, yval, rand_int(2) + 3);

            /* Traps naturally */
            vault_traps(xval, yval, 4, 4, rand_int(3) + 2);

            break;


        /* Something else */
        case 3:

            /* Occasionally pinch the center shut */
            if (rand_int(3) == 0)
            {
                /* Pinch the east/west sides */
                for (y = y1b; y <= y2b; y++)
                {
                    if (y == yval) continue;
                    cave[x1a - 1][y].ftyp = 0x39;
                    cave[x2a + 1][y].ftyp = 0x39;
                }

                /* Pinch the north/south sides */
                for (x = x1a; x <= x2a; x++)
                {
                    if (x == xval) continue;
                    cave[x][y1b - 1].ftyp = 0x39;
                    cave[x][y2b + 1].ftyp = 0x39;
                }

                /* Sometimes shut using secret doors */
                if (rand_int(3) == 0)
                {
                    cave[x1a - 1][yval].place_secret_door();
                    cave[x2a + 1][yval].place_secret_door();
                    cave[xval][y1b - 1].place_secret_door();
                    cave[xval][y2b + 1].place_secret_door();
                }
            }

            /* Occasionally put a "plus" in the center */
            else if (rand_int(3) == 0)
            {
                cave[xval][yval].ftyp = 0x39;
                cave[xval][y1b].ftyp = 0x39;
                cave[xval][y2b].ftyp = 0x39;
                cave[x1a][yval].ftyp = 0x39;
                cave[x2a][yval].ftyp = 0x39;
            }

            /* Occasionally put a pillar in the center */
            else if (rand_int(3) == 0)
            {
                cave[xval][yval].ftyp = 0x39;
            }

            break;
    }
}

/*
 * Type 4 -- Large room with inner features
 *
 * Possible sub-types:
 *	1 - Just an inner room with one door
 *	2 - An inner room within an inner room
 *	3 - An inner room with pillar(s)
 *	4 - Inner room has a maze
 *	5 - A set of four inner rooms
 */
void Dungeon::BuildLargeRoom(const int &yval,const int &xval)
{
    int        y, x, y1, x1;
    int                 y2, x2, tmp;

    bool		light;

    Cave *c_ptr;



    /* Choose lite or dark */
    light = (dun_level <= randint(25));


    /* Large room */
    y1 = yval - 4;
    y2 = yval + 4;
    x1 = xval - 11;
    x2 = xval + 11;


    /* Place a full floor under the room */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        for (x = x1 - 1; x <= x2 + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
            if (light) c_ptr->fdat |= CAVE_GLOW;
        }
    }

    /* Outer Walls */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        cave[x1-1][y].ftyp = 0x3A;
        cave[x2+1][y].ftyp = 0x3A;
    }
    for (x = x1 - 1; x <= x2 + 1; x++)
    {
        cave[x][y1-1].ftyp = 0x3A;
        cave[x][y2+1].ftyp = 0x3A;
    }


    /* The inner room */
    y1 = y1 + 2;
    y2 = y2 - 2;
    x1 = x1 + 2;
    x2 = x2 - 2;

    /* The inner walls */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        cave[x1-1][y].ftyp = 0x39;
        cave[x2+1][y].ftyp = 0x39;
    }
    for (x = x1 - 1; x <= x2 + 1; x++)
    {
        cave[x][y1-1].ftyp = 0x39;
        cave[x][y2+1].ftyp = 0x39;
    }


    /* Inner room variations */
    switch (randint(5))
    {

        /* Just an inner room with a monster */
        case 1:

            /* Place a secret door */
            switch (randint(4))
            {
                case 1: cave[xval][y1 - 1].place_secret_door(); break;
                case 2: cave[xval][y2 + 1].place_secret_door(); break;
                case 3: cave[x1 - 1][yval].place_secret_door(); break;
                case 4: cave[x2 + 1][yval].place_secret_door(); break;
            }

            /* Place a monster in the room */
            vault_monsters(yval, xval, 1);

            break;


        /* Treasure Vault (with a door) */
        case 2:

            /* Place a secret door */
            switch (randint(4))
            {
                case 1: cave[xval][y1 - 1].place_secret_door(); break;
                case 2: cave[xval][y2 + 1].place_secret_door(); break;
                case 3: cave[x1 - 1][yval].place_secret_door(); break;
                case 4: cave[x2 + 1][yval].place_secret_door(); break;
            }

            /* Place another inner room */
            for (y = yval - 1; y <= yval + 1; y++)
            {
                for (x = xval -  1; x <= xval + 1; x++)
                {
                    if ((x == xval) && (y == yval)) continue;
                    cave[x][y].ftyp = 0x39;
                }
            }

            /* Place a locked door on the inner room */
            switch (randint(4))
            {
                case 1: cave[xval][yval - 1].place_locked_door(); break;
                case 2: cave[xval][yval + 1].place_locked_door(); break;
                case 3: cave[xval - 1][yval].place_locked_door(); break;
                case 4: cave[xval + 1][yval].place_locked_door(); break;
            }

            /* Monsters to guard the "treasure" */
            vault_monsters(yval, xval, randint(3) + 2);

            /* Object (80%) */
            if (rand_int(100) < 80)
            {
                cave[xval][yval].place_object( FALSE, FALSE);
            }

            /* Stairs (20%) */
            else
            {
                cave[xval][yval].place_random_stairs();
            }

            /* Traps to protect the treasure */
            vault_traps(yval, xval, 4, 10, 2 + randint(3));

            break;


        /* Inner pillar(s). */
        case 3:

            /* Place a secret door */
            switch (randint(4))
            {
                case 1: cave[xval][y1 - 1].place_secret_door(); break;
                case 2: cave[xval][y2 + 1].place_secret_door(); break;
                case 3: cave[x1 - 1][yval].place_secret_door(); break;
                case 4: cave[x2 + 1][yval].place_secret_door(); break;
            }

            /* Large Inner Pillar */
            for (y = yval - 1; y <= yval + 1; y++)
            {
                for (x = xval - 1; x <= xval + 1; x++)
                {
                    cave[x][y].ftyp = 0x39;
                }
            }

            /* Occasionally, two more Large Inner Pillars */
            if (rand_int(2) == 0)
            {
                tmp = randint(2);
                for (y = yval - 1; y <= yval + 1; y++)
                {
                    for (x = xval - 5 - tmp; x <= xval - 3 - tmp; x++)
                    {
                        cave[x][y].ftyp = 0x39;
                    }
                    for (x = xval + 3 + tmp; x <= xval + 5 + tmp; x++)
                    {
                        cave[x][y].ftyp = 0x39;
                    }
                }
            }

            /* Occasionally, some Inner rooms */
            if (rand_int(3) == 0)
            {
                /* Long horizontal walls */
                for (x = xval - 5; x <= xval + 5; x++)
                {
                    cave[x][yval-1].ftyp = 0x39;
                    cave[x][yval+1].ftyp = 0x39;
                }

                /* Close off the left/right edges */
                cave[xval-5][yval].ftyp = 0x39;
                cave[xval+5][yval].ftyp = 0x39;

                /* Secret doors (random top/bottom) */
                cave[xval - 3][yval - 3 + (randint(2) * 2)].place_secret_door();
                cave[xval + 3][yval - 3 + (randint(2) * 2)].place_secret_door();

                /* Monsters */
                vault_monsters(yval, xval - 2, randint(2));
                vault_monsters(yval, xval + 2, randint(2));

                /* Objects */
                if (rand_int(3) == 0) cave[xval - 2][yval].place_object(FALSE, FALSE);
                if (rand_int(3) == 0) cave[xval + 2][yval].place_object(FALSE, FALSE);
            }

            break;


        /* Maze inside. */
        case 4:

            /* Place a secret door */
            switch (randint(4))
            {
                case 1: cave[xval][y1 - 1].place_secret_door(); break;
                case 2: cave[xval][y2 + 1].place_secret_door(); break;
                case 3: cave[x1 - 1][yval].place_secret_door(); break;
                case 4: cave[x2 + 1][yval].place_secret_door(); break;
            }

            /* Maze (really a checkerboard) */
            for (y = y1; y <= y2; y++)
            {
                for (x = x1; x <= x2; x++)
                {
                    if (0x1 & (x + y))
                    {
                        cave[x][y].ftyp = 0x39;
                    }
                }
            }

            /* Monsters just love mazes. */
            vault_monsters(yval, xval - 5, randint(3));
            vault_monsters(yval, xval + 5, randint(3));

            /* Traps make them entertaining. */
            vault_traps(yval, xval - 3, 2, 8, randint(3));
            vault_traps(yval, xval + 3, 2, 8, randint(3));

            /* Mazes should have some treasure too. */
            vault_objects(yval, xval, 3);

            break;


        /* Four small rooms. */
        case 5:

            /* Inner "cross" */
            for (y = y1; y <= y2; y++)
            {
                cave[xval][y].ftyp = 0x39;
            }
            for (x = x1; x <= x2; x++)
            {
                cave[x][yval].ftyp = 0x39;
            }

            /* Doors into the rooms */
            if (rand_int(100) < 50)
            {
                int i = randint(10);
                cave[xval - i][y1 - 1].place_secret_door();
                cave[xval + i][y1 - 1].place_secret_door();
                cave[xval - i][y2 + 1].place_secret_door();
                cave[xval + i][y2 + 1].place_secret_door();
            }
            else
            {
                int i = randint(3);
                cave[x1 - 1][yval + i].place_secret_door();
                cave[x1 - 1][yval - i].place_secret_door();
                cave[x2 + 1][yval + i].place_secret_door();
                cave[x2 + 1][yval - i].place_secret_door();
            }

            /* Treasure, centered at the center of the cross */
            vault_objects(yval, xval, 2 + randint(2));

            /* Gotta have some monsters. */
            vault_monsters(yval + 1, xval - 4, randint(4));
            vault_monsters(yval + 1, xval + 4, randint(4));
            vault_monsters(yval - 1, xval - 4, randint(4));
            vault_monsters(yval - 1, xval + 4, randint(4));

            break;
    }
}

