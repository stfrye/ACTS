// data_file.cpp: implementation of the data_file class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "data_file.h"
#include "dbmsl.h"
#include "msldata.h"
#include "sv2.h"
#include <math.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

data_file::data_file()
{

}

data_file::~data_file()
{

}

short data_file::load_seeker_parameters(FILE *infile, char *sim_name, DATA_T *pData)
{
/*****************************************************************************
 *                        FAAC PROPRIETARY SOFTWARE
 *
 *----------------------------------------------------------------------------
 * FUNCTION NAME:
 *   INT_16_T load_seeker_parameters(FILE *infile, char *sim_name, DATA_T *pData)
 *
 * PURPOSE:
 *   Generic function to load SimBuilder data parameters for the seeker section.
 *
 * NOTES:
 *   None.
 *
 * ORIGINATING AUTHOR:
 *   Dan Manders
 *   FAAC Incorporated
 *   1229 Oak Valley Drive
 *   Ann Arbor, MI 48108
 *
 * REVISION INFORMATION:
 *   14-Aug-98 DSM
 *   Created original version.
 *
 **********************************************************************/

    CHAR_T      search_str[MAXLINE];
    INT_16_T    i;

    char * SeekerEnableName [ MAX_NUM_SEEKER_PHASES ] = {
    "seeker.phase_1_enabled",
    "seeker.phase_2_enabled",
    "seeker.phase_3_enabled",
    "seeker.phase_4_enabled",
    "seeker.phase_5_enabled" };

    char * SeekerTransitionName [ MAX_NUM_SEEKER_PHASES ] = {
    "seeker.phase_1_transition_name",
    "seeker.phase_2_transition_name",
    "seeker.phase_3_transition_name",
    "seeker.phase_4_transition_name",
    "seeker.phase_5_transition_name" };

    char * SeekerTransitionValue [ MAX_NUM_SEEKER_PHASES ] = {
    "seeker.phase_1_transition_value",
    "seeker.phase_2_transition_value",
    "seeker.phase_3_transition_value",
    "seeker.phase_4_transition_value",
    "seeker.phase_5_transition_value" };

    char * SeekerPhaseName [ MAX_NUM_SEEKER_PHASES ] = {
    "seeker_phase_1.",
    "seeker_phase_2.",
    "seeker_phase_3.",
    "seeker_phase_4.",
    "seeker_phase_5." };

    /* Read launch_gimbal_type from file. */
    strcpy(search_str, "launch_gimbal_type");
    if (GetInteger(TRUE, infile, sim_name, search_str, &pData->seeker.launch_gimbal_type)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read launch_gimbal_solid_angle from file. */
    strcpy(search_str, "launch_gimbal_solid_angle");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.launch_gimbal_solid_angle)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read launch_gimbal_az_angle from file. */
    strcpy(search_str, "launch_gimbal_az_angle");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.launch_gimbal_az_angle)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read launch_gimbal_el_angle from file. */
    strcpy(search_str, "launch_gimbal_el_angle");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.launch_gimbal_el_angle)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Calculate the cosine of this angle for limit testing. */
    pData->seeker.cos_launch_gimbal_solid_angle =
        (FLOAT_32_T) cos(pData->seeker.launch_gimbal_solid_angle*DEGRAD);

    /* Convert input angles from degrees to radians. */
    pData->seeker.launch_gimbal_az_angle *= DEGRAD;
    pData->seeker.launch_gimbal_el_angle *= DEGRAD;

    /* Read max_gimbal_type from file. */
    strcpy(search_str, "max_gimbal_type");
    if (GetInteger(TRUE, infile, sim_name, search_str, &pData->seeker.max_gimbal_type)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read max_gimbal_solid_angle from file. */
    strcpy(search_str, "max_gimbal_solid_angle");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.max_gimbal_solid_angle)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read max_gimbal_az_angle from file. */
    strcpy(search_str, "max_gimbal_az_angle");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.max_gimbal_az_angle)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read max_gimbal_el_angle from file. */
    strcpy(search_str, "max_gimbal_el_angle");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.max_gimbal_el_angle)) {
        printf("%s not found in file.\n", search_str);
    }

/* Inflight gimbal check always does conical, fix this later.*/
/*!!DSM        if (pData->seeker.max_gimbal_type == 1) {*/

    /* Conical max gimbal angle limit selected.              */
    /* Calculate the cosine of this angle for limit testing. */
    pData->seeker.cos_max_gimbal_solid_angle =
        (FLOAT_32_T) cos(pData->seeker.max_gimbal_solid_angle*DEGRAD);

/*!!DSM            } else {*/

    pData->seeker.max_gimbal_az_angle *= DEGRAD;
    pData->seeker.max_gimbal_el_angle *= DEGRAD;

