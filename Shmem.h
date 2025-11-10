/*******************************************************************************
*                                                                              *
*                     THIS FILE IS UNCLASSIFIED                                *
*                                                                              *
*                                                                              *
*  U   U  N   N  CCCCC  L       AAA   SSSSS  SSSSS  I  FFFFF  I  EEEEE  DDD    *
*  U   U  NN  N  C      L      A   A  S      S      I  F      I  E      D  D   *
*  U   U  N N N  C      L      AAAAA  SSSSS  SSSSS  I  FFF    I  EEE    D   D  *
*  U   U  N  NN  C      L      A   A      S      S  I  F      I  E      D  D   *
*  UUUUU  N   N  CCCCC  LLLLL  A   A  SSSSS  SSSSS  I  F      I  EEEEE  DDD    *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*******************************************************************************/
/*
 * NAME: shmem.h
 * AUTHOR: Steve Frye
 * DATE: 8/12/98
 * PURPOSE: 
 *
 *
 * REVISION HISTORY:
 *      000 - Steve Frye, 8/12/98, URITS Program 
 *       Module created 
 *
 *    001 - Steve Frye, 3/24/99, URITS Program
 *       Added flag to ifssr_if_data structure to signal IFSSR
 *       when a message 29 needs recording.
 */


#ifndef _SHMEM_H
#define _SHMEM_H
                        
#include "faac_bas.h"
#include "msgtypes.h"

#define MAXMISSILE  40
#define NBMAX   22


typedef struct {
   long hrs;
   long min;
   long sec;
   long hunsec;
} rng_time;

typedef struct {
   short id;
   short tgt;
   short wpn;
   short wc;
   float x;
   float y;
   float z;
	float vx;
	float vy;
	float vz;
	float missile_hdg;
	float missile_pitch;
   short newsim;
   char stat;
   char wpn_group;
   long tactical_pk;
   short launch_delay;
   short reason1;
   short reason2;
   short reason3;
   boolean_t lteover;
   unsigned short missile_id;
   long load_error;
   long abort_status;
    unsigned long fire_event_time;
} wpnsim_database;

typedef struct {
   short id;
   short wpn;
    short tgt;
    short wc;
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    float xrel;
    float yrel;
    float zrel;
    float vxrel;
    float vyrel;
    float vzrel;
    short newsim;
    char stat;
    char wpn_group;
    long firedltt;
    short bmbquant;
    short reason1;
    short reason2;
    short reason3;
    logical lteover;
    unsigned short bomb_id_num;
    int load_error;
    int abort_status;
    unsigned long fire_event_time;
    float eject_vel;
    float tr;
    short rack_type;
    short bmbmult;
    short delvymde;
    short bmbintvl;
    short itype;
    short ibconf;
    unsigned short bombfail;
    short bmbconf;
    short spin;
    short isim;
    short tbd;
    float istrt;
    float axs;
    float ays;
    float azs;
    float event_time;
    float fuse;
    float tofp;
    float rackconf;
    float angrel;
    short event_alt;
    short bmbfdly;
    short ibtyp;
    short iac;
    int idone;
    unsigned short bomangl;
    unsigned short miss_distance;
} bomsim_database;

typedef struct {
   float tfci;             /* imaginary part of tilt from North to los to sun */
   float tfcr;             /* real part of tilt from North to los to sun */
   boolean_32_t lercod;    /* True if sun blinding not possible due to night */
} sun_position;

