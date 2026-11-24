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
 * The following functions are used to determine if the given monster
 * is appropriate for inclusion in a monster nest or monster pit or
 * the given type.
 *
 * None of the pits/nests are allowed to include "unique" monsters,
 * or monsters which can "multiply".
 *
 * Some of the pits/nests are asked to avoid monsters which can blink
 * away or which are invisible.  This is probably a hack.
 *
 * The old method made direct use of monster "names", which is bad.
 *
 * Note the use of Angband 2.7.9 monster race pictures in various places.
 */


/*
 * Type 5 -- Monster nests
 *
 * A monster nest is a "big" room, with an "inner" room, containing
 * a "collection" of monsters of a given type strewn about the room.
 *
 * Hack -- we only pick 16 base monster types for efficiency, since
 * the "get_mon_num()" function is still (very) slow.  XXX XXX XXX
 *
 * A "better" method would be to create a "secondary" monster/object
 * allocation array, into which specialized "allocator" information
 * could be placed before calling the allocator.  XXX XXX XXX  This
 * secondary array could be constructed by the "get_mon_num()" code.
 *
 * Actually, splitting the "unique" monsters out of the "normal"
 * monsters would probably also speed the function a lot.
 *
 * Currently, a monster nest is one of
 *   a nest of "jelly" monsters   (Dungeon level 5 and deeper)
 *   a nest of "animal" monsters  (Dungeon level 30 and deeper)
 *   a nest of "undead" monsters  (Dungeon level 50 and deeper)
 *
 * Note that the "get_mon_num()" function may fail, in which case
 * the nest will be empty and will not effect the level rating.
 */
void Dungeon::BuildNests(const int &yval, const int &xval)
{
    int			y, x, y1, x1, y2, x2;

    int			tmp, i, what[16];

    bool		empty = FALSE;

    Cave		*c_ptr;


    /* Large room */
    y1 = yval - 4;
    y2 = yval + 4;
    x1 = xval - 11;
    x2 = xval + 11;


    /* Place the floor area */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        for (x = x1 - 1; x <= x2 + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
        }
    }

    /* Place the outer walls */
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


    /* Advance to the center room */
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


    /* Place a secret door */
    switch (randint(4))
    {
        case 1: cave[xval][y1 - 1].place_secret_door(); break;
        case 2: cave[xval][y2 + 1].place_secret_door(); break;
        case 3: cave[x1 - 1][yval].place_secret_door(); break;
        case 4: cave[x2 + 1][yval].place_secret_door(); break;
    }



    /* Hack -- Choose a nest type */
    tmp = randint(dun_level);



    /* Increase depth allowance */
    monster_level = dun_level + 10;

    /* Pick some monster types */
    for (i = 0; i < 16; i++)
    {
        /* Get (and save) a monster type */
        what[i] = 0; //get_mon_num(monster_level);

        /* Notice failure */
        if (!what[i]) empty = TRUE;
    }

    /* Restore depth allowance */
    monster_level = dun_level;


    /* Remove restriction */
    //get_mon_num_hook = NULL;


    /* Oops */
    if (empty) return;


    /* Increase the level rating */
    rating += 10;

    /* Place some monsters */
    for (y = yval - 2; y <= yval + 2; y++)
    {
        for (x = xval - 9; x <= xval + 9; x++)
        {
            int r_idx = what[rand_int(16)];

            /* Place that "random" monster (no groups) */
            cave[x][y].place_monster_aux(r_idx, FALSE, FALSE);
        }
    }
}



/*
 * Type 6 -- Monster pits
 *
 * A monster pit is a "big" room, with an "inner" room, containing
 * a "collection" of monsters of a given type organized in the room.
 *
 * Monster types in the pit
 *   orc pit	(Dungeon Level 5 and deeper)
 *   troll pit	(Dungeon Level 20 and deeper)
 *   giant pit	(Dungeon Level 40 and deeper)
 *   dragon pit	(Dungeon Level 60 and deeper)
 *   demon pit	(Dungeon Level 80 and deeper)
 *
 * The inside room in a monster pit appears as shown below, where the
 * actual monsters in each location depend on the type of the pit
 *
 *   #####################
 *   #0000000000000000000#
 *   #0112233455543322110#
 *   #0112233467643322110#
 *   #0112233455543322110#
 *   #0000000000000000000#
 *   #####################
 *
 * Note that it is now possible to "genericize" the monster pit creation
 * function, by requesting 16 "appropriate" monsters, bubble sorting them
 * by level, and then using a subset of those 16 monsters for the 8 types
 * of monster in the room, say, the middle entries, or the even entries.
 *
 * Hack -- all of the "dragons" in a "dragon" pit must be the same "color",
 * which is handled by requiring a specific "breath" attack for all of the
 * dragons.  This may include "multi-hued" breath.
 *
 * Currently, we are using every other entry.  Note that "wyrms" may be
 * present in many of the dragon pits, if they have the proper breath.
 *
 * Note that the "get_mon_num()" function may fail, in which case
 * the pit will be empty and will not effect the level rating.
 */