/*!!DSM        }*/

    /* Read max_los_rate_type from file. */
    strcpy(search_str, "max_los_rate_type");
    if (GetInteger(TRUE, infile, sim_name, search_str, &pData->seeker.max_los_rate_type)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read max_los_rate_total from file. */
    strcpy(search_str, "max_los_rate_total");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.max_los_rate_total)) {
        printf("%s not found in file.\n", search_str);
    } else {
        pData->seeker.max_los_rate_total *= DEGRAD;
    }

    /* Read max_los_rate_az from file. */
    strcpy(search_str, "max_los_rate_az");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.max_los_rate_az)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read max_los_rate_el from file. */
    strcpy(search_str, "max_los_rate_el");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.max_los_rate_el)) {
        printf("%s not found in file.\n", search_str);
    }

    /* Read seeker_fov from file. */
    strcpy(search_str, "seeker_fov");
    if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.fov)) {
        printf("%s not found in file.\n", search_str);
    }

    for ( i=0 ; i<MAX_NUM_SEEKER_PHASES ; i++ ) {

        /* Read seeker.phase_#_enabled flag. */
        strcpy(search_str, SeekerEnableName[i]);
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->seeker.phase[i].enabled = FALSE;
        }

        /* Only read rest of this phases' parameters if this phase is enabled. */
        if (pData->seeker.phase[i].enabled) {

            char buffer[80];

            /* Read seeker.phase_#_transition_name from file. */
            strcpy(search_str, SeekerTransitionName[i]);
            if (GetString(TRUE, infile, sim_name, search_str, buffer)) {
                printf("%s not found in file.\n", search_str);
            }
            pData->seeker.phase[i].transition_type = findToken(buffer, PhaseTransitionNames, NUMBER_PHASE_TRANSITION_NAMES);

            /* Read seeker.phase_#_transition_value from file. */
            strcpy(search_str, SeekerTransitionValue[i]);
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].transition_value)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.seeker_type from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "seeker_type");
            if (GetInteger(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].seeker_type)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.ir_selection_type from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "ir_selection_type");
            if (GetInteger(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].ir_selection_type)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.ir_signal_strength from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "ir_signal_strength");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].ir_signal_strength)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.ir_tracking_range from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "ir_tracking_range");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].ir_tracking_range)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.flare_effects_flag. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "flare_effects_flag");
            if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].ir_flare_effects)) {
                printf("%s not found in file, using default of FALSE.\n",
                    search_str);
                pData->seeker.phase[i].ir_flare_effects = FALSE;
            }

            /* Read seeker_phase_#.sunblinding_flag. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "sunblinding_flag");
            if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].ir_sunblinding)) {
                printf("%s not found in file, using default of FALSE.\n",
                    search_str);
                pData->seeker.phase[i].ir_sunblinding = FALSE;
            }

            /* Read seeker_phase_#.ir_jamming_flag. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "ir_jamming_flag");
            if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].ir_jamming)) {
                printf("%s not found in file, using default of FALSE.\n",
                    search_str);
                pData->seeker.phase[i].ir_jamming = FALSE;
            }

            /* Read seeker_phase_#.rf_selection_type from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "rf_selection_type");
            if (GetInteger(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].rf_selection_type)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.rf_signal_strength from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "rf_signal_strength");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].rf_signal_strength)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.rf_tracking_range from file. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "rf_tracking_range");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].rf_tracking_range)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read seeker_phase_#.clutter_effects_flag. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "clutter_effects_flag");
            if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].rf_clutter_effects)) {
                printf("%s not found in file, using default of FALSE.\n",
                    search_str);
                pData->seeker.phase[i].rf_clutter_effects = FALSE;
            }

            /* Read seeker_phase_#.illumination_loss_flag. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "illumination_loss_flag");
            if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].rf_illumination)) {
                printf("%s not found in file, using default of FALSE.\n",
                    search_str);
                pData->seeker.phase[i].rf_illumination = FALSE;
            }

            /* Read seeker_phase_#.ecm_flag. */
            strcpy(search_str, SeekerPhaseName[i] );
            strcat(search_str, "ecm_flag");
            if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->seeker.phase[i].rf_ecm)) {
                printf("%s not found in file, using default of FALSE.\n",
                    search_str);
                pData->seeker.phase[i].rf_ecm = FALSE;
            }
        }
    }

    return SB_SUCCESS;
}


short data_file::GetInteger(BOOLEAN_T do_rewind, FILE *infile, CHAR_T *wpn_name, CHAR_T *string, INT_32_T *return_value)
{
    char  * p, * q;
    char    line[MAXLINE];
    char  * return_string;

    if (do_rewind) {

        rewind(infile);

        /* Find section of data file for this sim name. */
        while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
            /* strtok places a NULL terminator in front of the */
            /* token, if found.                                */
            p = strtok(line, "=");
            if (p) {

                /* A second call to strtok using a NULL
                as the first parameter returns a pointer
                to the character following the token  */
                p = strtok(NULL, "=");

                /* Remove '\n' from end of string if present. */
                q = NULL;
                if (p) q = strtok(p, "\n");

                if (q) {
                    if (!strcmp(q, wpn_name))
                        break;
                } else if (p) {
                    if (!strcmp(p, wpn_name))
                        break;
                }
            }
        }

        /* Issue an error message and return, if error occured. */
        if (return_string == NULL) {
            printf(" Missile_ID=%s, was not found in data file\n",
                wpn_name );
            return SB_GENERIC_ERROR;
        }
    }

    /* Locate 'string' in the data file. */
    while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
        /* strtok places a NULL terminator in front of the */
        /* token, if found.                                */
        p = strtok(line, "=");
        if (p) {
            if (!strcmp(string, p))
                break;
        }
    }

    /* Issue an error message and return, if error occured. */
    if (return_string == NULL) {
        printf(" End of file reached before %s found.\n", string );
        return SB_GENERIC_ERROR;
    }

    /* A second call to strtok using a NULL
    as the first parameter returns a pointer
    to the character following the token  */
    p = strtok(NULL, "=");

    if (p) {
        sscanf(p, "%d", return_value);
    } else {
        return SB_GENERIC_ERROR;
    }

    return SB_SUCCESS;

}

short data_file::GetFloat(BOOLEAN_T do_rewind, FILE *infile, CHAR_T *wpn_name, CHAR_T *string, FLOAT_32_T *return_value)
{
    char  * p, * q;
    char    line[MAXLINE];
    char  * return_string;

    if (do_rewind) {

        rewind(infile);

        /* Find section of data file for this sim name. */
        while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
            /* strtok places a NULL terminator in front of the */
            /* token, if found.                                */
            p = strtok(line, "=");
            if (p) {

                /* A second call to strtok using a NULL
                as the first parameter returns a pointer
                to the character following the token  */
                p = strtok(NULL, "=");

                /* Remove '\n' from end of string if present. */
                q = NULL;
                if (p) q = strtok(p, "\n");

                if (q) {
                    if (!strcmp(q, wpn_name))
                        break;
                } else if (p) {
                    if (!strcmp(p, wpn_name))
                        break;
                }
            }
        }

        /* Issue an error message and return, if error occured. */
        if (return_string == NULL) {
            printf(" Missile_ID=%s, was not found in data file\n",
                    wpn_name );
            return SB_GENERIC_ERROR;
        }
    }

    /* Locate 'string' in the data file. */
    while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
        /* strtok places a NULL terminator in front of the */
        /* token, if found.                                */
        p = strtok(line, "=");
        if (p) {
            if (!strcmp(string, p))
                break;
        }
    }

    /* Issue an error message and return, if error occured. */
    if (return_string == NULL) {
        printf(" End of file reached before %s found.\n", string );
        return SB_GENERIC_ERROR;
    }

    /* A second call to strtok using a NULL
    as the first parameter returns a pointer
    to the character following the token  */
    p = strtok(NULL, "=");

    if (p) {
        sscanf(p, "%f", return_value);
    } else {
        return SB_GENERIC_ERROR;
    }

    return SB_SUCCESS;

}

