/* File: generate.c */

/* Purpose: Dungeon generation */

/*
 * Copyright (c) 1989 James E. Wilson, Robert A. Koeneke
 *
 * This software may be copied and distributed for educational, research, and
 * not for profit purposes provided that this copyright and statement are
 * included in all such copies.
 */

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
 * Generates a random dungeon level			-RAK-	
 *
 * Hack -- regenerate any "overflow" levels
 *
 * Hack -- allow auto-scumming via a gameplay option.
 */
int Dungeon::Dungeon()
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
            cur_hgt = MAX_HGT;
            cur_wid = MAX_WID;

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

	return 1;
}