void Dungeon::BuildPits(const int &yval,const int &xval)
{
    int			tmp, what[16];

    int			i, j, y, x, y1, x1, y2, x2;

    bool		empty = FALSE;

    Cave		*c_ptr;


    /* Large room */
    y1 = yval - 4;
    y2 = yval + 4;
    x1 = xval - 11;
    x2 = xval + 11;


    /* Place the floor area */
    for (y = y1 - 1; y <= y2 + 1; y++)
    {
        for (x = x1 - 1; x <= x2 + 1; x++)
        {
            c_ptr = &cave[x][y];
            c_ptr->ftyp = 0x01;
            c_ptr->fdat |= CAVE_ROOM;
        }
    }

    /* Place the outer walls */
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


    /* Advance to the center room */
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


    /* Place a secret door */
    switch (randint(4))
    {
        case 1: cave[xval][y1 - 1].place_secret_door(); break;
        case 2: cave[xval][y2 + 1].place_secret_door(); break;
        case 3: cave[x1 - 1][yval].place_secret_door(); break;
        case 4: cave[x2 + 1][yval].place_secret_door(); break;
    }


    /* Choose a pit type */
    tmp = randint(dun_level);

    /* Orc pit */
    if (tmp < 20)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Orc Pit");

#if 0
        what[0] = vault_aux("Snaga");
        what[1] = vault_aux("Cave orc");
        what[2] = vault_aux("Hill orc");
        what[3] = vault_aux("Black orc");
        what[4] = vault_aux("Uruk");
        what[5] = what[4];
        what[6] = what[4];
        what[7] = vault_aux("Orc captain");
#endif

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_orc;
    }

    /* Troll pit */
    else if (tmp < 40)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Troll Pit");

#if 0
        what[0] = vault_aux("Forest troll");
        what[1] = vault_aux("Stone troll");
        what[2] = vault_aux("Ice troll");
        what[3] = vault_aux("Cave troll");
        what[4] = vault_aux("Water troll");
        what[5] = vault_aux("Olog");
        what[6] = what[5];
        what[7] = vault_aux("Ettin");
#endif

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_troll;
    }

    /* Giant pit */
    else if (tmp < 60)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Giant Pit");

#if 0
        what[0] = vault_aux("Hill giant");
        what[1] = vault_aux("Frost giant");
        what[2] = vault_aux("Fire giant");
        what[3] = vault_aux("Stone giant");
        what[4] = vault_aux("Cloud giant");
        what[5] = vault_aux("Storm giant");
        what[6] = vault_aux("Lesser titan");
        what[7] = what[6];
#endif

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_giant;
    }

    /* Dragon pit (blue/elec) */
    else if (tmp < 63)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Dragon Pit (blue/elec)");

#if 0
        what[0] = vault_aux("Young blue dragon");
        what[1] = what[0];
        what[2] = what[0];
        what[3] = vault_aux("Mature blue dragon");
        what[4] = what[3];
        what[5] = what[3];
        what[6] = vault_aux("Ancient blue dragon");
        what[7] = what[6];
#endif

        /* Restrict dragon breath type */
        //vault_aux_dragon_mask4 = RF4_BR_ELEC;

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_dragon;
    }

    /* Dragon pit (white/cold) */
    else if (tmp < 66)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Dragon Pit (white/cold)");

#if 0
        what[0] = vault_aux("Young white dragon");
        what[1] = what[0];
        what[2] = what[0];
        what[3] = vault_aux("Mature white dragon");
        what[4] = what[3];
        what[5] = what[3];
        what[6] = vault_aux("Ancient white dragon");
        what[7] = what[6];
#endif

        /* Restrict dragon breath type */
        //vault_aux_dragon_mask4 = RF4_BR_COLD;

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_dragon;
    }

    /* Dragon pit (green/poison) */
    else if (tmp < 69)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Dragon Pit (green/poison)");

#if 0
        what[0] = vault_aux("Young green dragon");
        what[1] = what[0];
        what[2] = what[0];
        what[3] = vault_aux("Mature green dragon");
        what[4] = what[3];
        what[5] = what[3];
        what[6] = vault_aux("Ancient green dragon");
        what[7] = what[6];
#endif

        /* Restrict dragon breath type */
        //vault_aux_dragon_mask4 = RF4_BR_POIS;

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_dragon;
    }

    /* Dragon pit (black/acid) */
    else if (tmp < 72)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Dragon Pit (black/acid)");

