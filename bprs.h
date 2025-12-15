/*Number of params: 8*/
#ifndef _BSIM_BULK_BOTH_MODEL_AND_INSTANCE_PARAMS_
#define _BSIM_BULK_BOTH_MODEL_AND_INSTANCE_PARAMS_

#ifndef _FREEZE_XGW_
double XGW;
#else
#define XGW  0.0
#endif /*_FREEZE_XGW_*/

#ifndef _FREEZE_NGCON_
int NGCON;
#else
#define NGCON  1
#endif /*_FREEZE_NGCON_*/

#ifndef _FREEZE_DTEMP_
double DTEMP;
#else
#define DTEMP  0.0
#endif /*_FREEZE_DTEMP_*/

#ifndef _FREEZE_MULU0_
double MULU0;
#else
#define MULU0  1.0
#endif /*_FREEZE_MULU0_*/

#ifndef _FREEZE_DELVTO_
double DELVTO;
#else
#define DELVTO  0.0
#endif /*_FREEZE_DELVTO_*/

#ifndef _FREEZE_IDS0MULT_
double IDS0MULT;
#else
#define IDS0MULT  1.0
#endif /*_FREEZE_IDS0MULT_*/

#ifndef _FREEZE_EDGEFET_
int EDGEFET;
#else
#define EDGEFET  0
#endif /*_FREEZE_EDGEFET_*/

#ifndef _FREEZE_SSLMOD_
int SSLMOD;
#else
#define SSLMOD  0
#endif /*_FREEZE_SSLMOD_*/

#endif /*_BSIM_BULK_BOTH_MODEL_AND_INSTANCE_PARAMS_*/