short data_file::GetBoolean(BOOLEAN_T do_rewind, FILE *infile, CHAR_T *wpn_name, CHAR_T *string, BOOLEAN_32_T *return_value)
{
    char  * p, * q;
    char    line[MAXLINE];
    char  * return_string;

    if (do_rewind) {

        rewind(infile);

        /* Find section of data file for this sim name. */
        while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
            /* strtok places a NULL terminator in front of the */
            /* token, if found.                                */
            p = strtok(line, "=");
            if (p) {

                /* A second call to strtok using a NULL
                as the first parameter returns a pointer
                to the character following the token  */
                p = strtok(NULL, "=");

                /* Remove '\n' from end of string if present. */
                q = NULL;
                if (p) q = strtok(p, "\n");

                if (q) {
                    if (!strcmp(q, wpn_name))
                        break;
                } else if (p) {
                    if (!strcmp(p, wpn_name))
                        break;
                }
            }
        }

        /* Issue an error message and return, if error occured. */
        if (return_string == NULL) {
            printf(" Missile_ID=%s, was not found in data file\n",
                wpn_name );
            return SB_GENERIC_ERROR;
        }
    }

    /* Locate 'string' in the data file. */
    while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
        /* strtok places a NULL terminator in front of the */
        /* token, if found.                                */
        p = strtok(line, "=");
        if (p) {
            if (!strcmp(string, p))
                break;
        }
    }

    /* Issue an error message and return, if error occured. */
    if (return_string == NULL) {
        printf(" End of file reached before %s found.\n", string );
        return SB_GENERIC_ERROR;
    }

    /* A second call to strtok using a NULL
    as the first parameter returns a pointer
    to the character following the token  */
    p = strtok(NULL, "=");

    /* Remove '\n' from end of string if present. */
    q = NULL;
    if (p) q = strtok(p, "\n");

    if (q) {
        if (strcmp(q, "True")) {
            *return_value = FALSE;
        } else {
            *return_value = TRUE;
        }
    } else if (p) {

        if (strcmp(p, "True")) {
            *return_value = FALSE;
        } else {
            *return_value = TRUE;
        }
    } else {

        return SB_GENERIC_ERROR;
    }

    return SB_SUCCESS;

}

short data_file::GetString(BOOLEAN_T do_rewind, FILE *infile, CHAR_T *wpn_name, CHAR_T *string, CHAR_T *return_value)
{
    char  * p, * q;
    char    line[MAXLINE];
    char  * return_string;

    if (do_rewind) {

        rewind(infile);

        /* Find section of data file for this sim name. */
        while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
            /* strtok places a NULL terminator in front of the */
            /* token, if found.                                */
            p = strtok(line, "=");
            if (p) {

                /* A second call to strtok using a NULL
                as the first parameter returns a pointer
                to the character following the token  */
                p = strtok(NULL, "=");

                /* Remove '\n' from end of string if present. */
                q = NULL;
                if (p) q = strtok(p, "\n");

                if (q) {
                    if (!strcmp(q, wpn_name))
                        break;
                } else if (p) {
                    if (!strcmp(p, wpn_name))
                        break;
                }
            }
        }

        /* Issue an error message and return, if error occured. */
        if (return_string == NULL) {
            printf(" Missile_ID=%s, was not found in data file\n",
                    wpn_name );
            return SB_GENERIC_ERROR;
        }
    }

    /* Locate 'string' in the data file. */
    while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {
        /* strtok places a NULL terminator in front of the */
        /* token, if found.                                */
        p = strtok(line, "=");
        if (p) {
            if (!strcmp(string, p))
                break;
        }
    }

    /* Issue an error message and return, if error occured. */
    if (return_string == NULL) {
        printf(" End of file reached before %s found.\n", string );
        return SB_GENERIC_ERROR;
    }

    /* A second call to strtok using a NULL
    as the first parameter returns a pointer
    to the character following the token  */
    p = strtok(NULL, "=");

    /* Remove '\n' from end of string if present. */
    q = NULL;
    if (p) q = strtok(p, "\n");

    if (q) {
        strcpy(return_value, q);
    } else if (p) {
        strcpy(return_value, p);
    } else {
        return SB_GENERIC_ERROR;
    }

    return SB_SUCCESS;

}