#if 0
        what[0] = vault_aux("Young black dragon");
        what[1] = what[0];
        what[2] = what[0];
        what[3] = vault_aux("Mature black dragon");
        what[4] = what[3];
        what[5] = what[3];
        what[6] = vault_aux("Ancient black dragon");
        what[7] = what[6];
#endif

        /* Restrict dragon breath type */
        //vault_aux_dragon_mask4 = RF4_BR_ACID;

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_dragon;
    }

    /* Dragon pit (red/fire) */
    else if (tmp < 75)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Dragon Pit (red/fire)");

#if 0
        what[0] = vault_aux("Young red dragon");
        what[1] = what[0];
        what[2] = what[0];
        what[3] = vault_aux("Mature red dragon");
        what[4] = what[3];
        what[5] = what[3];
        what[6] = vault_aux("Ancient red dragon");
        what[7] = what[6];
#endif

        /* Restrict dragon breath type */
        //vault_aux_dragon_mask4 = RF4_BR_FIRE;

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_dragon;
    }

    /* Dragon pit (multi-hued/multi) */
    else if (tmp < 80)
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Dragon Pit (multi-hued/multi)");

#if 0
        what[0] = vault_aux("Young multi-hued dragon");
        what[1] = what[0];
        what[2] = what[0];
        what[3] = vault_aux("Mature multi-hued dragon");
        what[4] = what[3];
        what[5] = what[3];
        what[6] = vault_aux("Ancient multi-hued dragon");
        what[7] = what[6];
#endif

        /* Restrict dragon breath type */
        //vault_aux_dragon_mask4 = (RF4_BR_ACID | RF4_BR_ELEC |
        //                          RF4_BR_FIRE | RF4_BR_COLD | RF4_BR_POIS);

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_dragon;
    }

    /* Demon pit */
    else
    {
        /* Message */
        if (cheat_room) AfxMessageBox("Demon Pit");

#if 0
        what[0] = vault_aux("Vrock");
        what[1] = vault_aux("Hezrou");
        what[2] = vault_aux("Glabrezu");
        what[3] = vault_aux("Nalfeshnee");
        what[4] = vault_aux("Marilith");
        what[5] = what[4];
        what[6] = vault_aux("Lesser Balrog");
        what[7] = what[6];
#endif

        /* Restrict monster selection */
        //get_mon_num_hook = vault_aux_demon;
    }


    /* Increase monster depth */
    monster_level = dun_level + 10;

    /* Pick some monster types */
    for (i = 0; i < 16; i++)
    {
        /* Get (and save) a monster type */
        what[i] = 0; //get_mon_num(monster_level);

        /* Notice failure */
        if (!what[i]) empty = TRUE;
    }

    /* Restore depth allowance */
    monster_level = dun_level;


    /* Remove restriction */
    //get_mon_num_hook = NULL;


    /* Oops */
    if (empty) return;


    /* XXX XXX XXX */
    /* Sort the entries */
    for (i = 0; i < 16 - 1; i++)
    {
        /* Sort the entries */
        for (j = 0; j < 16 - 1; j++)
        {
            int i1 = j;
            int i2 = j + 1;

            int p1 = 0;//r_info[what[i1]].level;
            int p2 = 0;//r_info[what[i2]].level;

            /* Bubble */
            if (p1 > p2)
            {
                int tmp = what[i1];
                what[i1] = what[i2];
                what[i2] = tmp;
            }
        }
    }


    /* Select the entries */
    for (i = 0; i < 8; i++)
    {
        /* Every other entry */
        what[i] = what[i * 2];

        /* Message */
        if (cheat_room) AfxMessageBox( ""/*r_name + r_info[what[i]].name*/);
    }


    /* Increase the level rating */
    rating += 10;

    /* Top and bottom rows */
    for (x = xval - 9; x <= xval + 9; x++)
    {
        cave[x][yval - 2].place_monster_aux(what[0], FALSE, FALSE);
        cave[x][yval + 2].place_monster_aux(what[0], FALSE, FALSE);
    }

    /* Middle columns */
    for (y = yval - 1; y <= yval + 1; y++)
    {
        cave[xval - 9][y].place_monster_aux(what[0], FALSE, FALSE);
        cave[xval + 9][y].place_monster_aux(what[0], FALSE, FALSE);

        cave[xval - 8][y].place_monster_aux(what[1], FALSE, FALSE);
        cave[xval + 8][y].place_monster_aux(what[1], FALSE, FALSE);

        cave[xval - 7][y].place_monster_aux(what[1], FALSE, FALSE);
        cave[xval + 7][y].place_monster_aux(what[1], FALSE, FALSE);

        cave[xval - 6][y].place_monster_aux(what[2], FALSE, FALSE);
        cave[xval + 6][y].place_monster_aux(what[2], FALSE, FALSE);

        cave[xval - 5][y].place_monster_aux(what[2], FALSE, FALSE);
        cave[xval + 5][y].place_monster_aux(what[2], FALSE, FALSE);

        cave[xval - 4][y].place_monster_aux(what[3], FALSE, FALSE);
        cave[xval + 4][y].place_monster_aux(what[3], FALSE, FALSE);

        cave[xval - 3][y].place_monster_aux(what[3], FALSE, FALSE);
        cave[xval + 3][y].place_monster_aux(what[3], FALSE, FALSE);

        cave[xval - 2][y].place_monster_aux(what[4], FALSE, FALSE);
        cave[xval + 2][y].place_monster_aux(what[4], FALSE, FALSE);
    }

    /* Above/Below the center monster */
    for (x = xval - 1; x <= xval + 1; x++)
    {
        cave[x][yval + 1].place_monster_aux(what[5], FALSE, FALSE);
        cave[x][yval - 1].place_monster_aux(what[5], FALSE, FALSE);
    }

    /* Next to the center monster */
    cave[xval + 1][yval].place_monster_aux(what[6], FALSE, FALSE);
    cave[xval - 1][yval].place_monster_aux(what[6], FALSE, FALSE);

    /* Center monster */
    cave[xval][yval].place_monster_aux(what[7], FALSE, FALSE);
}