typedef struct {
   float hfloor;           /* Assumed floor alt (ft above sea level) */
   float href;             /* Reference alt for atmos data (ft): bombs */
   float hwind;            /* Alt for wind (ft): bombs */
   float hwinds;           /* Alt for winds (ft): bombs */
   float omeg2d;           /* Coriolis coeff(down) = -1.45444E-4 * sin(lat) (rad/sec):bombs */
   float omeg2n;           /* Coriolis coeff(north) = 1.45444E-4 * cos(lat) (rad/sec):bombs */
   float presin;           /* Baro pressure at href (inches hg): bombs */
   float sundec;           /* Sun's declination at noon (deg) */
   float tempin;           /* Temp at href (deg F): bombs */
   float tnhlng;           /* Tan(lon/2) of range center */
   float tnhlat;           /* Tan(lat/2) of range center */
   float wind[2];          /* wind aloft at hwind (ft/sec): bombs */
   float winds[2];            /* surface wind at hwinds (ft/sec): bombs */
   long noon;               /* time of local noon (min since midnight) */
} simulation_setup_vars;


typedef struct {
   unsigned short missile_id;
   unsigned short status_word_a;
   unsigned short status_word_b;
   unsigned short ins_time_tag;
   unsigned short ac_alt_msl;
   unsigned short ac_alt_agl;
   float tgt_n;
   float tgt_e;
   float tgt_d;
   float tgt_vn;
   float tgt_ve;
   float tgt_vd;
   float ac_vn;
   float ac_ve;
   float ac_vd;
   float dc[6];
   short delta_rfa;
   short delta_rfb;
   UINT_8_T mode1;
   UINT_8_T visual_launch;
   UINT_8_T uncert_idx;
   UINT_8_T ac_type;   
   unsigned char eng_order_num;
   unsigned char tgt_size;    
} prelaunch_data;

typedef struct postlaunch_data {
   UINT_8_T mode_1;
   UINT_8_T ecm_stat;
   UINT_8_T uncertainty_index;
   UINT_8_T data_index;
   long data_quality;
   float tgt_n;
   float tgt_e;
   float tgt_d;
   float tgt_vn;
   float tgt_ve;
   float tgt_vd;
} postlaunch_data;

typedef struct weapon_downlink_data{
   short wpn_selected;
    unsigned short fe_gnptime;
    unsigned int fire_event_time;
    float fire_event_delta_time;
   boolean_16_t weapon_release;
   boolean_16_t master_Arm;
   boolean_16_t aim7_eject;
   boolean_16_t aim7_launch;
   boolean_16_t gun_trigger;
   boolean_16_t ag_sel;
   short weapon_mode;
   /* radar data */
   boolean_16_t aim7_dogfight;
   unsigned int radar_range;
   float range_rate;
   float radar_az;
   float radar_el;
   boolean_16_t radar_lock;
   boolean_16_t rrval;
   boolean_16_t rngval;
   boolean_16_t ant_angle_valid;

   /*AIM-9 data */
   float seeker_az;
   float seeker_el;
   boolean_16_t aim9_boresight;
   boolean_16_t aim9_slave;
   boolean_16_t aim9_uncage;
   boolean_16_t aim9_seeker_lock;
   boolean_16_t aim9_tone;
   boolean_16_t aim9_ang_coin;
   boolean_16_t aim9_launch;
   boolean_16_t aim9_coolant;
   boolean_16_t skr_angle_valid;

   unsigned short delivery_mode;
    unsigned char selected_station;
    unsigned char selected_wpnstation;
   boolean_16_t release_consent;

   short wpngroup_selected;

   double wpn_ltp_radar[3];
   double wpn_ltp_seeker[3];
   prelaunch_data pre_data;         
   postlaunch_data post_data[8]; 
} weapon_downlink_data;


typedef struct amraam_data {
   long missile_id;
   long tgt_x;
   long tgt_y;
   long tgt_z;
   long ac_x;
   long ac_y;
   long ac_z;
   long tgt_vx;
   long tgt_vy;
   long tgt_vz;
   float dcx;
   float dcy;
   float dcz;
} amraam_data;


typedef struct bomb_downlink_data {
    unsigned char bmbmult;
    unsigned char delvymde;
    unsigned char fuzing_option;
    unsigned char ftw;
    unsigned char retard;
    unsigned char spin;
    unsigned short actual_release_pulses;
    unsigned short expected_release_pulses;
    short event_alt;                        /* SA18 W12     Event Altitude */
    unsigned short bmbintvl;
    unsigned short rackid;
    unsigned short store_cfg;               /* SA18 W7      Store delivery config */
    unsigned short bmbquant;                /* SA18 W8      Num Release Pulses */
    short bom_ac_index;
    short bom_index;
    float event_time;
} bomb_downlink_data;