short data_file::load_guidance_parameters(FILE *infile, char *sim_name, DATA_T *pData)
{
    CHAR_T      search_str[MAXLINE];
    INT_16_T    i;

    char * GuidanceEnableName [ MAX_NUM_GUIDANCE_PHASES ] = {
    "guidance.phase_1_enabled",
    "guidance.phase_2_enabled",
    "guidance.phase_3_enabled",
    "guidance.phase_4_enabled",
    "guidance.phase_5_enabled" };

    char * GuidanceTransitionName [ MAX_NUM_GUIDANCE_PHASES ] = {
    "guidance.phase_1_transition_name",
    "guidance.phase_2_transition_name",
    "guidance.phase_3_transition_name",
    "guidance.phase_4_transition_name",
    "guidance.phase_5_transition_name" };

    char * GuidanceTransitionValue [ MAX_NUM_GUIDANCE_PHASES ] = {
    "guidance.phase_1_transition_value",
    "guidance.phase_2_transition_value",
    "guidance.phase_3_transition_value",
    "guidance.phase_4_transition_value",
    "guidance.phase_5_transition_value" };

    char * GuidancePhaseName [ MAX_NUM_GUIDANCE_PHASES ] = {
    "guidance_phase_1.",
    "guidance_phase_2.",
    "guidance_phase_3.",
    "guidance_phase_4.",
    "guidance_phase_5." };

    for ( i=0 ; i<MAX_NUM_GUIDANCE_PHASES ; i++ ) {

        /* Read guidance.phase_#_enabled flag. */
        strcpy(search_str, GuidanceEnableName[i]);
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->guidance.phase[i].enabled = FALSE;
        }

        /* Only read rest of this phases' parameters if this phase is enabled. */
        if (pData->guidance.phase[i].enabled) {

            char buffer[80];

            /* Read seeker.phase_#_transition_name from file. */
            strcpy(search_str, GuidanceTransitionName[i]);
            if (GetString(TRUE, infile, sim_name, search_str, buffer)) {
                printf("%s not found in file.\n", search_str);
            }
            pData->guidance.phase[i].transition_type = findToken(buffer, PhaseTransitionNames, NUMBER_PHASE_TRANSITION_NAMES);

            /* Read guidance.phase_#_transition_value from file. */
            strcpy(search_str, GuidanceTransitionValue[i]);
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].transition_value)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.guidance_type from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat( search_str, "guidance_type" );
            if (GetInteger(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].guidance_type)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.nav_gain from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "nav_gain");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].nav_gain)) {
               printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.pitch_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "pitch_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].pitch_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.gravity_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "gravity_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].gravity_bias_gain)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.pitch_gimbal_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "pitch_gimbal_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].pitch_gimbal_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.pitch_gimbal_rate_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "pitch_gimbal_rate_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].pitch_gimbal_rate_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.slow_down_compensation from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "slow_down_compensation");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].slow_down_compensation)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.yaw_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "yaw_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].yaw_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.yaw_gimbal_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "yaw_gimbal_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].yaw_gimbal_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.yaw_gimbal_rate_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "yaw_gimbal_rate_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].yaw_gimbal_rate_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.guidance_control_constant from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "guidance_control_constant");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].guidance_control_constant)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.low_altitude_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "low_altitude_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].low_altitude_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.low_altitude_target_definition from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "low_altitude_target_definition");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].low_altitude_target_definition)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.cg_gravity_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "cg_gravity_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].cg_gravity_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.target_speed_compensation from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "target_speed_compensation");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].target_speed_compensation)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.TTR_gimbal_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "TTR_gimbal_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].TTR_gimbal_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.TTR_gimbal_rate_bias from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "TTR_gimbal_rate_bias");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].TTR_gimbal_rate_bias)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read guidance_phase_#.lead_angle from file. */
            strcpy(search_str, GuidancePhaseName[i] );
            strcat(search_str, "lead_angle");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->guidance.phase[i].lead_angle)) {
                printf("%s not found in file.\n", search_str);
            }
        }
    }

    return SB_SUCCESS;

}

void data_file::load_parms()
{
    /*----------------------------------------------------------------*/
    /* 1.0 READ BASIC DATA PARAMETERS                                 */
    /*----------------------------------------------------------------*/

    rddb_generic();

    /*----------------------------------------------------------------*/
    /* 2.0 MALLOC SPACE FOR SIMBUILDER DATA                           */
    /*----------------------------------------------------------------*/

    create_storage_for_data();

    /*----------------------------------------------------------------*/
    /* 3.0 READ SIMBUILDER DATA INTO ARRAYS                           */
    /*----------------------------------------------------------------*/

    read_data();


}

