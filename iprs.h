/*Number of params: 31*/
#ifndef _BSIM_BULK_INSTANCE_PARAMS_
#define _BSIM_BULK_INSTANCE_PARAMS_

#ifndef _FREEZE_L_
double L;
#else
#define L  1.0e-5
#endif /*_FREEZE_L_*/

#ifndef _FREEZE_W_
double W;
#else
#define W  1.0e-5
#endif /*_FREEZE_W_*/

#ifndef _FREEZE_NF_
int NF;
#else
#define NF  1
#endif /*_FREEZE_NF_*/

#ifndef _FREEZE_NRS_
double NRS;
#else
#define NRS  1.0
#endif /*_FREEZE_NRS_*/

#ifndef _FREEZE_NRD_
double NRD;
#else
#define NRD  1.0
#endif /*_FREEZE_NRD_*/

#ifndef _FREEZE_VFBSDOFF_
double VFBSDOFF;
#else
#define VFBSDOFF  0.0
#endif /*_FREEZE_VFBSDOFF_*/

#ifndef _FREEZE_MINZ_
int MINZ;
#else
#define MINZ  0
#endif /*_FREEZE_MINZ_*/

#ifndef _FREEZE_RGATEMOD_
int RGATEMOD;
#else
#define RGATEMOD  0
#endif /*_FREEZE_RGATEMOD_*/

#ifndef _FREEZE_RBODYMOD_
int RBODYMOD;
#else
#define RBODYMOD  0
#endif /*_FREEZE_RBODYMOD_*/

#ifndef _FREEZE_GEOMOD_
int GEOMOD;
#else
#define GEOMOD  0
#endif /*_FREEZE_GEOMOD_*/

#ifndef _FREEZE_RGEOMOD_
int RGEOMOD;
#else
#define RGEOMOD  0
#endif /*_FREEZE_RGEOMOD_*/

#ifndef _FREEZE_RBPB_
double RBPB;
#else
#define RBPB  50.0
#endif /*_FREEZE_RBPB_*/

#ifndef _FREEZE_RBPD_
double RBPD;
#else
#define RBPD  50.0
#endif /*_FREEZE_RBPD_*/

#ifndef _FREEZE_RBPS_
double RBPS;
#else
#define RBPS  50.0
#endif /*_FREEZE_RBPS_*/

#ifndef _FREEZE_RBDB_
double RBDB;
#else
#define RBDB  50.0
#endif /*_FREEZE_RBDB_*/

#ifndef _FREEZE_RBSB_
double RBSB;
#else
#define RBSB  50.0
#endif /*_FREEZE_RBSB_*/

#ifndef _FREEZE_RDB_
double RDB;
#else
#define RDB  50.0
#endif /*_FREEZE_RDB_*/

#ifndef _FREEZE_SA_
double SA;
#else
#define SA  0.0
#endif /*_FREEZE_SA_*/

#ifndef _FREEZE_SB_
double SB;
#else
#define SB  0.0
#endif /*_FREEZE_SB_*/

#ifndef _FREEZE_SD_
double SD;
#else
#define SD  0.0
#endif /*_FREEZE_SD_*/

#ifndef _FREEZE_SCA_
double SCA;
#else
#define SCA  0.0
#endif /*_FREEZE_SCA_*/

#ifndef _FREEZE_SCB_
double SCB;
#else
#define SCB  0.0
#endif /*_FREEZE_SCB_*/

#ifndef _FREEZE_SCC_
double SCC;
#else
#define SCC  0.0
#endif /*_FREEZE_SCC_*/

#ifndef _FREEZE_SC_
double SC;
#else
#define SC  0.0
#endif /*_FREEZE_SC_*/

#ifndef _FREEZE_AS_
double AS;
#else
#define AS  0.0
#endif /*_FREEZE_AS_*/

#ifndef _FREEZE_AD_
double AD;
#else
#define AD  0.0
#endif /*_FREEZE_AD_*/

#ifndef _FREEZE_PS_
double PS;
#else
#define PS  0.0
#endif /*_FREEZE_PS_*/

#ifndef _FREEZE_PD_
double PD;
#else
#define PD  0.0
#endif /*_FREEZE_PD_*/

#ifndef _FREEZE_MULT_I_
double MULT_I;
#else
#define MULT_I  1.0
#endif /*_FREEZE_MULT_I_*/

#ifndef _FREEZE_MULT_Q_
double MULT_Q;
#else
#define MULT_Q  1.0
#endif /*_FREEZE_MULT_Q_*/

#ifndef _FREEZE_MULT_FN_
double MULT_FN;
#else
#define MULT_FN  MULT_I
#endif /*_FREEZE_MULT_FN_*/

#endif /*_BSIM_BULK_INSTANCE_PARAMS_*/