/*
 * Hack -- fill in "vault" rooms
 */
void Dungeon::build_vault(int yval, int xval, int ymax, int xmax, char *data)
{
    int dx, dy, x, y;

    char *t;

    Cave *c_ptr;


    /* Place dungeon features and objects */
    for (t = data, dy = 0; dy < ymax; dy++)
    {
        for (dx = 0; dx < xmax; dx++, t++)
        {
            /* Extract the location */
            x = xval - (xmax / 2) + dx;
            y = yval - (ymax / 2) + dy;

            /* Hack -- skip "non-grids" */
            if (*t == ' ') continue;

            /* Access the grid */
            c_ptr = &cave[x][y];

            /* Lay down a floor */
            c_ptr->ftyp = 0x01;

            /* Part of a vault */
            c_ptr->fdat |= (CAVE_ROOM | CAVE_ICKY);

            /* Analyze the grid */
            switch (*t)
            {
                /* Granite wall (outer) */
                case '%':
                    c_ptr->ftyp = 0x3A;
                    break;

                /* Granite wall (inner) */
                case '#':
                    c_ptr->ftyp = 0x39;
                    break;

                /* Permanent wall (inner) */
                case 'X':
                    c_ptr->ftyp = 0x3D;
                    break;

                /* Treasure/trap */
                case '*':
                    if (rand_int(100) < 75)
                    {
                        cave[x][y].place_object(FALSE, FALSE);
                    }
                    else
                    {
                        cave[x][y].place_trap();
                    }
                    break;

                /* Secret doors */
                case '+':
                    cave[x][y].place_secret_door();
                    break;

                /* Trap */
                case '^':
                    cave[x][y].place_trap();
                    break;
            }
        }
    }


    /* Place dungeon monsters and objects */
    for (t = data, dy = 0; dy < ymax; dy++)
    {
        for (dx = 0; dx < xmax; dx++, t++)
        {
            /* Extract the grid */
            x = xval - (xmax/2) + dx;
            y = yval - (ymax/2) + dy;

            /* Hack -- skip "non-grids" */
            if (*t == ' ') continue;

            /* Analyze the symbol */
            switch (*t)
            {
                /* Monster */
                case '&':
                    monster_level = dun_level + 5;
                    cave[x][y].place_monster(TRUE, TRUE);
                    monster_level = dun_level;
                    break;

                /* Meaner monster */
                case '@':
                    monster_level = dun_level + 11;
                    cave[x][y].place_monster(TRUE, TRUE);
                    monster_level = dun_level;
                    break;

                /* Meaner monster, plus treasure */
                case '9':
                    monster_level = dun_level + 9;
                    cave[x][y].place_monster(TRUE, TRUE);
                    monster_level = dun_level;
                    object_level = dun_level + 7;
                    cave[x][y].place_object(TRUE, FALSE);
                    object_level = dun_level;
                    break;

                /* Nasty monster and treasure */
                case '8':
                    monster_level = dun_level + 40;
                    cave[x][y].place_monster(TRUE, TRUE);
                    monster_level = dun_level;
                    object_level = dun_level + 20;
                    cave[x][y].place_object(TRUE, TRUE);
                    object_level = dun_level;
                    break;

                /* Monster and/or object */
                case ',':
                    if (rand_int(100) < 50)
                    {
                        monster_level = dun_level + 3;
                        cave[x][y].place_monster(TRUE, TRUE);
                        monster_level = dun_level;
                    }
                    if (rand_int(100) < 50)
                    {
                        object_level = dun_level + 7;
                        cave[x][y].place_object(FALSE, FALSE);
                        object_level = dun_level;
                    }
                    break;
            }
        }
    }
}