void data_file::rddb_generic()
{
    /*----------------------------------------------------------------*/
    /* 1.0 VARIABLE DECLARATIONS                                      */
    /*----------------------------------------------------------------*/

    FILE      * infile; /* file ptr to parameters data file. */
    FLOAT_32_T  gimblmx, gimlmclm, gmblnch, wlosmxmd, temp_float;
    INT_16_T    i, j, n, m;
    CHAR_T      line[MAXLINE];
	 char fname[80];
	char temp_char;
	int nskip, ntag;

    /* Assign data pointers.                        */
    /* sv2_ptr and mslequ_ptr are set in int_generic(). */

    msldata_ptr = &msldata;

    /* OPEN DATA FILE */
	 strcpy(fname, MSLDATAFILENAME);
	/* sgf */
    if ((infile = fopen(MSLDATAFILENAME, "r")) == NULL) {
		if ((infile=fopen(MSLDATAFILENAME2, "r")) == NULL) {
			printf("Unable to open %s.\n", MSLDATAFILENAME2);
			return;
		}
    }

    /* SET UP AN ESSENTIALLY ENDLESS DO-LOOP - IT WILL BE EXITED WHEN */
    /* THE END-OF-FILE IS REACHED                                     */

    for ( j=0 ; j<10000 ; j++ ) {

        /* READ DATA TAG AND NUMBER OF LINES OF DATA */

        if (!fgets(line, MAXLINE, infile)) {
            printf(
                "error reading data tag and number of lines of data from %s.\n",
                MSLDATAFILENAME );
            break;
        }

        sscanf(line, "%c%d %d", &temp_char, &ntag, &nskip);

        /* BRANCH ON TAG VALUE */

        if ( ntag == 0 ) {

            /* PROCESS COMMENT BY SKIPPING ALL LINES */

            for ( i=0 ; i<nskip ; i++ ) {
                fgets(line, MAXLINE, infile);
            }

        } else if ( ntag == 10 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->refarea);

        } else if ( ntag == 20 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%d", &msldata_ptr->nmachbrk);

        } else if ( ntag == 30 ) {

            /* READ IN MACH BREAKPOINTS */

            for ( n=0 ; n<msldata_ptr->nmachbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->brkmach[n]);
            }

        } else if ( ntag == 40 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%d", &msldata_ptr->nmaltbrk);

        } else if ( ntag == 50 ) {

            /* READ IN ALTITUDE BREAKPOINTS */

            for ( n=0 ; n<msldata_ptr->nmaltbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->brkalt[n]);
            }

        } else if ( ntag == 60 ) {

            for ( n=0 ; n<msldata_ptr->nmachbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->fca0[n]);
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmachbrk-1 ; n++ ) {
                msldata_ptr->slpca0[n] =
                    ( msldata_ptr->fca0[n+1] - msldata_ptr->fca0[n] ) /
                    ( msldata_ptr->brkmach[n+1] - msldata_ptr->brkmach[n] );
            }

        } else if ( ntag == 70 ) {

            for ( n=0 ; n<msldata_ptr->nmachbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->fcdb[n]);
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmachbrk-1 ; n++ ) {
                msldata_ptr->slpcdb[n] =
                    ( msldata_ptr->fcdb[n+1] -
                      msldata_ptr->fcdb[n] ) /
                    ( msldata_ptr->brkmach[n+1] -
                      msldata_ptr->brkmach[n] );
            }

        } else if ( ntag == 80 ) {

            for ( n=0 ; n<msldata_ptr->nmachbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->fcdhm[n]);
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmachbrk-1 ; n++ ) {
                msldata_ptr->slpcdhm[n] =
                    ( msldata_ptr->fcdhm[n+1] -
                      msldata_ptr->fcdhm[n] ) /
                    ( msldata_ptr->brkmach[n+1] -
                      msldata_ptr->brkmach[n] );
            }

        } else if ( ntag == 90 ) {

            for ( n=0 ; n<msldata_ptr->nmaltbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->fcdha[n]);
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmaltbrk-1 ; n++ ) {
                msldata_ptr->slpcdha[n] =
                    ( msldata_ptr->fcdha[n+1] -
                      msldata_ptr->fcdha[n] ) /
                    ( msldata_ptr->brkalt[n+1] -
                      msldata_ptr->brkalt[n] );
            }

        } else if ( ntag == 100 ) {

            for ( n=0 ; n<msldata_ptr->nmachbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->fcaa2[n]);
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmachbrk-1 ; n++ ) {
                msldata_ptr->slpcaa2[n] =
                    ( msldata_ptr->fcaa2[n+1] -
                      msldata_ptr->fcaa2[n] ) /
                    ( msldata_ptr->brkmach[n+1] -
                      msldata_ptr->brkmach[n] );
            }

        } else if ( ntag == 110 ) {

            for ( n=0 ; n<msldata_ptr->nmaltbrk ; n++ ) {

                char * pLine;
                char * token;

                m=0;

                fgets(line, MAXLINE, infile);
                pLine = line;
                token = strtok(pLine, " \t");

                sscanf(token, "%f", &msldata_ptr->fcnmax[n][m]);        

                for ( m=1 ; m<msldata_ptr->nmachbrk ; m++ ) {
                    token = strtok(NULL, " \t");
                    sscanf(token, "%f", &msldata_ptr->fcnmax[n][m]);
                }
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmaltbrk ; n++ ) {
                for ( m=0 ; m<msldata_ptr->nmachbrk-1 ; m++ ) {
                    msldata_ptr->slpcnmax[n][m] =
                        ( msldata_ptr->fcnmax[n][m+1] -
                        msldata_ptr->fcnmax[n][m] ) /
                        ( msldata_ptr->brkmach[m+1] -
                        msldata_ptr->brkmach[m] );
                }
            }

        } else if ( ntag == 120 ) {

            for ( n=0 ; n<msldata_ptr->nmachbrk ; n++ ) {
                fgets(line, MAXLINE, infile);
                sscanf(line, "%f", &msldata_ptr->cnalpha[n]);
            }

            /* COMPUTE SLOPES */

            for ( n=0 ; n<msldata_ptr->nmachbrk-1 ; n++ ) {
                msldata_ptr->slpcnalp[n] =
                    ( msldata_ptr->cnalpha[n+1] -
                      msldata_ptr->cnalpha[n] ) /
                    ( msldata_ptr->brkmach[n+1] -
                      msldata_ptr->brkmach[n] );
            }

        } else if ( ntag == 130 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->bwght);

        } else if ( ntag == 140 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->bwghtdot);

        } else if ( ntag == 150 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->bthrust);

        } else if ( ntag == 160 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->aexit);

        } else if ( ntag == 170 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->vdcoeff);

        } else if ( ntag == 180 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->tburnout);

        } else if ( ntag == 190 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->cwght);

        } else if ( ntag == 200 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->tguidein);

        } else if ( ntag == 210 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->tofmin);

        } else if ( ntag == 220 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->tofmax);

        } else if ( ntag == 230 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->distmiss);

        } else if ( ntag == 240 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->qsminn);

        } else if ( ntag == 250 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->rdotmn);

        } else if ( ntag == 260 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->tfailsep);

        } else if ( ntag == 270 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->avgspdup);

        } else if ( ntag == 280 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->velmin);

        } else if ( ntag == 290 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->gainnav);

        } else if ( ntag == 300 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->tlcmpend);

        } else if ( ntag == 310 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &gimlmclm);
            temp_float = (FLOAT_32_T) sin(gimlmclm*DEGRAD);
            msldata_ptr->singlmsq = temp_float*temp_float;

        } else if ( ntag == 320 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->c1lmcmp);

        } else if ( ntag == 330 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->c2lmcmp);

        } else if ( ntag == 340 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->c3lmcmp);

        } else if ( ntag == 350 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->cmplmmx);

        } else if ( ntag == 360 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &gmblnch);
            msldata_ptr->coslngmb = (FLOAT_32_T) cos(gmblnch*DEGRAD);

        } else if ( ntag == 370 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->rtrack);

        } else if ( ntag == 380 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->rmaxcof1);

        } else if ( ntag == 390 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->rmaxcof2);

        } else if ( ntag == 400 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->rmaxcof3);

        } else if ( ntag == 410 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->wlosmcof);

        } else if ( ntag == 420 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &wlosmxmd);
            msldata_ptr->wlosmxm = wlosmxmd * DEGRAD;

        } else if ( ntag == 430 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &gimblmx);
            msldata_ptr->cgimlm = (FLOAT_32_T) cos(gimblmx*DEGRAD);

        } else if ( ntag == 440 ) {

            fgets(line, MAXLINE, infile);
            sscanf(line, "%f", &msldata_ptr->timcnst);

        } else if ( ntag == 999 ) {

            /* SPECIAL END-OF-FIlE TAG FOUND - EXIT FOR LOOP */
            break;
        }
    }

    fclose(infile);

}