typedef struct rebirth_parameters {
	char criteria_flag;	// 0x1 = cross lat/lon line, 0x4 = within a distance from lat/lon, 0x8 = time
			// 0x0 if rearm/rebirth not selected
			// If rearm/rebirth not selected then participants will rearm/rebirth after 5 seconds
			// 0x2 = invulnerable
			// 0x10 = criteria is AND-ed together, otherwise criteria is OR-ed
			// 0x20 = outside of distance from lat/lon
   char direction;	// 0x1 = pass east to west, 0x2 = pass west to east, 
			// 0x4 = pass north to south, 0x8 = pass south to north
			// 0x10 above alt_low, 0x20 = below alt_high, 
			// 0x40 = between alt_low and alt_high
			// 0x0 if criteria not selected
	short time_interval;	// time to rebirth since killed if selected in seconds, if AND-ed with					// another parameter then both conditions must be true for time_interval
	unsigned int distance;		// distance from lat/lon if selected
	int alt_low;			// Minimum Altitude in feet above MSL
	int alt_high;			// Altitude in feet above MSL
	double lat;			// Latitude in decimal format
	double lon;			// Lonitude in decimal format
} rebirth_parameters;

typedef struct players {
   participant_data partdat;
   ds_maneuver_data_msg mdm;
   countermeasure_data cmdta;
   unsigned short this_pod;
   short live;
   short heading_rate; 
   boolean_16_t after_burner;
   short roll_rate;
   short pitch_rate;
   short x_acc;
   short y_acc;
   short z_acc;
   float ac_dcos[3][3];
   unsigned long time_stamp_hsec;
   unsigned short gps_time[4];
    float tas_dl;
    float ps;
    float pd;
	weapon_downlink_data wpndat;
	bomb_downlink_data bomdat;
	rebirth_parameters rebirth;
	int dead_timer;
} players;

typedef struct threat_players {
	threat_mission_data thtpartdat;
	tht_message thtdm;
	short live;
	short spare;
} threat_players;

typedef struct target_data {
    short tgtid;
    short damage;
    long xpos;
    long ypos;
    long zpos;
    long tgttype;
} target_data;


typedef struct range_location_data {
   double origin_lat;
   double origin_lon;
   long origin_alt;
   double elm[3][3];
   double origin_ecef[3];
} range_location_data;

typedef struct pod_lookup {
   unsigned short pod_id;
   short buffer_index;
} pod_lookup;



extern wpnsim_database sim_db[MAXSIMS + 1];
extern players player_data[MAXAC];
extern threat_players threat_player_data[MAXTHT];


extern range_location_data locdata;
extern pod_lookup podidx[MAXAC];
extern amraam_data aim120_data[6];  
extern boolean_t GFS_pairing;
extern  bomsim_database bomsim_db[MAXSIMS + 1];
#endif
/*******************************************************************************
*                                                                              *
*                     THIS FILE IS UNCLASSIFIED                                *
*                                                                              *
*                                                                              *
*  U   U  N   N  CCCCC  L       AAA   SSSSS  SSSSS  I  FFFFF  I  EEEEE  DDD    *
*  U   U  NN  N  C      L      A   A  S      S      I  F      I  E      D  D   *
*  U   U  N N N  C      L      AAAAA  SSSSS  SSSSS  I  FFF    I  EEE    D   D  *
*  U   U  N  NN  C      L      A   A      S      S  I  F      I  E      D  D   *
*  UUUUU  N   N  CCCCC  LLLLL  A   A  SSSSS  SSSSS  I  F      I  EEEEE  DDD    *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*                                                                              *
*******************************************************************************/