short data_file::create_storage_for_data()
{
    /*----------------------------------------------------------------*/
    /* 1.0 Local Variables                                            */
    /*----------------------------------------------------------------*/

    FILE           *infile;
    CHAR_T          search_str[MAXLINE], *p, *q;
    CHAR_T          line[MAXLINE], *return_string;
    MESSAGE_T      *pMsg;
    DATA_T         *pData;
    BOOLEAN_32_T    read_only;

    /* If space already allocated free it. */
    if (sim_name_exp.pMsg != NULL) {
        free_storage_for_data();
    }

    /* Initialize message structure. */
    sim_name_exp.pMsg           = NULL;

    /* Open SimBuilder data file. */
    if ((infile=fopen(SBDATAFILENAME, "r")) == NULL) {
		if ((infile=fopen(SBDATAFILENAME2, "r")) == NULL) {
			printf("Unable to open %s.\n", SBDATAFILENAME);
			return SB_GENERIC_ERROR;
		}
    }

    /* Search for Missile_ID in data file. */
    while ((return_string = fgets(line, MAXLINE, infile)) != NULL) {

        /* strtok places a NULL terminator in front of the */
        /* token, if found.                                */
        p = (CHAR_T *) strtok(line, "=");

        if (p) {

            if (!strcmp(p, "Missile_ID")) {

                /* Get the name of the missile simulation. */
                p = (CHAR_T *) strtok(NULL, "=");

                /* Remove '\n' from end of string if present. */
                q = NULL;
                if (p) q = (CHAR_T *) strtok(p, "\n");

                /* If q is not null then \n was removed from end of string so*/
                /* use the string pointed to by q.*/
                if (q) p = q;

                /* Read read only flag from file. */
                strcpy(search_str, "Read_Only");
                GetBoolean(FALSE, infile, p, search_str, &read_only);

                /* Don't care about sim name if Read_Only = TRUE. */
                if (!read_only)
                    record_sim_name(p);
            }
        }
    }

    fclose(infile);

    /*                                                           */
    /* Allocate storage space for missile listed in export file. */
    /*                                                           */

    /* Initialize sim data export data pointer. */
    sim_data_exp.pData = NULL;

    /* For each sim name in the list create a data area. */
    pMsg  = sim_name_exp.pMsg;

    /* This allocates data for the first missiles.               */
    if (pMsg) {
        sim_data_exp.pData = new DATA_T;
        pMsg = pMsg->pNextMsg;
        sim_data_exp.pData->pNext = NULL;
        pData = sim_data_exp.pData;
    }

    /* This allocates data for missiles 2 thru n.                */
    while ( pMsg != NULL ) {
        pData->pNext = new DATA_T;
        pMsg = pMsg->pNextMsg;
        pData = pData->pNext;
        pData->pNext = NULL;
    }

    return SB_SUCCESS;

}

short data_file::record_sim_name(CHAR_T *name)
{
    /*----------------------------------------------------------------*/
    /* 1.0 Local Variables                                            */
    /*----------------------------------------------------------------*/

    /*----------------------------------------------------------------*/
    /* 2.0 Record sim name                                            */
    /*----------------------------------------------------------------*/

    if (sim_name_exp.pMsg == NULL) {

        /* Allocate storage space for first sim name. */
        sim_name_exp.pMsg = new MESSAGE_T;

        /* Copy message to string. */
		  sim_name_exp.pMsg->the_string = new char [strlen(name) + 1];
		  strcpy(sim_name_exp.pMsg->the_string, name);
        //STRMCPY(sim_name_exp.pMsg->the_string, name);

        sim_name_exp.pMsg->pNextMsg = NULL;
    } else {

        /* This is for sim names 2 thru n. */

        MESSAGE_T *pMsg     = sim_name_exp.pMsg;
        MESSAGE_T *pPrevMsg = sim_name_exp.pMsg;

        /* Find the end of the list. */
        while ( pMsg != NULL ) {
            pPrevMsg = pMsg;
            pMsg     = pMsg->pNextMsg;
        }

        /* Set pMsg to the last valid message structure. */
        pMsg = pPrevMsg;

        /* Get space to store data. */
        pMsg->pNextMsg = new MESSAGE_T;

        /* Write data to this address. */
        pMsg = pMsg->pNextMsg;

        /* Copy sim name to string. */
		  pMsg->the_string = new char [strlen(name) + 1];
		  strcpy(pMsg->the_string, name);

        pMsg->pNextMsg = NULL;
    }

    return SB_SUCCESS;

}

short data_file::read_data()
{
    /*----------------------------------------------------------------*/
    /* 1.0 Local Variables                                            */
    /*----------------------------------------------------------------*/

    MESSAGE_T  *pMsg;
    DATA_T     *pData;
    FILE       *infile; /* file ptr to parameters data file. */
    CHAR_T      search_str[MAXLINE], sim_name[33];

    /*----------------------------------------------------------------*/
    /* 2.0 READ DATA                                                  */
    /*----------------------------------------------------------------*/

    /* Open SimBuilder data file. */
    if ((infile=fopen(SBDATAFILENAME, "r")) == NULL) {
		if ((infile=fopen(SBDATAFILENAME2, "r")) == NULL) {
			printf("Unable to open %s.\n", SBDATAFILENAME);
			return SB_GENERIC_ERROR;
		}
    }

    /* Pwsmsl() allocates space for sv2 */
    sv2_base_ptr = &sv2;

    pMsg  = sim_name_exp.pMsg;
    pData = sim_data_exp.pData;

    /* Read data parameters for each missile. */
    while ( pMsg != NULL ) {

        strcpy(sim_name, pMsg->the_string);

        /*------------------------------------------------------------*/
        /* 2.1 GENERAL SIM SECTION                                    */
        /*------------------------------------------------------------*/

        /* Read time_step from file. */
        strcpy(search_str, "time_step");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->gen_sim.dt)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read max_tof_enable flag from file. */
        strcpy(search_str, "max_tof_enable");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->gen_sim.max_tof_enabled)) {
            printf("%s not found in file, using default of TRUE.\n",
                    search_str);
            pData->gen_sim.max_tof_enabled = TRUE;
        }

        /* Read max_tof from file. */
        strcpy(search_str, "max_tof");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->gen_sim.max_tof)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read min_close_vel_enable flag from file. */
        strcpy(search_str, "min_close_vel_enable");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_rd_enabled)) {
            printf("%s not found in file, using default of TRUE.\n",
                    search_str);
            pData->gen_sim.min_rd_enabled = TRUE;
        }

        /* Read min_close_vel from file. */
        strcpy(search_str, "min_close_vel");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_rd)) {
            printf("%s not found in file.\n", search_str);
        } else {
            msldata_ptr->rdotmn = pData->gen_sim.min_rd;
        }

        /* Read min_vel_enable flag from file. */
        strcpy(search_str, "min_vel_enable");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_vel_enabled)) {
            printf("%s not found in file, using default of TRUE.\n",
                    search_str);
            pData->gen_sim.min_vel_enabled = TRUE;
        }

        /* Read min_vel from file. */
        strcpy(search_str, "min_vel");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_vel)) {
            printf("%s not found in file.\n", search_str);
        } else {
            msldata_ptr->velmin = pData->gen_sim.min_vel;
        }

        /* Read min_Mach_enable flag from file. */
        strcpy(search_str, "min_Mach_enable");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_Mach_enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->gen_sim.min_Mach_enabled = FALSE;
        }

        /* Read min_Mach from file. */
        strcpy(search_str, "min_Mach");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_Mach)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read min_q_enable flag from file. */
        strcpy(search_str, "min_q_enable");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_q_enabled)) {
            printf("%s not found in file, using default of TRUE.\n",
                    search_str);
            pData->gen_sim.min_q_enabled = TRUE;
        }

        /* Read min_q from file. */
        strcpy(search_str, "min_q");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->gen_sim.min_q)) {
            printf("%s not found in file.\n", search_str);
        } else {
            msldata_ptr->qsminn =
                pData->gen_sim.min_q*msldata_ptr->refarea;
        }
        
        /*------------------------------------------------------------*/
        /* 2.2 SCORING SECTION                                        */
        /*------------------------------------------------------------*/

        /* Read scoring_enable flag from file. */
        strcpy(search_str, "scoring_enable");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->scoring.enabled)) {
            printf("%s not found in file, using default of TRUE.\n",
                    search_str);
            pData->scoring.enabled = TRUE;
        }

        /* Read max_miss_dist from file. */
        strcpy(search_str, "max_miss_dist");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->scoring.max_miss_dist)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read min_arm_time from file. */
        strcpy(search_str, "min_arm_time");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->scoring.min_arm_time)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read min_fuze_vel from file. */
        strcpy(search_str, "min_fuze_vel");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->scoring.min_fuze_vel)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read warhead_type from file. */
        strcpy(search_str, "warhead_type");
        if (GetInteger(TRUE, infile, sim_name, search_str, &pData->scoring.warhead_type)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read warhead_exp_wt from file. */
        strcpy(search_str, "warhead_exp_wt");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->scoring.warhead_weight)) {
            printf("%s not found in file.\n", search_str);
        }

        /*------------------------------------------------------------*/
        /* 2.3 THRUST SECTION                                         */
        /*------------------------------------------------------------*/

        /* Read first stage enable flag. */
        strcpy(search_str, "stage1_enabled");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->thrust.stage1.enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->thrust.stage1.enabled = FALSE;
        }

        /* Only read rest of this stages' parameters if this stage is enabled. */
        if (pData->thrust.stage1.enabled) {

            /* Read stage1_start_time from file. */
            strcpy(search_str, "stage1_start_time");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage1.start_time)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage1_duration from file. */
            strcpy(search_str, "stage1_duration");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage1.duration)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage1_beginning_thrust from file. */
            strcpy(search_str, "stage1_beginning_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage1.beg_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage1_ending_thrust from file. */
            strcpy(search_str, "stage1_ending_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage1.end_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage1_fuel_rate from file. */
            strcpy(search_str, "stage1_fuel_rate");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage1.fuel_rate)) {
                printf("%s not found in file.\n", search_str);
            }
        }

        /* Read second stage enable flag. */
        strcpy(search_str, "stage2_enabled");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->thrust.stage2.enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->thrust.stage2.enabled = FALSE;
        }

        /* Only read rest of this stages' parameters if this stage is enabled. */
        if (pData->thrust.stage2.enabled) {

            /* Read stage2_start_time from file. */
            strcpy(search_str, "stage2_start_time");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage2.start_time)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage2_duration from file. */
            strcpy(search_str, "stage2_duration");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage2.duration)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage2_beginning_thrust from file. */
            strcpy(search_str, "stage2_beginning_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage2.beg_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage2_ending_thrust from file. */
            strcpy(search_str, "stage2_ending_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage2.end_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage2_fuel_rate from file. */
            strcpy(search_str, "stage2_fuel_rate");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage2.fuel_rate)) {
                printf("%s not found in file.\n", search_str);
            }
        }

        /* Read third stage enable flag. */
        strcpy(search_str, "stage3_enabled");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->thrust.stage3.enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->thrust.stage3.enabled = FALSE;
        }

        /* Only read rest of this stages' parameters if this stage is enabled. */
        if (pData->thrust.stage3.enabled) {

            /* Read stage3_start_time from file. */
            strcpy(search_str, "stage3_start_time");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage3.start_time)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage3_duration from file. */
            strcpy(search_str, "stage3_duration");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage3.duration)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage3_beginning_thrust from file. */
            strcpy(search_str, "stage3_beginning_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage3.beg_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage3_ending_thrust from file. */
            strcpy(search_str, "stage3_ending_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage3.end_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage3_fuel_rate from file. */
            strcpy(search_str, "stage3_fuel_rate");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage3.fuel_rate)) {
                printf("%s not found in file.\n", search_str);
            }
        }

        /* Read fourth stage enable flag. */
        strcpy(search_str, "stage4_enabled");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->thrust.stage4.enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->thrust.stage4.enabled = FALSE;
        }

        /* Only read rest of this stages' parameters if this stage is enabled. */
        if (pData->thrust.stage4.enabled) {

            /* Read stage4_start_time from file. */
            strcpy(search_str, "stage4_start_time");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage4.start_time)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage4_duration from file. */
            strcpy(search_str, "stage4_duration");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage4.duration)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage4_beginning_thrust from file. */
            strcpy(search_str, "stage4_beginning_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage4.beg_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage4_ending_thrust from file. */
            strcpy(search_str, "stage4_ending_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage4.end_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage4_fuel_rate from file. */
            strcpy(search_str, "stage4_fuel_rate");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage4.fuel_rate)) {
                printf("%s not found in file.\n", search_str);
            }
        }

        /* Read fifth stage enable flag. */
        strcpy(search_str, "stage5_enabled");
        if (GetBoolean(TRUE, infile, sim_name, search_str, &pData->thrust.stage5.enabled)) {
            printf("%s not found in file, using default of FALSE.\n",
                    search_str);
            pData->thrust.stage5.enabled = FALSE;
        }

        /* Only read rest of this stages' parameters if this stage is enabled. */
        if (pData->thrust.stage5.enabled) {

            /* Read stage5_start_time from file. */
            strcpy(search_str, "stage5_start_time");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage5.start_time)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage5_duration from file. */
            strcpy(search_str, "stage5_duration");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage5.duration)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage5_beginning_thrust from file. */
            strcpy(search_str, "stage5_beginning_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage5.beg_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage5_ending_thrust from file. */
            strcpy(search_str, "stage5_ending_thrust");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage5.end_thrust)) {
                printf("%s not found in file.\n", search_str);
            }

            /* Read stage5_fuel_rate from file. */
            strcpy(search_str, "stage5_fuel_rate");
            if (GetFloat(TRUE, infile, sim_name, search_str, &pData->thrust.stage5.fuel_rate)) {
                printf("%s not found in file.\n", search_str);
            }
        }

        /*------------------------------------------------------------*/
        /* 2.4 SEEKER SECTION                                         */
        /*------------------------------------------------------------*/

        load_seeker_parameters(infile, sim_name, pData);

        /*------------------------------------------------------------*/
        /* 2.5 PHYSICAL SECTION                                       */
        /*------------------------------------------------------------*/

        /* Read Missile length from file. */
        strcpy(search_str, "Length");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.length)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile ref_cg from file. */
        strcpy(search_str, "Ref_cg");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.ref_cg)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile length from file. */
        strcpy(search_str, "Diameter");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.diameter)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile Nozzle Area from file. */
        strcpy(search_str, "Nozzle Area");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.nozzle_area)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile Nozzle Area from file. */
        strcpy(search_str, "Full Weight");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.full_weight)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile Nozzle Area from file. */
        strcpy(search_str, "Full_CG");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.full_cg)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile Nozzle Area from file. */
        strcpy(search_str, "Burnout Weight");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.burnout_weight)) {
            printf("%s not found in file.\n", search_str);
        }

        /* Read Missile Nozzle Area from file. */
        strcpy(search_str, "Burnout_CG");
        if (GetFloat(TRUE, infile, sim_name, search_str, &pData->physical.burnout_cg)) {
            printf("%s not found in file.\n", search_str);
        }

        /*------------------------------------------------------------*/
        /* 2.6 GUIDANCE SECTION                                       */
        /*------------------------------------------------------------*/

        load_guidance_parameters(infile, sim_name, pData);

        pMsg  = pMsg->pNextMsg;
        pData = pData->pNext;
    }

    fclose(infile);

    return SB_SUCCESS;

}

short data_file::free_storage_for_data()
{
    /*----------------------------------------------------------------*/
    /* 1.0 Local Variables                                            */
    /*----------------------------------------------------------------*/
    MESSAGE_T *pMsg, *pNextMsg;
    DATA_T    *pData, *pNextData;

    /*----------------------------------------------------------------*/
    /* 2.0 Free memory sim name                                       */
    /*----------------------------------------------------------------*/

    pMsg  = sim_name_exp.pMsg;
    pData = sim_data_exp.pData;

    while (pMsg) {

        /* Save pointers to next data areas. */
        pNextMsg  = pMsg->pNextMsg;
        pNextData = pData->pNext;

        /* Free memory. */
        //free(pData);
        //free(pMsg);

        /* Make sure pointers are null */
        pData = NULL;
        pMsg = NULL;

        /* Get ready for next set of pointers. */
        pMsg = pNextMsg;
        pData = pNextData;
    }

    return SB_SUCCESS;

}

int data_file::findToken(char *str, char *list[], int max)
{
    int i;
    int retval = -1;
    for(i=0; i<max; i++) {
        if( strcmp( str, list[i] ) == 0 ) {
            retval = i;
            break;
        }
    }
    return(retval);

}
