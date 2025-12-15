/*Number of params: 1099*/
#ifndef _BSIM_BULK_MODEL_PARAMS_
#define _BSIM_BULK_MODEL_PARAMS_

#ifndef _FREEZE_TYPE_
int TYPE;
#else
#define TYPE  NTYPE
#endif /*_FREEZE_TYPE_*/

#ifndef _FREEZE_CVMOD_
int CVMOD;
#else
#define CVMOD  0
#endif /*_FREEZE_CVMOD_*/

#ifndef _FREEZE_COVMOD_
int COVMOD;
#else
#define COVMOD  0
#endif /*_FREEZE_COVMOD_*/

#ifndef _FREEZE_RDSMOD_
int RDSMOD;
#else
#define RDSMOD  0
#endif /*_FREEZE_RDSMOD_*/

#ifndef _FREEZE_WPEMOD_
int WPEMOD;
#else
#define WPEMOD  0
#endif /*_FREEZE_WPEMOD_*/

#ifndef _FREEZE_ASYMMOD_
int ASYMMOD;
#else
#define ASYMMOD  0
#endif /*_FREEZE_ASYMMOD_*/

#ifndef _FREEZE_GIDLMOD_
int GIDLMOD;
#else
#define GIDLMOD  0
#endif /*_FREEZE_GIDLMOD_*/

#ifndef _FREEZE_IGCMOD_
int IGCMOD;
#else
#define IGCMOD  0
#endif /*_FREEZE_IGCMOD_*/

#ifndef _FREEZE_IGBMOD_
int IGBMOD;
#else
#define IGBMOD  0
#endif /*_FREEZE_IGBMOD_*/

#ifndef _FREEZE_TNOIMOD_
int TNOIMOD;
#else
#define TNOIMOD  0
#endif /*_FREEZE_TNOIMOD_*/

#ifndef _FREEZE_SHMOD_
int SHMOD;
#else
#define SHMOD  0
#endif /*_FREEZE_SHMOD_*/

#ifndef _FREEZE_MOBSCALE_
int MOBSCALE;
#else
#define MOBSCALE  0
#endif /*_FREEZE_MOBSCALE_*/

#ifndef _FREEZE_LLONG_
double LLONG;
#else
#define LLONG  1.0e-5
#endif /*_FREEZE_LLONG_*/

#ifndef _FREEZE_LMLT_
double LMLT;
#else
#define LMLT  1.0
#endif /*_FREEZE_LMLT_*/

#ifndef _FREEZE_WMLT_
double WMLT;
#else
#define WMLT  1.0
#endif /*_FREEZE_WMLT_*/

#ifndef _FREEZE_XL_
double XL;
#else
#define XL  0.0
#endif /*_FREEZE_XL_*/

#ifndef _FREEZE_WWIDE_
double WWIDE;
#else
#define WWIDE  1.0e-5
#endif /*_FREEZE_WWIDE_*/

#ifndef _FREEZE_XW_
double XW;
#else
#define XW  0.0
#endif /*_FREEZE_XW_*/

#ifndef _FREEZE_LINT_
double LINT;
#else
#define LINT  0.0
#endif /*_FREEZE_LINT_*/

#ifndef _FREEZE_LL_
double LL;
#else
#define LL  0.0
#endif /*_FREEZE_LL_*/

#ifndef _FREEZE_LW_
double LW;
#else
#define LW  0.0
#endif /*_FREEZE_LW_*/

#ifndef _FREEZE_LWL_
double LWL;
#else
#define LWL  0.0
#endif /*_FREEZE_LWL_*/

#ifndef _FREEZE_LLN_
double LLN;
#else
#define LLN  1.0
#endif /*_FREEZE_LLN_*/

#ifndef _FREEZE_LWN_
double LWN;
#else
#define LWN  1.0
#endif /*_FREEZE_LWN_*/

#ifndef _FREEZE_WINT_
double WINT;
#else
#define WINT  0.0
#endif /*_FREEZE_WINT_*/

#ifndef _FREEZE_WL_
double WL;
#else
#define WL  0.0
#endif /*_FREEZE_WL_*/

#ifndef _FREEZE_WW_
double WW;
#else
#define WW  0.0
#endif /*_FREEZE_WW_*/

#ifndef _FREEZE_WWL_
double WWL;
#else
#define WWL  0.0
#endif /*_FREEZE_WWL_*/

#ifndef _FREEZE_WLN_
double WLN;
#else
#define WLN  1.0
#endif /*_FREEZE_WLN_*/

#ifndef _FREEZE_WWN_
double WWN;
#else
#define WWN  1.0
#endif /*_FREEZE_WWN_*/

#ifndef _FREEZE_DLC_
double DLC;
#else
#define DLC  0.0
#endif /*_FREEZE_DLC_*/

#ifndef _FREEZE_LLC_
double LLC;
#else
#define LLC  0.0
#endif /*_FREEZE_LLC_*/

#ifndef _FREEZE_LWC_
double LWC;
#else
#define LWC  0.0
#endif /*_FREEZE_LWC_*/

#ifndef _FREEZE_LWLC_
double LWLC;
#else
#define LWLC  0.0
#endif /*_FREEZE_LWLC_*/

#ifndef _FREEZE_DWC_
double DWC;
#else
#define DWC  0.0
#endif /*_FREEZE_DWC_*/

#ifndef _FREEZE_WLC_
double WLC;
#else
#define WLC  0.0
#endif /*_FREEZE_WLC_*/

#ifndef _FREEZE_WWC_
double WWC;
#else
#define WWC  0.0
#endif /*_FREEZE_WWC_*/

#ifndef _FREEZE_WWLC_
double WWLC;
#else
#define WWLC  0.0
#endif /*_FREEZE_WWLC_*/

#ifndef _FREEZE_TOXE_
double TOXE;
#else
#define TOXE  3.0e-9
#endif /*_FREEZE_TOXE_*/

#ifndef _FREEZE_TOXP_
double TOXP;
#else
#define TOXP  TOXE
#endif /*_FREEZE_TOXP_*/

#ifndef _FREEZE_DTOX_
double DTOX;
#else
#define DTOX  0.0
#endif /*_FREEZE_DTOX_*/

#ifndef _FREEZE_NDEP_
double NDEP;
#else
#define NDEP  1e24
#endif /*_FREEZE_NDEP_*/

#ifndef _FREEZE_NDEPL1_
double NDEPL1;
#else
#define NDEPL1  0.0
#endif /*_FREEZE_NDEPL1_*/

#ifndef _FREEZE_NDEPLEXP1_
double NDEPLEXP1;
#else
#define NDEPLEXP1  1.0
#endif /*_FREEZE_NDEPLEXP1_*/

#ifndef _FREEZE_NDEPL2_
double NDEPL2;
#else
#define NDEPL2  0.0
#endif /*_FREEZE_NDEPL2_*/

#ifndef _FREEZE_NDEPLEXP2_
double NDEPLEXP2;
#else
#define NDEPLEXP2  2.0
#endif /*_FREEZE_NDEPLEXP2_*/

#ifndef _FREEZE_NDEPW_
double NDEPW;
#else
#define NDEPW  0.0
#endif /*_FREEZE_NDEPW_*/

#ifndef _FREEZE_NDEPWEXP_
double NDEPWEXP;
#else
#define NDEPWEXP  1.0
#endif /*_FREEZE_NDEPWEXP_*/

#ifndef _FREEZE_NDEPWL_
double NDEPWL;
#else
#define NDEPWL  0.0
#endif /*_FREEZE_NDEPWL_*/

#ifndef _FREEZE_NDEPWLEXP_
double NDEPWLEXP;
#else
#define NDEPWLEXP  1.0
#endif /*_FREEZE_NDEPWLEXP_*/

#ifndef _FREEZE_LNDEP_
double LNDEP;
#else
#define LNDEP  0.0
#endif /*_FREEZE_LNDEP_*/

#ifndef _FREEZE_WNDEP_
double WNDEP;
#else
#define WNDEP  0.0
#endif /*_FREEZE_WNDEP_*/

#ifndef _FREEZE_PNDEP_
double PNDEP;
#else
#define PNDEP  0.0
#endif /*_FREEZE_PNDEP_*/

#ifndef _FREEZE_NDEPCV_
double NDEPCV;
#else
#define NDEPCV  NDEP
#endif /*_FREEZE_NDEPCV_*/

#ifndef _FREEZE_NDEPCVL1_
double NDEPCVL1;
#else
#define NDEPCVL1  NDEPL1
#endif /*_FREEZE_NDEPCVL1_*/

#ifndef _FREEZE_NDEPCVLEXP1_
double NDEPCVLEXP1;
#else
#define NDEPCVLEXP1  NDEPLEXP1
#endif /*_FREEZE_NDEPCVLEXP1_*/

#ifndef _FREEZE_NDEPCVL2_
double NDEPCVL2;
#else
#define NDEPCVL2  NDEPL2
#endif /*_FREEZE_NDEPCVL2_*/

#ifndef _FREEZE_NDEPCVLEXP2_
double NDEPCVLEXP2;
#else
#define NDEPCVLEXP2  NDEPLEXP2
#endif /*_FREEZE_NDEPCVLEXP2_*/

#ifndef _FREEZE_NDEPCVW_
double NDEPCVW;
#else
#define NDEPCVW  NDEPW
#endif /*_FREEZE_NDEPCVW_*/

#ifndef _FREEZE_NDEPCVWEXP_
double NDEPCVWEXP;
#else
#define NDEPCVWEXP  NDEPWEXP
#endif /*_FREEZE_NDEPCVWEXP_*/

#ifndef _FREEZE_NDEPCVWL_
double NDEPCVWL;
#else
#define NDEPCVWL  NDEPWL
#endif /*_FREEZE_NDEPCVWL_*/

#ifndef _FREEZE_NDEPCVWLEXP_
double NDEPCVWLEXP;
#else
#define NDEPCVWLEXP  NDEPWLEXP
#endif /*_FREEZE_NDEPCVWLEXP_*/

#ifndef _FREEZE_LNDEPCV_
double LNDEPCV;
#else
#define LNDEPCV  LNDEP
#endif /*_FREEZE_LNDEPCV_*/

#ifndef _FREEZE_WNDEPCV_
double WNDEPCV;
#else
#define WNDEPCV  WNDEP
#endif /*_FREEZE_WNDEPCV_*/

#ifndef _FREEZE_PNDEPCV_
double PNDEPCV;
#else
#define PNDEPCV  PNDEP
#endif /*_FREEZE_PNDEPCV_*/

#ifndef _FREEZE_NGATE_
double NGATE;
#else
#define NGATE  5e25
#endif /*_FREEZE_NGATE_*/

#ifndef _FREEZE_LNGATE_
double LNGATE;
#else
#define LNGATE  0.0
#endif /*_FREEZE_LNGATE_*/

#ifndef _FREEZE_WNGATE_
double WNGATE;
#else
#define WNGATE  0.0
#endif /*_FREEZE_WNGATE_*/

#ifndef _FREEZE_PNGATE_
double PNGATE;
#else
#define PNGATE  0.0
#endif /*_FREEZE_PNGATE_*/

#ifndef _FREEZE_NI0SUB_
double NI0SUB;
#else
#define NI0SUB  1.1e16
#endif /*_FREEZE_NI0SUB_*/

#ifndef _FREEZE_BG0SUB_
double BG0SUB;
#else
#define BG0SUB  1.17
#endif /*_FREEZE_BG0SUB_*/

#ifndef _FREEZE_EPSRSUB_
double EPSRSUB;
#else
#define EPSRSUB  11.9
#endif /*_FREEZE_EPSRSUB_*/

#ifndef _FREEZE_EPSROX_
double EPSROX;
#else
#define EPSROX  3.9
#endif /*_FREEZE_EPSROX_*/

#ifndef _FREEZE_XJ_
double XJ;
#else
#define XJ  1.5e-7
#endif /*_FREEZE_XJ_*/

#ifndef _FREEZE_LXJ_
double LXJ;
#else
#define LXJ  0.0
#endif /*_FREEZE_LXJ_*/

#ifndef _FREEZE_WXJ_
double WXJ;
#else
#define WXJ  0.0
#endif /*_FREEZE_WXJ_*/

#ifndef _FREEZE_PXJ_
double PXJ;
#else
#define PXJ  0.0
#endif /*_FREEZE_PXJ_*/

#ifndef _FREEZE_VFB_
double VFB;
#else
#define VFB  -0.5
#endif /*_FREEZE_VFB_*/

#ifndef _FREEZE_LVFB_
double LVFB;
#else
#define LVFB  0.0
#endif /*_FREEZE_LVFB_*/

#ifndef _FREEZE_WVFB_
double WVFB;
#else
#define WVFB  0.0
#endif /*_FREEZE_WVFB_*/

#ifndef _FREEZE_PVFB_
double PVFB;
#else
#define PVFB  0.0
#endif /*_FREEZE_PVFB_*/

#ifndef _FREEZE_VFBL_
double VFBL;
#else
#define VFBL  0.0
#endif /*_FREEZE_VFBL_*/

#ifndef _FREEZE_VFBLEXP_
double VFBLEXP;
#else
#define VFBLEXP  1.0
#endif /*_FREEZE_VFBLEXP_*/

#ifndef _FREEZE_VFBW_
double VFBW;
#else
#define VFBW  0.0
#endif /*_FREEZE_VFBW_*/

#ifndef _FREEZE_VFBWEXP_
double VFBWEXP;
#else
#define VFBWEXP  1.0
#endif /*_FREEZE_VFBWEXP_*/

#ifndef _FREEZE_VFBWL_
double VFBWL;
#else
#define VFBWL  0.0
#endif /*_FREEZE_VFBWL_*/

#ifndef _FREEZE_VFBWLEXP_
double VFBWLEXP;
#else
#define VFBWLEXP  1.0
#endif /*_FREEZE_VFBWLEXP_*/

#ifndef _FREEZE_VFBCV_
double VFBCV;
#else
#define VFBCV  VFB
#endif /*_FREEZE_VFBCV_*/

#ifndef _FREEZE_LVFBCV_
double LVFBCV;
#else
#define LVFBCV  LVFB
#endif /*_FREEZE_LVFBCV_*/

#ifndef _FREEZE_WVFBCV_
double WVFBCV;
#else
#define WVFBCV  WVFB
#endif /*_FREEZE_WVFBCV_*/

#ifndef _FREEZE_PVFBCV_
double PVFBCV;
#else
#define PVFBCV  PVFB
#endif /*_FREEZE_PVFBCV_*/

#ifndef _FREEZE_VFBCVL_
double VFBCVL;
#else
#define VFBCVL  VFBL
#endif /*_FREEZE_VFBCVL_*/

#ifndef _FREEZE_VFBCVLEXP_
double VFBCVLEXP;
#else
#define VFBCVLEXP  VFBLEXP
#endif /*_FREEZE_VFBCVLEXP_*/

#ifndef _FREEZE_VFBCVW_
double VFBCVW;
#else
#define VFBCVW  VFBW
#endif /*_FREEZE_VFBCVW_*/

#ifndef _FREEZE_VFBCVWEXP_
double VFBCVWEXP;
#else
#define VFBCVWEXP  VFBWEXP
#endif /*_FREEZE_VFBCVWEXP_*/

#ifndef _FREEZE_VFBCVWL_
double VFBCVWL;
#else
#define VFBCVWL  VFBWL
#endif /*_FREEZE_VFBCVWL_*/

#ifndef _FREEZE_VFBCVWLEXP_
double VFBCVWLEXP;
#else
#define VFBCVWLEXP  VFBWLEXP
#endif /*_FREEZE_VFBCVWLEXP_*/

#ifndef _FREEZE_DELVFBACC_
double DELVFBACC;
#else
#define DELVFBACC  0.0
#endif /*_FREEZE_DELVFBACC_*/

#ifndef _FREEZE_PERMOD_
int PERMOD;
#else
#define PERMOD  1
#endif /*_FREEZE_PERMOD_*/

#ifndef _FREEZE_DWJ_
double DWJ;
#else
#define DWJ  DWC
#endif /*_FREEZE_DWJ_*/

#ifndef _FREEZE_NSD_
double NSD;
#else
#define NSD  1e26
#endif /*_FREEZE_NSD_*/

#ifndef _FREEZE_LNSD_
double LNSD;
#else
#define LNSD  0.0
#endif /*_FREEZE_LNSD_*/

#ifndef _FREEZE_WNSD_
double WNSD;
#else
#define WNSD  0.0
#endif /*_FREEZE_WNSD_*/

#ifndef _FREEZE_PNSD_
double PNSD;
#else
#define PNSD  0.0
#endif /*_FREEZE_PNSD_*/

#ifndef _FREEZE_DVTP0_
double DVTP0;
#else
#define DVTP0  0.0
#endif /*_FREEZE_DVTP0_*/

#ifndef _FREEZE_LDVTP0_
double LDVTP0;
#else
#define LDVTP0  0
#endif /*_FREEZE_LDVTP0_*/

#ifndef _FREEZE_WDVTP0_
double WDVTP0;
#else
#define WDVTP0  0
#endif /*_FREEZE_WDVTP0_*/

#ifndef _FREEZE_PDVTP0_
double PDVTP0;
#else
#define PDVTP0  0
#endif /*_FREEZE_PDVTP0_*/

#ifndef _FREEZE_DVTP1_
double DVTP1;
#else
#define DVTP1  0.0
#endif /*_FREEZE_DVTP1_*/

#ifndef _FREEZE_LDVTP1_
double LDVTP1;
#else
#define LDVTP1  0
#endif /*_FREEZE_LDVTP1_*/

#ifndef _FREEZE_WDVTP1_
double WDVTP1;
#else
#define WDVTP1  0
#endif /*_FREEZE_WDVTP1_*/

#ifndef _FREEZE_PDVTP1_
double PDVTP1;
#else
#define PDVTP1  0
#endif /*_FREEZE_PDVTP1_*/

#ifndef _FREEZE_DVTP2_
double DVTP2;
#else
#define DVTP2  0.0
#endif /*_FREEZE_DVTP2_*/

#ifndef _FREEZE_LDVTP2_
double LDVTP2;
#else
#define LDVTP2  0
#endif /*_FREEZE_LDVTP2_*/

#ifndef _FREEZE_WDVTP2_
double WDVTP2;
#else
#define WDVTP2  0
#endif /*_FREEZE_WDVTP2_*/

#ifndef _FREEZE_PDVTP2_
double PDVTP2;
#else
#define PDVTP2  0
#endif /*_FREEZE_PDVTP2_*/

#ifndef _FREEZE_DVTP3_
double DVTP3;
#else
#define DVTP3  0.0
#endif /*_FREEZE_DVTP3_*/

#ifndef _FREEZE_LDVTP3_
double LDVTP3;
#else
#define LDVTP3  0
#endif /*_FREEZE_LDVTP3_*/

#ifndef _FREEZE_WDVTP3_
double WDVTP3;
#else
#define WDVTP3  0
#endif /*_FREEZE_WDVTP3_*/

#ifndef _FREEZE_PDVTP3_
double PDVTP3;
#else
#define PDVTP3  0
#endif /*_FREEZE_PDVTP3_*/

#ifndef _FREEZE_DVTP4_
double DVTP4;
#else
#define DVTP4  0.0
#endif /*_FREEZE_DVTP4_*/

#ifndef _FREEZE_LDVTP4_
double LDVTP4;
#else
#define LDVTP4  0
#endif /*_FREEZE_LDVTP4_*/

#ifndef _FREEZE_WDVTP4_
double WDVTP4;
#else
#define WDVTP4  0
#endif /*_FREEZE_WDVTP4_*/

#ifndef _FREEZE_PDVTP4_
double PDVTP4;
#else
#define PDVTP4  0
#endif /*_FREEZE_PDVTP4_*/

#ifndef _FREEZE_DVTP5_
double DVTP5;
#else
#define DVTP5  0.0
#endif /*_FREEZE_DVTP5_*/

#ifndef _FREEZE_LDVTP5_
double LDVTP5;
#else
#define LDVTP5  0
#endif /*_FREEZE_LDVTP5_*/

#ifndef _FREEZE_WDVTP5_
double WDVTP5;
#else
#define WDVTP5  0
#endif /*_FREEZE_WDVTP5_*/

#ifndef _FREEZE_PDVTP5_
double PDVTP5;
#else
#define PDVTP5  0
#endif /*_FREEZE_PDVTP5_*/

#ifndef _FREEZE_PHIN_
double PHIN;
#else
#define PHIN  0.045
#endif /*_FREEZE_PHIN_*/

#ifndef _FREEZE_LPHIN_
double LPHIN;
#else
#define LPHIN  0.0
#endif /*_FREEZE_LPHIN_*/

#ifndef _FREEZE_WPHIN_
double WPHIN;
#else
#define WPHIN  0.0
#endif /*_FREEZE_WPHIN_*/

#ifndef _FREEZE_PPHIN_
double PPHIN;
#else
#define PPHIN  0.0
#endif /*_FREEZE_PPHIN_*/

#ifndef _FREEZE_ETA0_
double ETA0;
#else
#define ETA0  0.08
#endif /*_FREEZE_ETA0_*/

#ifndef _FREEZE_LETA0_
double LETA0;
#else
#define LETA0  0.0
#endif /*_FREEZE_LETA0_*/

#ifndef _FREEZE_WETA0_
double WETA0;
#else
#define WETA0  0.0
#endif /*_FREEZE_WETA0_*/

#ifndef _FREEZE_PETA0_
double PETA0;
#else
#define PETA0  0.0
#endif /*_FREEZE_PETA0_*/

#ifndef _FREEZE_ETA0R_
double ETA0R;
#else
#define ETA0R  ETA0
#endif /*_FREEZE_ETA0R_*/

#ifndef _FREEZE_LETA0R_
double LETA0R;
#else
#define LETA0R  LETA0
#endif /*_FREEZE_LETA0R_*/

#ifndef _FREEZE_WETA0R_
double WETA0R;
#else
#define WETA0R  WETA0
#endif /*_FREEZE_WETA0R_*/

#ifndef _FREEZE_PETA0R_
double PETA0R;
#else
#define PETA0R  PETA0
#endif /*_FREEZE_PETA0R_*/

#ifndef _FREEZE_DSUB_
double DSUB;
#else
#define DSUB  1.0
#endif /*_FREEZE_DSUB_*/

#ifndef _FREEZE_ETAB_
double ETAB;
#else
#define ETAB  -0.07
#endif /*_FREEZE_ETAB_*/

#ifndef _FREEZE_ETABEXP_
double ETABEXP;
#else
#define ETABEXP  1.0
#endif /*_FREEZE_ETABEXP_*/

#ifndef _FREEZE_LETAB_
double LETAB;
#else
#define LETAB  0.0
#endif /*_FREEZE_LETAB_*/

#ifndef _FREEZE_WETAB_
double WETAB;
#else
#define WETAB  0.0
#endif /*_FREEZE_WETAB_*/

#ifndef _FREEZE_PETAB_
double PETAB;
#else
#define PETAB  0.0
#endif /*_FREEZE_PETAB_*/

#ifndef _FREEZE_K1_
double K1;
#else
#define K1  0.0
#endif /*_FREEZE_K1_*/

#ifndef _FREEZE_K1L_
double K1L;
#else
#define K1L  0.0
#endif /*_FREEZE_K1L_*/

#ifndef _FREEZE_K1LEXP_
double K1LEXP;
#else
#define K1LEXP  1.0
#endif /*_FREEZE_K1LEXP_*/

#ifndef _FREEZE_K1W_
double K1W;
#else
#define K1W  0.0
#endif /*_FREEZE_K1W_*/

#ifndef _FREEZE_K1WEXP_
double K1WEXP;
#else
#define K1WEXP  1.0
#endif /*_FREEZE_K1WEXP_*/

#ifndef _FREEZE_K1WL_
double K1WL;
#else
#define K1WL  0.0
#endif /*_FREEZE_K1WL_*/

#ifndef _FREEZE_K1WLEXP_
double K1WLEXP;
#else
#define K1WLEXP  1.0
#endif /*_FREEZE_K1WLEXP_*/

#ifndef _FREEZE_LK1_
double LK1;
#else
#define LK1  0.0
#endif /*_FREEZE_LK1_*/

#ifndef _FREEZE_WK1_
double WK1;
#else
#define WK1  0.0
#endif /*_FREEZE_WK1_*/

#ifndef _FREEZE_PK1_
double PK1;
#else
#define PK1  0.0
#endif /*_FREEZE_PK1_*/

#ifndef _FREEZE_K2_
double K2;
#else
#define K2  0.0
#endif /*_FREEZE_K2_*/

#ifndef _FREEZE_K2L_
double K2L;
#else
#define K2L  0.0
#endif /*_FREEZE_K2L_*/

#ifndef _FREEZE_K2LEXP_
double K2LEXP;
#else
#define K2LEXP  1.0
#endif /*_FREEZE_K2LEXP_*/

#ifndef _FREEZE_K2W_
double K2W;
#else
#define K2W  0.0
#endif /*_FREEZE_K2W_*/

#ifndef _FREEZE_K2WEXP_
double K2WEXP;
#else
#define K2WEXP  1.0
#endif /*_FREEZE_K2WEXP_*/

#ifndef _FREEZE_K2WL_
double K2WL;
#else
#define K2WL  0.0
#endif /*_FREEZE_K2WL_*/

#ifndef _FREEZE_K2WLEXP_
double K2WLEXP;
#else
#define K2WLEXP  1.0
#endif /*_FREEZE_K2WLEXP_*/

#ifndef _FREEZE_LK2_
double LK2;
#else
#define LK2  0.0
#endif /*_FREEZE_LK2_*/

#ifndef _FREEZE_WK2_
double WK2;
#else
#define WK2  0.0
#endif /*_FREEZE_WK2_*/

#ifndef _FREEZE_PK2_
double PK2;
#else
#define PK2  0.0
#endif /*_FREEZE_PK2_*/

#ifndef _FREEZE_ADOS_
double ADOS;
#else
#define ADOS  0.0
#endif /*_FREEZE_ADOS_*/

#ifndef _FREEZE_BDOS_
double BDOS;
#else
#define BDOS  1.0
#endif /*_FREEZE_BDOS_*/

#ifndef _FREEZE_QM0_
double QM0;
#else
#define QM0  1.0e-3
#endif /*_FREEZE_QM0_*/

#ifndef _FREEZE_ETAQM_
double ETAQM;
#else
#define ETAQM  0.54
#endif /*_FREEZE_ETAQM_*/

#ifndef _FREEZE_CIT_
double CIT;
#else
#define CIT  0.0
#endif /*_FREEZE_CIT_*/

#ifndef _FREEZE_LCIT_
double LCIT;
#else
#define LCIT  0.0
#endif /*_FREEZE_LCIT_*/

#ifndef _FREEZE_WCIT_
double WCIT;
#else
#define WCIT  0.0
#endif /*_FREEZE_WCIT_*/

#ifndef _FREEZE_PCIT_
double PCIT;
#else
#define PCIT  0.0
#endif /*_FREEZE_PCIT_*/

#ifndef _FREEZE_NFACTOR_
double NFACTOR;
#else
#define NFACTOR  0.0
#endif /*_FREEZE_NFACTOR_*/

#ifndef _FREEZE_NFACTORL_
double NFACTORL;
#else
#define NFACTORL  0.0
#endif /*_FREEZE_NFACTORL_*/

#ifndef _FREEZE_NFACTORLEXP_
double NFACTORLEXP;
#else
#define NFACTORLEXP  1.0
#endif /*_FREEZE_NFACTORLEXP_*/

#ifndef _FREEZE_NFACTORW_
double NFACTORW;
#else
#define NFACTORW  0.0
#endif /*_FREEZE_NFACTORW_*/

#ifndef _FREEZE_NFACTORWEXP_
double NFACTORWEXP;
#else
#define NFACTORWEXP  1.0
#endif /*_FREEZE_NFACTORWEXP_*/

#ifndef _FREEZE_NFACTORWL_
double NFACTORWL;
#else
#define NFACTORWL  0.0
#endif /*_FREEZE_NFACTORWL_*/

#ifndef _FREEZE_NFACTORWLEXP_
double NFACTORWLEXP;
#else
#define NFACTORWLEXP  1.0
#endif /*_FREEZE_NFACTORWLEXP_*/

#ifndef _FREEZE_LNFACTOR_
double LNFACTOR;
#else
#define LNFACTOR  0.0
#endif /*_FREEZE_LNFACTOR_*/

#ifndef _FREEZE_WNFACTOR_
double WNFACTOR;
#else
#define WNFACTOR  0.0
#endif /*_FREEZE_WNFACTOR_*/

#ifndef _FREEZE_PNFACTOR_
double PNFACTOR;
#else
#define PNFACTOR  0.0
#endif /*_FREEZE_PNFACTOR_*/

#ifndef _FREEZE_CDSCD_
double CDSCD;
#else
#define CDSCD  1e-9
#endif /*_FREEZE_CDSCD_*/

#ifndef _FREEZE_CDSCDL_
double CDSCDL;
#else
#define CDSCDL  0.0
#endif /*_FREEZE_CDSCDL_*/

#ifndef _FREEZE_CDSCDLEXP_
double CDSCDLEXP;
#else
#define CDSCDLEXP  1.0
#endif /*_FREEZE_CDSCDLEXP_*/

#ifndef _FREEZE_LCDSCD_
double LCDSCD;
#else
#define LCDSCD  0.0
#endif /*_FREEZE_LCDSCD_*/

#ifndef _FREEZE_WCDSCD_
double WCDSCD;
#else
#define WCDSCD  0.0
#endif /*_FREEZE_WCDSCD_*/

#ifndef _FREEZE_PCDSCD_
double PCDSCD;
#else
#define PCDSCD  0.0
#endif /*_FREEZE_PCDSCD_*/

#ifndef _FREEZE_CDSCDR_
double CDSCDR;
#else
#define CDSCDR  CDSCD
#endif /*_FREEZE_CDSCDR_*/

#ifndef _FREEZE_LCDSCDR_
double LCDSCDR;
#else
#define LCDSCDR  LCDSCD
#endif /*_FREEZE_LCDSCDR_*/

#ifndef _FREEZE_WCDSCDR_
double WCDSCDR;
#else
#define WCDSCDR  WCDSCD
#endif /*_FREEZE_WCDSCDR_*/

#ifndef _FREEZE_PCDSCDR_
double PCDSCDR;
#else
#define PCDSCDR  PCDSCD
#endif /*_FREEZE_PCDSCDR_*/

#ifndef _FREEZE_CDSCB_
double CDSCB;
#else
#define CDSCB  0.0
#endif /*_FREEZE_CDSCB_*/

#ifndef _FREEZE_CDSCBL_
double CDSCBL;
#else
#define CDSCBL  0.0
#endif /*_FREEZE_CDSCBL_*/

#ifndef _FREEZE_CDSCBLEXP_
double CDSCBLEXP;
#else
#define CDSCBLEXP  1.0
#endif /*_FREEZE_CDSCBLEXP_*/

#ifndef _FREEZE_LCDSCB_
double LCDSCB;
#else
#define LCDSCB  0.0
#endif /*_FREEZE_LCDSCB_*/

#ifndef _FREEZE_WCDSCB_
double WCDSCB;
#else
#define WCDSCB  0.0
#endif /*_FREEZE_WCDSCB_*/

#ifndef _FREEZE_PCDSCB_
double PCDSCB;
#else
#define PCDSCB  0.0
#endif /*_FREEZE_PCDSCB_*/

#ifndef _FREEZE_VSAT_
double VSAT;
#else
#define VSAT  1e5
#endif /*_FREEZE_VSAT_*/

#ifndef _FREEZE_LVSAT_
double LVSAT;
#else
#define LVSAT  0.0
#endif /*_FREEZE_LVSAT_*/

#ifndef _FREEZE_WVSAT_
double WVSAT;
#else
#define WVSAT  0.0
#endif /*_FREEZE_WVSAT_*/

#ifndef _FREEZE_PVSAT_
double PVSAT;
#else
#define PVSAT  0.0
#endif /*_FREEZE_PVSAT_*/

#ifndef _FREEZE_VSATL_
double VSATL;
#else
#define VSATL  0.0
#endif /*_FREEZE_VSATL_*/

#ifndef _FREEZE_VSATLEXP_
double VSATLEXP;
#else
#define VSATLEXP  1.0
#endif /*_FREEZE_VSATLEXP_*/

#ifndef _FREEZE_VSATW_
double VSATW;
#else
#define VSATW  0.0
#endif /*_FREEZE_VSATW_*/

#ifndef _FREEZE_VSATWEXP_
double VSATWEXP;
#else
#define VSATWEXP  1.0
#endif /*_FREEZE_VSATWEXP_*/

#ifndef _FREEZE_VSATWL_
double VSATWL;
#else
#define VSATWL  0.0
#endif /*_FREEZE_VSATWL_*/

#ifndef _FREEZE_VSATWLEXP_
double VSATWLEXP;
#else
#define VSATWLEXP  1.0
#endif /*_FREEZE_VSATWLEXP_*/

#ifndef _FREEZE_VSATR_
double VSATR;
#else
#define VSATR  VSAT
#endif /*_FREEZE_VSATR_*/

#ifndef _FREEZE_LVSATR_
double LVSATR;
#else
#define LVSATR  LVSAT
#endif /*_FREEZE_LVSATR_*/

#ifndef _FREEZE_WVSATR_
double WVSATR;
#else
#define WVSATR  WVSAT
#endif /*_FREEZE_WVSATR_*/

#ifndef _FREEZE_PVSATR_
double PVSATR;
#else
#define PVSATR  PVSAT
#endif /*_FREEZE_PVSATR_*/

#ifndef _FREEZE_DELTA_
double DELTA;
#else
#define DELTA  0.125
#endif /*_FREEZE_DELTA_*/

#ifndef _FREEZE_LDELTA_
double LDELTA;
#else
#define LDELTA  0.0
#endif /*_FREEZE_LDELTA_*/

#ifndef _FREEZE_WDELTA_
double WDELTA;
#else
#define WDELTA  0.0
#endif /*_FREEZE_WDELTA_*/

#ifndef _FREEZE_PDELTA_
double PDELTA;
#else
#define PDELTA  0.0
#endif /*_FREEZE_PDELTA_*/

#ifndef _FREEZE_DELTAL_
double DELTAL;
#else
#define DELTAL  0.0
#endif /*_FREEZE_DELTAL_*/

#ifndef _FREEZE_DELTALEXP_
double DELTALEXP;
#else
#define DELTALEXP  1.0
#endif /*_FREEZE_DELTALEXP_*/

#ifndef _FREEZE_VSATCV_
double VSATCV;
#else
#define VSATCV  VSAT
#endif /*_FREEZE_VSATCV_*/

#ifndef _FREEZE_LVSATCV_
double LVSATCV;
#else
#define LVSATCV  LVSAT
#endif /*_FREEZE_LVSATCV_*/

#ifndef _FREEZE_WVSATCV_
double WVSATCV;
#else
#define WVSATCV  WVSAT
#endif /*_FREEZE_WVSATCV_*/

#ifndef _FREEZE_PVSATCV_
double PVSATCV;
#else
#define PVSATCV  PVSAT
#endif /*_FREEZE_PVSATCV_*/

#ifndef _FREEZE_VSATCVL_
double VSATCVL;
#else
#define VSATCVL  VSATL
#endif /*_FREEZE_VSATCVL_*/

#ifndef _FREEZE_VSATCVLEXP_
double VSATCVLEXP;
#else
#define VSATCVLEXP  VSATLEXP
#endif /*_FREEZE_VSATCVLEXP_*/

#ifndef _FREEZE_VSATCVW_
double VSATCVW;
#else
#define VSATCVW  VSATW
#endif /*_FREEZE_VSATCVW_*/

#ifndef _FREEZE_VSATCVWEXP_
double VSATCVWEXP;
#else
#define VSATCVWEXP  VSATWEXP
#endif /*_FREEZE_VSATCVWEXP_*/

#ifndef _FREEZE_VSATCVWL_
double VSATCVWL;
#else
#define VSATCVWL  VSATWL
#endif /*_FREEZE_VSATCVWL_*/

#ifndef _FREEZE_VSATCVWLEXP_
double VSATCVWLEXP;
#else
#define VSATCVWLEXP  VSATWLEXP
#endif /*_FREEZE_VSATCVWLEXP_*/

#ifndef _FREEZE_UP1_
double UP1;
#else
#define UP1  0.0
#endif /*_FREEZE_UP1_*/

#ifndef _FREEZE_LP1_
double LP1;
#else
#define LP1  1.0e-8
#endif /*_FREEZE_LP1_*/

#ifndef _FREEZE_UP2_
double UP2;
#else
#define UP2  0.0
#endif /*_FREEZE_UP2_*/

#ifndef _FREEZE_LP2_
double LP2;
#else
#define LP2  1.0e-8
#endif /*_FREEZE_LP2_*/

#ifndef _FREEZE_U0_
double U0;
#else
#define U0  67.0e-3
#endif /*_FREEZE_U0_*/

#ifndef _FREEZE_U0L_
double U0L;
#else
#define U0L  0.0
#endif /*_FREEZE_U0L_*/

#ifndef _FREEZE_U0LEXP_
double U0LEXP;
#else
#define U0LEXP  1.0
#endif /*_FREEZE_U0LEXP_*/

#ifndef _FREEZE_LU0_
double LU0;
#else
#define LU0  0.0
#endif /*_FREEZE_LU0_*/

#ifndef _FREEZE_WU0_
double WU0;
#else
#define WU0  0.0
#endif /*_FREEZE_WU0_*/

#ifndef _FREEZE_PU0_
double PU0;
#else
#define PU0  0.0
#endif /*_FREEZE_PU0_*/

#ifndef _FREEZE_U0R_
double U0R;
#else
#define U0R  U0
#endif /*_FREEZE_U0R_*/

#ifndef _FREEZE_LU0R_
double LU0R;
#else
#define LU0R  LU0
#endif /*_FREEZE_LU0R_*/

#ifndef _FREEZE_WU0R_
double WU0R;
#else
#define WU0R  WU0
#endif /*_FREEZE_WU0R_*/

#ifndef _FREEZE_PU0R_
double PU0R;
#else
#define PU0R  PU0
#endif /*_FREEZE_PU0R_*/

#ifndef _FREEZE_ETAMOB_
double ETAMOB;
#else
#define ETAMOB  1.0
#endif /*_FREEZE_ETAMOB_*/

#ifndef _FREEZE_UA_
double UA;
#else
#define UA  0.001
#endif /*_FREEZE_UA_*/

#ifndef _FREEZE_UAL_
double UAL;
#else
#define UAL  0.0
#endif /*_FREEZE_UAL_*/

#ifndef _FREEZE_UALEXP_
double UALEXP;
#else
#define UALEXP  1.0
#endif /*_FREEZE_UALEXP_*/

#ifndef _FREEZE_UAW_
double UAW;
#else
#define UAW  0.0
#endif /*_FREEZE_UAW_*/

#ifndef _FREEZE_UAWEXP_
double UAWEXP;
#else
#define UAWEXP  1.0
#endif /*_FREEZE_UAWEXP_*/

#ifndef _FREEZE_UAWL_
double UAWL;
#else
#define UAWL  0.0
#endif /*_FREEZE_UAWL_*/

#ifndef _FREEZE_UAWLEXP_
double UAWLEXP;
#else
#define UAWLEXP  1.0
#endif /*_FREEZE_UAWLEXP_*/

#ifndef _FREEZE_LUA_
double LUA;
#else
#define LUA  0.0
#endif /*_FREEZE_LUA_*/

#ifndef _FREEZE_WUA_
double WUA;
#else
#define WUA  0.0
#endif /*_FREEZE_WUA_*/

#ifndef _FREEZE_PUA_
double PUA;
#else
#define PUA  0.0
#endif /*_FREEZE_PUA_*/

#ifndef _FREEZE_UAR_
double UAR;
#else
#define UAR  UA
#endif /*_FREEZE_UAR_*/

#ifndef _FREEZE_LUAR_
double LUAR;
#else
#define LUAR  LUA
#endif /*_FREEZE_LUAR_*/

#ifndef _FREEZE_WUAR_
double WUAR;
#else
#define WUAR  WUA
#endif /*_FREEZE_WUAR_*/

#ifndef _FREEZE_PUAR_
double PUAR;
#else
#define PUAR  PUA
#endif /*_FREEZE_PUAR_*/

#ifndef _FREEZE_EU_
double EU;
#else
#define EU  1.5
#endif /*_FREEZE_EU_*/

#ifndef _FREEZE_LEU_
double LEU;
#else
#define LEU  0.0
#endif /*_FREEZE_LEU_*/

#ifndef _FREEZE_WEU_
double WEU;
#else
#define WEU  0.0
#endif /*_FREEZE_WEU_*/

#ifndef _FREEZE_PEU_
double PEU;
#else
#define PEU  0.0
#endif /*_FREEZE_PEU_*/

#ifndef _FREEZE_EUL_
double EUL;
#else
#define EUL  0.0
#endif /*_FREEZE_EUL_*/

#ifndef _FREEZE_EULEXP_
double EULEXP;
#else
#define EULEXP  1.0
#endif /*_FREEZE_EULEXP_*/

#ifndef _FREEZE_EUW_
double EUW;
#else
#define EUW  0.0
#endif /*_FREEZE_EUW_*/

#ifndef _FREEZE_EUWEXP_
double EUWEXP;
#else
#define EUWEXP  1.0
#endif /*_FREEZE_EUWEXP_*/

#ifndef _FREEZE_EUWL_
double EUWL;
#else
#define EUWL  0.0
#endif /*_FREEZE_EUWL_*/

#ifndef _FREEZE_EUWLEXP_
double EUWLEXP;
#else
#define EUWLEXP  1.0
#endif /*_FREEZE_EUWLEXP_*/

#ifndef _FREEZE_UD_
double UD;
#else
#define UD  0.001
#endif /*_FREEZE_UD_*/

#ifndef _FREEZE_UDL_
double UDL;
#else
#define UDL  0.0
#endif /*_FREEZE_UDL_*/

#ifndef _FREEZE_UDLEXP_
double UDLEXP;
#else
#define UDLEXP  1.0
#endif /*_FREEZE_UDLEXP_*/

#ifndef _FREEZE_LUD_
double LUD;
#else
#define LUD  0.0
#endif /*_FREEZE_LUD_*/

#ifndef _FREEZE_WUD_
double WUD;
#else
#define WUD  0.0
#endif /*_FREEZE_WUD_*/

#ifndef _FREEZE_PUD_
double PUD;
#else
#define PUD  0.0
#endif /*_FREEZE_PUD_*/

#ifndef _FREEZE_UDR_
double UDR;
#else
#define UDR  UD
#endif /*_FREEZE_UDR_*/

#ifndef _FREEZE_LUDR_
double LUDR;
#else
#define LUDR  LUD
#endif /*_FREEZE_LUDR_*/

#ifndef _FREEZE_WUDR_
double WUDR;
#else
#define WUDR  WUD
#endif /*_FREEZE_WUDR_*/

#ifndef _FREEZE_PUDR_
double PUDR;
#else
#define PUDR  PUD
#endif /*_FREEZE_PUDR_*/

#ifndef _FREEZE_UCS_
double UCS;
#else
#define UCS  2.0
#endif /*_FREEZE_UCS_*/

#ifndef _FREEZE_LUCS_
double LUCS;
#else
#define LUCS  0.0
#endif /*_FREEZE_LUCS_*/

#ifndef _FREEZE_WUCS_
double WUCS;
#else
#define WUCS  0.0
#endif /*_FREEZE_WUCS_*/

#ifndef _FREEZE_PUCS_
double PUCS;
#else
#define PUCS  0.0
#endif /*_FREEZE_PUCS_*/

#ifndef _FREEZE_UCSR_
double UCSR;
#else
#define UCSR  UCS
#endif /*_FREEZE_UCSR_*/

#ifndef _FREEZE_LUCSR_
double LUCSR;
#else
#define LUCSR  LUCS
#endif /*_FREEZE_LUCSR_*/

#ifndef _FREEZE_WUCSR_
double WUCSR;
#else
#define WUCSR  WUCS
#endif /*_FREEZE_WUCSR_*/

#ifndef _FREEZE_PUCSR_
double PUCSR;
#else
#define PUCSR  PUCS
#endif /*_FREEZE_PUCSR_*/

#ifndef _FREEZE_UC_
double UC;
#else
#define UC  0.0
#endif /*_FREEZE_UC_*/

#ifndef _FREEZE_UCL_
double UCL;
#else
#define UCL  0.0
#endif /*_FREEZE_UCL_*/

#ifndef _FREEZE_UCLEXP_
double UCLEXP;
#else
#define UCLEXP  1.0
#endif /*_FREEZE_UCLEXP_*/

#ifndef _FREEZE_UCW_
double UCW;
#else
#define UCW  0.0
#endif /*_FREEZE_UCW_*/

#ifndef _FREEZE_UCWEXP_
double UCWEXP;
#else
#define UCWEXP  1.0
#endif /*_FREEZE_UCWEXP_*/

#ifndef _FREEZE_UCWL_
double UCWL;
#else
#define UCWL  0.0
#endif /*_FREEZE_UCWL_*/

#ifndef _FREEZE_UCWLEXP_
double UCWLEXP;
#else
#define UCWLEXP  1.0
#endif /*_FREEZE_UCWLEXP_*/

#ifndef _FREEZE_LUC_
double LUC;
#else
#define LUC  0.0
#endif /*_FREEZE_LUC_*/

#ifndef _FREEZE_WUC_
double WUC;
#else
#define WUC  0.0
#endif /*_FREEZE_WUC_*/

#ifndef _FREEZE_PUC_
double PUC;
#else
#define PUC  0.0
#endif /*_FREEZE_PUC_*/

#ifndef _FREEZE_UCR_
double UCR;
#else
#define UCR  UC
#endif /*_FREEZE_UCR_*/

#ifndef _FREEZE_LUCR_
double LUCR;
#else
#define LUCR  LUC
#endif /*_FREEZE_LUCR_*/

#ifndef _FREEZE_WUCR_
double WUCR;
#else
#define WUCR  WUC
#endif /*_FREEZE_WUCR_*/

#ifndef _FREEZE_PUCR_
double PUCR;
#else
#define PUCR  PUC
#endif /*_FREEZE_PUCR_*/

#ifndef _FREEZE_PCLM_
double PCLM;
#else
#define PCLM  0.0
#endif /*_FREEZE_PCLM_*/

#ifndef _FREEZE_PCLML_
double PCLML;
#else
#define PCLML  0.0
#endif /*_FREEZE_PCLML_*/

#ifndef _FREEZE_PCLMLEXP_
double PCLMLEXP;
#else
#define PCLMLEXP  1.0
#endif /*_FREEZE_PCLMLEXP_*/

#ifndef _FREEZE_LPCLM_
double LPCLM;
#else
#define LPCLM  0.0
#endif /*_FREEZE_LPCLM_*/

#ifndef _FREEZE_WPCLM_
double WPCLM;
#else
#define WPCLM  0.0
#endif /*_FREEZE_WPCLM_*/

#ifndef _FREEZE_PPCLM_
double PPCLM;
#else
#define PPCLM  0.0
#endif /*_FREEZE_PPCLM_*/

#ifndef _FREEZE_PCLMR_
double PCLMR;
#else
#define PCLMR  PCLM
#endif /*_FREEZE_PCLMR_*/

#ifndef _FREEZE_LPCLMR_
double LPCLMR;
#else
#define LPCLMR  LPCLM
#endif /*_FREEZE_LPCLMR_*/

#ifndef _FREEZE_WPCLMR_
double WPCLMR;
#else
#define WPCLMR  WPCLM
#endif /*_FREEZE_WPCLMR_*/

#ifndef _FREEZE_PPCLMR_
double PPCLMR;
#else
#define PPCLMR  PPCLM
#endif /*_FREEZE_PPCLMR_*/

#ifndef _FREEZE_PCLMG_
double PCLMG;
#else
#define PCLMG  0.0
#endif /*_FREEZE_PCLMG_*/

#ifndef _FREEZE_PCLMCV_
double PCLMCV;
#else
#define PCLMCV  PCLM
#endif /*_FREEZE_PCLMCV_*/

#ifndef _FREEZE_PCLMCVL_
double PCLMCVL;
#else
#define PCLMCVL  PCLML
#endif /*_FREEZE_PCLMCVL_*/

#ifndef _FREEZE_PCLMCVLEXP_
double PCLMCVLEXP;
#else
#define PCLMCVLEXP  PCLMLEXP
#endif /*_FREEZE_PCLMCVLEXP_*/

#ifndef _FREEZE_LPCLMCV_
double LPCLMCV;
#else
#define LPCLMCV  LPCLM
#endif /*_FREEZE_LPCLMCV_*/

#ifndef _FREEZE_WPCLMCV_
double WPCLMCV;
#else
#define WPCLMCV  WPCLM
#endif /*_FREEZE_WPCLMCV_*/

#ifndef _FREEZE_PPCLMCV_
double PPCLMCV;
#else
#define PPCLMCV  PPCLM
#endif /*_FREEZE_PPCLMCV_*/

#ifndef _FREEZE_PSCBE1_
double PSCBE1;
#else
#define PSCBE1  4.24e8
#endif /*_FREEZE_PSCBE1_*/

#ifndef _FREEZE_LPSCBE1_
double LPSCBE1;
#else
#define LPSCBE1  0.0
#endif /*_FREEZE_LPSCBE1_*/

#ifndef _FREEZE_WPSCBE1_
double WPSCBE1;
#else
#define WPSCBE1  0.0
#endif /*_FREEZE_WPSCBE1_*/

#ifndef _FREEZE_PPSCBE1_
double PPSCBE1;
#else
#define PPSCBE1  0.0
#endif /*_FREEZE_PPSCBE1_*/

#ifndef _FREEZE_PSCBE2_
double PSCBE2;
#else
#define PSCBE2  1.0e-8
#endif /*_FREEZE_PSCBE2_*/

#ifndef _FREEZE_LPSCBE2_
double LPSCBE2;
#else
#define LPSCBE2  0.0
#endif /*_FREEZE_LPSCBE2_*/

#ifndef _FREEZE_WPSCBE2_
double WPSCBE2;
#else
#define WPSCBE2  0.0
#endif /*_FREEZE_WPSCBE2_*/

#ifndef _FREEZE_PPSCBE2_
double PPSCBE2;
#else
#define PPSCBE2  0.0
#endif /*_FREEZE_PPSCBE2_*/

#ifndef _FREEZE_PDITS_
double PDITS;
#else
#define PDITS  0.0
#endif /*_FREEZE_PDITS_*/

#ifndef _FREEZE_LPDITS_
double LPDITS;
#else
#define LPDITS  0.0
#endif /*_FREEZE_LPDITS_*/

#ifndef _FREEZE_WPDITS_
double WPDITS;
#else
#define WPDITS  0.0
#endif /*_FREEZE_WPDITS_*/

#ifndef _FREEZE_PPDITS_
double PPDITS;
#else
#define PPDITS  0.0
#endif /*_FREEZE_PPDITS_*/

#ifndef _FREEZE_PDITSL_
double PDITSL;
#else
#define PDITSL  0.0
#endif /*_FREEZE_PDITSL_*/

#ifndef _FREEZE_PDITSD_
double PDITSD;
#else
#define PDITSD  0.0
#endif /*_FREEZE_PDITSD_*/

#ifndef _FREEZE_LPDITSD_
double LPDITSD;
#else
#define LPDITSD  0.0
#endif /*_FREEZE_LPDITSD_*/

#ifndef _FREEZE_WPDITSD_
double WPDITSD;
#else
#define WPDITSD  0.0
#endif /*_FREEZE_WPDITSD_*/

#ifndef _FREEZE_PPDITSD_
double PPDITSD;
#else
#define PPDITSD  0.0
#endif /*_FREEZE_PPDITSD_*/

#ifndef _FREEZE_RSH_
double RSH;
#else
#define RSH  0.0
#endif /*_FREEZE_RSH_*/

#ifndef _FREEZE_PRWG_
double PRWG;
#else
#define PRWG  1.0
#endif /*_FREEZE_PRWG_*/

#ifndef _FREEZE_LPRWG_
double LPRWG;
#else
#define LPRWG  0.0
#endif /*_FREEZE_LPRWG_*/

#ifndef _FREEZE_WPRWG_
double WPRWG;
#else
#define WPRWG  0.0
#endif /*_FREEZE_WPRWG_*/

#ifndef _FREEZE_PPRWG_
double PPRWG;
#else
#define PPRWG  0.0
#endif /*_FREEZE_PPRWG_*/

#ifndef _FREEZE_PRWB_
double PRWB;
#else
#define PRWB  0.0
#endif /*_FREEZE_PRWB_*/

#ifndef _FREEZE_LPRWB_
double LPRWB;
#else
#define LPRWB  0.0
#endif /*_FREEZE_LPRWB_*/

#ifndef _FREEZE_WPRWB_
double WPRWB;
#else
#define WPRWB  0.0
#endif /*_FREEZE_WPRWB_*/

#ifndef _FREEZE_PPRWB_
double PPRWB;
#else
#define PPRWB  0.0
#endif /*_FREEZE_PPRWB_*/

#ifndef _FREEZE_PRWBL_
double PRWBL;
#else
#define PRWBL  0.0
#endif /*_FREEZE_PRWBL_*/

#ifndef _FREEZE_PRWBLEXP_
double PRWBLEXP;
#else
#define PRWBLEXP  1.0
#endif /*_FREEZE_PRWBLEXP_*/

#ifndef _FREEZE_WR_
double WR;
#else
#define WR  1.0
#endif /*_FREEZE_WR_*/

#ifndef _FREEZE_LWR_
double LWR;
#else
#define LWR  0.0
#endif /*_FREEZE_LWR_*/

#ifndef _FREEZE_WWR_
double WWR;
#else
#define WWR  0.0
#endif /*_FREEZE_WWR_*/

#ifndef _FREEZE_PWR_
double PWR;
#else
#define PWR  0.0
#endif /*_FREEZE_PWR_*/

#ifndef _FREEZE_RSWMIN_
double RSWMIN;
#else
#define RSWMIN  0.0
#endif /*_FREEZE_RSWMIN_*/

#ifndef _FREEZE_LRSWMIN_
double LRSWMIN;
#else
#define LRSWMIN  0.0
#endif /*_FREEZE_LRSWMIN_*/

#ifndef _FREEZE_WRSWMIN_
double WRSWMIN;
#else
#define WRSWMIN  0.0
#endif /*_FREEZE_WRSWMIN_*/

#ifndef _FREEZE_PRSWMIN_
double PRSWMIN;
#else
#define PRSWMIN  0.0
#endif /*_FREEZE_PRSWMIN_*/

#ifndef _FREEZE_RSW_
double RSW;
#else
#define RSW  10.0
#endif /*_FREEZE_RSW_*/

#ifndef _FREEZE_LRSW_
double LRSW;
#else
#define LRSW  0.0
#endif /*_FREEZE_LRSW_*/

#ifndef _FREEZE_WRSW_
double WRSW;
#else
#define WRSW  0.0
#endif /*_FREEZE_WRSW_*/

#ifndef _FREEZE_PRSW_
double PRSW;
#else
#define PRSW  0.0
#endif /*_FREEZE_PRSW_*/

#ifndef _FREEZE_RSWL_
double RSWL;
#else
#define RSWL  0.0
#endif /*_FREEZE_RSWL_*/

#ifndef _FREEZE_RSWLEXP_
double RSWLEXP;
#else
#define RSWLEXP  1.0
#endif /*_FREEZE_RSWLEXP_*/

#ifndef _FREEZE_RDWMIN_
double RDWMIN;
#else
#define RDWMIN  RSWMIN
#endif /*_FREEZE_RDWMIN_*/

#ifndef _FREEZE_LRDWMIN_
double LRDWMIN;
#else
#define LRDWMIN  LRSWMIN
#endif /*_FREEZE_LRDWMIN_*/

#ifndef _FREEZE_WRDWMIN_
double WRDWMIN;
#else
#define WRDWMIN  WRSWMIN
#endif /*_FREEZE_WRDWMIN_*/

#ifndef _FREEZE_PRDWMIN_
double PRDWMIN;
#else
#define PRDWMIN  PRSWMIN
#endif /*_FREEZE_PRDWMIN_*/

#ifndef _FREEZE_RDW_
double RDW;
#else
#define RDW  RSW
#endif /*_FREEZE_RDW_*/

#ifndef _FREEZE_LRDW_
double LRDW;
#else
#define LRDW  LRSW
#endif /*_FREEZE_LRDW_*/

#ifndef _FREEZE_WRDW_
double WRDW;
#else
#define WRDW  WRSW
#endif /*_FREEZE_WRDW_*/

#ifndef _FREEZE_PRDW_
double PRDW;
#else
#define PRDW  PRSW
#endif /*_FREEZE_PRDW_*/

#ifndef _FREEZE_RDWL_
double RDWL;
#else
#define RDWL  RSWL
#endif /*_FREEZE_RDWL_*/

#ifndef _FREEZE_RDWLEXP_
double RDWLEXP;
#else
#define RDWLEXP  RSWLEXP
#endif /*_FREEZE_RDWLEXP_*/

#ifndef _FREEZE_RDSWMIN_
double RDSWMIN;
#else
#define RDSWMIN  0.0
#endif /*_FREEZE_RDSWMIN_*/

#ifndef _FREEZE_LRDSWMIN_
double LRDSWMIN;
#else
#define LRDSWMIN  0.0
#endif /*_FREEZE_LRDSWMIN_*/

#ifndef _FREEZE_WRDSWMIN_
double WRDSWMIN;
#else
#define WRDSWMIN  0.0
#endif /*_FREEZE_WRDSWMIN_*/

#ifndef _FREEZE_PRDSWMIN_
double PRDSWMIN;
#else
#define PRDSWMIN  0.0
#endif /*_FREEZE_PRDSWMIN_*/

#ifndef _FREEZE_RDSW_
double RDSW;
#else
#define RDSW  20.0
#endif /*_FREEZE_RDSW_*/

#ifndef _FREEZE_RDSWL_
double RDSWL;
#else
#define RDSWL  0.0
#endif /*_FREEZE_RDSWL_*/

#ifndef _FREEZE_RDSWLEXP_
double RDSWLEXP;
#else
#define RDSWLEXP  1.0
#endif /*_FREEZE_RDSWLEXP_*/

#ifndef _FREEZE_LRDSW_
double LRDSW;
#else
#define LRDSW  0.0
#endif /*_FREEZE_LRDSW_*/

#ifndef _FREEZE_WRDSW_
double WRDSW;
#else
#define WRDSW  0.0
#endif /*_FREEZE_WRDSW_*/

#ifndef _FREEZE_PRDSW_
double PRDSW;
#else
#define PRDSW  0.0
#endif /*_FREEZE_PRDSW_*/

#ifndef _FREEZE_PSAT_
double PSAT;
#else
#define PSAT  1.0
#endif /*_FREEZE_PSAT_*/

#ifndef _FREEZE_LPSAT_
double LPSAT;
#else
#define LPSAT  0.0
#endif /*_FREEZE_LPSAT_*/

#ifndef _FREEZE_WPSAT_
double WPSAT;
#else
#define WPSAT  0.0
#endif /*_FREEZE_WPSAT_*/

#ifndef _FREEZE_PPSAT_
double PPSAT;
#else
#define PPSAT  0.0
#endif /*_FREEZE_PPSAT_*/

#ifndef _FREEZE_PSATL_
double PSATL;
#else
#define PSATL  0.0
#endif /*_FREEZE_PSATL_*/

#ifndef _FREEZE_PSATLEXP_
double PSATLEXP;
#else
#define PSATLEXP  1.0
#endif /*_FREEZE_PSATLEXP_*/

#ifndef _FREEZE_PSATB_
double PSATB;
#else
#define PSATB  0.0
#endif /*_FREEZE_PSATB_*/

#ifndef _FREEZE_PSATR_
double PSATR;
#else
#define PSATR  PSAT
#endif /*_FREEZE_PSATR_*/

#ifndef _FREEZE_LPSATR_
double LPSATR;
#else
#define LPSATR  LPSAT
#endif /*_FREEZE_LPSATR_*/

#ifndef _FREEZE_WPSATR_
double WPSATR;
#else
#define WPSATR  WPSAT
#endif /*_FREEZE_WPSATR_*/

#ifndef _FREEZE_PPSATR_
double PPSATR;
#else
#define PPSATR  PPSAT
#endif /*_FREEZE_PPSATR_*/

#ifndef _FREEZE_LPSATB_
double LPSATB;
#else
#define LPSATB  0.0
#endif /*_FREEZE_LPSATB_*/

#ifndef _FREEZE_WPSATB_
double WPSATB;
#else
#define WPSATB  0.0
#endif /*_FREEZE_WPSATB_*/

#ifndef _FREEZE_PPSATB_
double PPSATB;
#else
#define PPSATB  0.0
#endif /*_FREEZE_PPSATB_*/

#ifndef _FREEZE_PSATX_
double PSATX;
#else
#define PSATX  1.0
#endif /*_FREEZE_PSATX_*/

#ifndef _FREEZE_PTWG_
double PTWG;
#else
#define PTWG  0.0
#endif /*_FREEZE_PTWG_*/

#ifndef _FREEZE_LPTWG_
double LPTWG;
#else
#define LPTWG  0.0
#endif /*_FREEZE_LPTWG_*/

#ifndef _FREEZE_WPTWG_
double WPTWG;
#else
#define WPTWG  0.0
#endif /*_FREEZE_WPTWG_*/

#ifndef _FREEZE_PPTWG_
double PPTWG;
#else
#define PPTWG  0.0
#endif /*_FREEZE_PPTWG_*/

#ifndef _FREEZE_PTWGL_
double PTWGL;
#else
#define PTWGL  0.0
#endif /*_FREEZE_PTWGL_*/

#ifndef _FREEZE_PTWGLEXP_
double PTWGLEXP;
#else
#define PTWGLEXP  1.0
#endif /*_FREEZE_PTWGLEXP_*/

#ifndef _FREEZE_PTWGR_
double PTWGR;
#else
#define PTWGR  PTWG
#endif /*_FREEZE_PTWGR_*/

#ifndef _FREEZE_LPTWGR_
double LPTWGR;
#else
#define LPTWGR  LPTWG
#endif /*_FREEZE_LPTWGR_*/

#ifndef _FREEZE_WPTWGR_
double WPTWGR;
#else
#define WPTWGR  WPTWG
#endif /*_FREEZE_WPTWGR_*/

#ifndef _FREEZE_PPTWGR_
double PPTWGR;
#else
#define PPTWGR  PPTWG
#endif /*_FREEZE_PPTWGR_*/

#ifndef _FREEZE_A1_
double A1;
#else
#define A1  0.0
#endif /*_FREEZE_A1_*/

#ifndef _FREEZE_LA1_
double LA1;
#else
#define LA1  0.0
#endif /*_FREEZE_LA1_*/

#ifndef _FREEZE_WA1_
double WA1;
#else
#define WA1  0.0
#endif /*_FREEZE_WA1_*/

#ifndef _FREEZE_PA1_
double PA1;
#else
#define PA1  0.0
#endif /*_FREEZE_PA1_*/

#ifndef _FREEZE_A11_
double A11;
#else
#define A11  0.0
#endif /*_FREEZE_A11_*/

#ifndef _FREEZE_LA11_
double LA11;
#else
#define LA11  0.0
#endif /*_FREEZE_LA11_*/

#ifndef _FREEZE_WA11_
double WA11;
#else
#define WA11  0.0
#endif /*_FREEZE_WA11_*/

#ifndef _FREEZE_PA11_
double PA11;
#else
#define PA11  0.0
#endif /*_FREEZE_PA11_*/

#ifndef _FREEZE_A2_
double A2;
#else
#define A2  0.0
#endif /*_FREEZE_A2_*/

#ifndef _FREEZE_LA2_
double LA2;
#else
#define LA2  0.0
#endif /*_FREEZE_LA2_*/

#ifndef _FREEZE_WA2_
double WA2;
#else
#define WA2  0.0
#endif /*_FREEZE_WA2_*/

#ifndef _FREEZE_PA2_
double PA2;
#else
#define PA2  0.0
#endif /*_FREEZE_PA2_*/

#ifndef _FREEZE_A21_
double A21;
#else
#define A21  0.0
#endif /*_FREEZE_A21_*/

#ifndef _FREEZE_LA21_
double LA21;
#else
#define LA21  0.0
#endif /*_FREEZE_LA21_*/

#ifndef _FREEZE_WA21_
double WA21;
#else
#define WA21  0.0
#endif /*_FREEZE_WA21_*/

#ifndef _FREEZE_PA21_
double PA21;
#else
#define PA21  0.0
#endif /*_FREEZE_PA21_*/

#ifndef _FREEZE_PDIBLC_
double PDIBLC;
#else
#define PDIBLC  0.0
#endif /*_FREEZE_PDIBLC_*/

#ifndef _FREEZE_PDIBLCL_
double PDIBLCL;
#else
#define PDIBLCL  0.0
#endif /*_FREEZE_PDIBLCL_*/

#ifndef _FREEZE_PDIBLCLEXP_
double PDIBLCLEXP;
#else
#define PDIBLCLEXP  1.0
#endif /*_FREEZE_PDIBLCLEXP_*/

#ifndef _FREEZE_LPDIBLC_
double LPDIBLC;
#else
#define LPDIBLC  0.0
#endif /*_FREEZE_LPDIBLC_*/

#ifndef _FREEZE_WPDIBLC_
double WPDIBLC;
#else
#define WPDIBLC  0.0
#endif /*_FREEZE_WPDIBLC_*/

#ifndef _FREEZE_PPDIBLC_
double PPDIBLC;
#else
#define PPDIBLC  0.0
#endif /*_FREEZE_PPDIBLC_*/

#ifndef _FREEZE_PDIBLCR_
double PDIBLCR;
#else
#define PDIBLCR  PDIBLC
#endif /*_FREEZE_PDIBLCR_*/

#ifndef _FREEZE_LPDIBLCR_
double LPDIBLCR;
#else
#define LPDIBLCR  LPDIBLC
#endif /*_FREEZE_LPDIBLCR_*/

#ifndef _FREEZE_WPDIBLCR_
double WPDIBLCR;
#else
#define WPDIBLCR  WPDIBLC
#endif /*_FREEZE_WPDIBLCR_*/

#ifndef _FREEZE_PPDIBLCR_
double PPDIBLCR;
#else
#define PPDIBLCR  PPDIBLC
#endif /*_FREEZE_PPDIBLCR_*/

#ifndef _FREEZE_PDIBLCB_
double PDIBLCB;
#else
#define PDIBLCB  0.0
#endif /*_FREEZE_PDIBLCB_*/

#ifndef _FREEZE_LPDIBLCB_
double LPDIBLCB;
#else
#define LPDIBLCB  0.0
#endif /*_FREEZE_LPDIBLCB_*/

#ifndef _FREEZE_WPDIBLCB_
double WPDIBLCB;
#else
#define WPDIBLCB  0.0
#endif /*_FREEZE_WPDIBLCB_*/

#ifndef _FREEZE_PPDIBLCB_
double PPDIBLCB;
#else
#define PPDIBLCB  0.0
#endif /*_FREEZE_PPDIBLCB_*/

#ifndef _FREEZE_PVAG_
double PVAG;
#else
#define PVAG  1.0
#endif /*_FREEZE_PVAG_*/

#ifndef _FREEZE_LPVAG_
double LPVAG;
#else
#define LPVAG  0.0
#endif /*_FREEZE_LPVAG_*/

#ifndef _FREEZE_WPVAG_
double WPVAG;
#else
#define WPVAG  0.0
#endif /*_FREEZE_WPVAG_*/

#ifndef _FREEZE_PPVAG_
double PPVAG;
#else
#define PPVAG  0.0
#endif /*_FREEZE_PPVAG_*/

#ifndef _FREEZE_FPROUT_
double FPROUT;
#else
#define FPROUT  0.0
#endif /*_FREEZE_FPROUT_*/

#ifndef _FREEZE_FPROUTL_
double FPROUTL;
#else
#define FPROUTL  0.0
#endif /*_FREEZE_FPROUTL_*/

#ifndef _FREEZE_FPROUTLEXP_
double FPROUTLEXP;
#else
#define FPROUTLEXP  1.0
#endif /*_FREEZE_FPROUTLEXP_*/

#ifndef _FREEZE_LFPROUT_
double LFPROUT;
#else
#define LFPROUT  0.0
#endif /*_FREEZE_LFPROUT_*/

#ifndef _FREEZE_WFPROUT_
double WFPROUT;
#else
#define WFPROUT  0.0
#endif /*_FREEZE_WFPROUT_*/

#ifndef _FREEZE_PFPROUT_
double PFPROUT;
#else
#define PFPROUT  0.0
#endif /*_FREEZE_PFPROUT_*/

#ifndef _FREEZE_ALPHA0_
double ALPHA0;
#else
#define ALPHA0  0.0
#endif /*_FREEZE_ALPHA0_*/

#ifndef _FREEZE_ALPHA0L_
double ALPHA0L;
#else
#define ALPHA0L  0.0
#endif /*_FREEZE_ALPHA0L_*/

#ifndef _FREEZE_ALPHA0LEXP_
double ALPHA0LEXP;
#else
#define ALPHA0LEXP  1.0
#endif /*_FREEZE_ALPHA0LEXP_*/

#ifndef _FREEZE_ALPHA0W_
double ALPHA0W;
#else
#define ALPHA0W  0.0
#endif /*_FREEZE_ALPHA0W_*/

#ifndef _FREEZE_ALPHA0WEXP_
double ALPHA0WEXP;
#else
#define ALPHA0WEXP  1.0
#endif /*_FREEZE_ALPHA0WEXP_*/

#ifndef _FREEZE_LALPHA0_
double LALPHA0;
#else
#define LALPHA0  0.0
#endif /*_FREEZE_LALPHA0_*/

#ifndef _FREEZE_WALPHA0_
double WALPHA0;
#else
#define WALPHA0  0.0
#endif /*_FREEZE_WALPHA0_*/

#ifndef _FREEZE_PALPHA0_
double PALPHA0;
#else
#define PALPHA0  0.0
#endif /*_FREEZE_PALPHA0_*/

#ifndef _FREEZE_ALPHA3_
double ALPHA3;
#else
#define ALPHA3  0.0
#endif /*_FREEZE_ALPHA3_*/

#ifndef _FREEZE_ALPHA4_
double ALPHA4;
#else
#define ALPHA4  0.0
#endif /*_FREEZE_ALPHA4_*/

#ifndef _FREEZE_BETA0_
double BETA0;
#else
#define BETA0  0.0
#endif /*_FREEZE_BETA0_*/

#ifndef _FREEZE_BETA0W_
double BETA0W;
#else
#define BETA0W  0.0
#endif /*_FREEZE_BETA0W_*/

#ifndef _FREEZE_BETA0WEXP_
double BETA0WEXP;
#else
#define BETA0WEXP  1.0
#endif /*_FREEZE_BETA0WEXP_*/

#ifndef _FREEZE_LBETA0_
double LBETA0;
#else
#define LBETA0  0.0
#endif /*_FREEZE_LBETA0_*/

#ifndef _FREEZE_WBETA0_
double WBETA0;
#else
#define WBETA0  0.0
#endif /*_FREEZE_WBETA0_*/

#ifndef _FREEZE_PBETA0_
double PBETA0;
#else
#define PBETA0  0.0
#endif /*_FREEZE_PBETA0_*/

#ifndef _FREEZE_ALPHADR_
double ALPHADR;
#else
#define ALPHADR  ALPHA0
#endif /*_FREEZE_ALPHADR_*/

#ifndef _FREEZE_BETADR_
double BETADR;
#else
#define BETADR  BETA0
#endif /*_FREEZE_BETADR_*/

#ifndef _FREEZE_DRII1_
double DRII1;
#else
#define DRII1  1.0
#endif /*_FREEZE_DRII1_*/

#ifndef _FREEZE_DRII2_
double DRII2;
#else
#define DRII2  5
#endif /*_FREEZE_DRII2_*/

#ifndef _FREEZE_DELTAII_
double DELTAII;
#else
#define DELTAII  0.5
#endif /*_FREEZE_DELTAII_*/

#ifndef _FREEZE_ALPHA1_
double ALPHA1;
#else
#define ALPHA1  0.0
#endif /*_FREEZE_ALPHA1_*/

#ifndef _FREEZE_ALPHA2_
double ALPHA2;
#else
#define ALPHA2  0.0
#endif /*_FREEZE_ALPHA2_*/

#ifndef _FREEZE_ALPHADR1_
double ALPHADR1;
#else
#define ALPHADR1  0.0
#endif /*_FREEZE_ALPHADR1_*/

#ifndef _FREEZE_ALPHADR2_
double ALPHADR2;
#else
#define ALPHADR2  0.0
#endif /*_FREEZE_ALPHADR2_*/

#ifndef _FREEZE_ALPHADR3_
double ALPHADR3;
#else
#define ALPHADR3  0.0
#endif /*_FREEZE_ALPHADR3_*/

#ifndef _FREEZE_ALPHADR4_
double ALPHADR4;
#else
#define ALPHADR4  0.0
#endif /*_FREEZE_ALPHADR4_*/

#ifndef _FREEZE_DREXP_
double DREXP;
#else
#define DREXP  1.0
#endif /*_FREEZE_DREXP_*/

#ifndef _FREEZE_DRII3_
double DRII3;
#else
#define DRII3  1.0
#endif /*_FREEZE_DRII3_*/

#ifndef _FREEZE_DRII4_
double DRII4;
#else
#define DRII4  0.0
#endif /*_FREEZE_DRII4_*/

#ifndef _FREEZE_CMD1_
double CMD1;
#else
#define CMD1  0.0
#endif /*_FREEZE_CMD1_*/

#ifndef _FREEZE_CMD2_
double CMD2;
#else
#define CMD2  1.0
#endif /*_FREEZE_CMD2_*/

#ifndef _FREEZE_CMS1_
double CMS1;
#else
#define CMS1  0.0
#endif /*_FREEZE_CMS1_*/

#ifndef _FREEZE_CMS2_
double CMS2;
#else
#define CMS2  1.0
#endif /*_FREEZE_CMS2_*/

#ifndef _FREEZE_BETA1_
double BETA1;
#else
#define BETA1  0.0
#endif /*_FREEZE_BETA1_*/

#ifndef _FREEZE_BETA1W_
double BETA1W;
#else
#define BETA1W  0.0
#endif /*_FREEZE_BETA1W_*/

#ifndef _FREEZE_BETA1WEXP_
double BETA1WEXP;
#else
#define BETA1WEXP  1.0
#endif /*_FREEZE_BETA1WEXP_*/

#ifndef _FREEZE_BETA2_
double BETA2;
#else
#define BETA2  0.0
#endif /*_FREEZE_BETA2_*/

#ifndef _FREEZE_BETA2W_
double BETA2W;
#else
#define BETA2W  0.0
#endif /*_FREEZE_BETA2W_*/

#ifndef _FREEZE_BETA2WEXP_
double BETA2WEXP;
#else
#define BETA2WEXP  1.0
#endif /*_FREEZE_BETA2WEXP_*/

#ifndef _FREEZE_BETA3_
double BETA3;
#else
#define BETA3  1.0
#endif /*_FREEZE_BETA3_*/

#ifndef _FREEZE_ALPHA0R_
double ALPHA0R;
#else
#define ALPHA0R  ALPHA0
#endif /*_FREEZE_ALPHA0R_*/

#ifndef _FREEZE_LALPHA0R_
double LALPHA0R;
#else
#define LALPHA0R  LALPHA0
#endif /*_FREEZE_LALPHA0R_*/

#ifndef _FREEZE_WALPHA0R_
double WALPHA0R;
#else
#define WALPHA0R  WALPHA0
#endif /*_FREEZE_WALPHA0R_*/

#ifndef _FREEZE_PALPHA0R_
double PALPHA0R;
#else
#define PALPHA0R  PALPHA0
#endif /*_FREEZE_PALPHA0R_*/

#ifndef _FREEZE_BETA0R_
double BETA0R;
#else
#define BETA0R  BETA0
#endif /*_FREEZE_BETA0R_*/

#ifndef _FREEZE_LBETA0R_
double LBETA0R;
#else
#define LBETA0R  LBETA0
#endif /*_FREEZE_LBETA0R_*/

#ifndef _FREEZE_WBETA0R_
double WBETA0R;
#else
#define WBETA0R  WBETA0
#endif /*_FREEZE_WBETA0R_*/

#ifndef _FREEZE_PBETA0R_
double PBETA0R;
#else
#define PBETA0R  PBETA0
#endif /*_FREEZE_PBETA0R_*/

#ifndef _FREEZE_AIGBACC_
double AIGBACC;
#else
#define AIGBACC  1.36e-2
#endif /*_FREEZE_AIGBACC_*/

#ifndef _FREEZE_BIGBACC_
double BIGBACC;
#else
#define BIGBACC  1.71e-3
#endif /*_FREEZE_BIGBACC_*/

#ifndef _FREEZE_CIGBACC_
double CIGBACC;
#else
#define CIGBACC  0.075
#endif /*_FREEZE_CIGBACC_*/

#ifndef _FREEZE_NIGBACC_
double NIGBACC;
#else
#define NIGBACC  1.0
#endif /*_FREEZE_NIGBACC_*/

#ifndef _FREEZE_AIGBINV_
double AIGBINV;
#else
#define AIGBINV  1.11e-2
#endif /*_FREEZE_AIGBINV_*/

#ifndef _FREEZE_BIGBINV_
double BIGBINV;
#else
#define BIGBINV  9.49e-4
#endif /*_FREEZE_BIGBINV_*/

#ifndef _FREEZE_CIGBINV_
double CIGBINV;
#else
#define CIGBINV  0.006
#endif /*_FREEZE_CIGBINV_*/

#ifndef _FREEZE_EIGBINV_
double EIGBINV;
#else
#define EIGBINV  1.1
#endif /*_FREEZE_EIGBINV_*/

#ifndef _FREEZE_NIGBINV_
double NIGBINV;
#else
#define NIGBINV  3.0
#endif /*_FREEZE_NIGBINV_*/

#ifndef _FREEZE_AIGC_
double AIGC;
#else
#define AIGC  ((TYPE == NTYPE) ? 1.36e-2 : 9.8e-3)
#endif /*_FREEZE_AIGC_*/

#ifndef _FREEZE_BIGC_
double BIGC;
#else
#define BIGC  ((TYPE == NTYPE) ? 1.71e-3 : 7.59e-4)
#endif /*_FREEZE_BIGC_*/

#ifndef _FREEZE_CIGC_
double CIGC;
#else
#define CIGC  ((TYPE == NTYPE) ? 0.075 : 0.03)
#endif /*_FREEZE_CIGC_*/

#ifndef _FREEZE_AIGS_
double AIGS;
#else
#define AIGS  ((TYPE == NTYPE) ? 1.36e-2 : 9.8e-3)
#endif /*_FREEZE_AIGS_*/

#ifndef _FREEZE_BIGS_
double BIGS;
#else
#define BIGS  ((TYPE == NTYPE) ? 1.71e-3 : 7.59e-4)
#endif /*_FREEZE_BIGS_*/

#ifndef _FREEZE_CIGS_
double CIGS;
#else
#define CIGS  ((TYPE == NTYPE) ? 0.075 : 0.03)
#endif /*_FREEZE_CIGS_*/

#ifndef _FREEZE_AIGD_
double AIGD;
#else
#define AIGD  ((TYPE == NTYPE) ? 1.36e-2 : 9.8e-3)
#endif /*_FREEZE_AIGD_*/

#ifndef _FREEZE_BIGD_
double BIGD;
#else
#define BIGD  ((TYPE == NTYPE) ? 1.71e-3 : 7.59e-4)
#endif /*_FREEZE_BIGD_*/

#ifndef _FREEZE_CIGD_
double CIGD;
#else
#define CIGD  ((TYPE == NTYPE) ? 0.075 : 0.03)
#endif /*_FREEZE_CIGD_*/

#ifndef _FREEZE_DLCIG_
double DLCIG;
#else
#define DLCIG  LINT
#endif /*_FREEZE_DLCIG_*/

#ifndef _FREEZE_DLCIGD_
double DLCIGD;
#else
#define DLCIGD  DLCIG
#endif /*_FREEZE_DLCIGD_*/

#ifndef _FREEZE_POXEDGE_
double POXEDGE;
#else
#define POXEDGE  1.0
#endif /*_FREEZE_POXEDGE_*/

#ifndef _FREEZE_NTOX_
double NTOX;
#else
#define NTOX  1.0
#endif /*_FREEZE_NTOX_*/

#ifndef _FREEZE_TOXREF_
double TOXREF;
#else
#define TOXREF  3.0e-9
#endif /*_FREEZE_TOXREF_*/

#ifndef _FREEZE_PIGCD_
double PIGCD;
#else
#define PIGCD  1.0
#endif /*_FREEZE_PIGCD_*/

#ifndef _FREEZE_AIGCL_
double AIGCL;
#else
#define AIGCL  0.0
#endif /*_FREEZE_AIGCL_*/

#ifndef _FREEZE_AIGCW_
double AIGCW;
#else
#define AIGCW  0.0
#endif /*_FREEZE_AIGCW_*/

#ifndef _FREEZE_AIGSL_
double AIGSL;
#else
#define AIGSL  0.0
#endif /*_FREEZE_AIGSL_*/

#ifndef _FREEZE_AIGSW_
double AIGSW;
#else
#define AIGSW  0.0
#endif /*_FREEZE_AIGSW_*/

#ifndef _FREEZE_AIGDL_
double AIGDL;
#else
#define AIGDL  0.0
#endif /*_FREEZE_AIGDL_*/

#ifndef _FREEZE_AIGDW_
double AIGDW;
#else
#define AIGDW  0.0
#endif /*_FREEZE_AIGDW_*/

#ifndef _FREEZE_PIGCDL_
double PIGCDL;
#else
#define PIGCDL  0.0
#endif /*_FREEZE_PIGCDL_*/

#ifndef _FREEZE_LAIGBINV_
double LAIGBINV;
#else
#define LAIGBINV  0.0
#endif /*_FREEZE_LAIGBINV_*/

#ifndef _FREEZE_WAIGBINV_
double WAIGBINV;
#else
#define WAIGBINV  0.0
#endif /*_FREEZE_WAIGBINV_*/

#ifndef _FREEZE_PAIGBINV_
double PAIGBINV;
#else
#define PAIGBINV  0.0
#endif /*_FREEZE_PAIGBINV_*/

#ifndef _FREEZE_LBIGBINV_
double LBIGBINV;
#else
#define LBIGBINV  0.0
#endif /*_FREEZE_LBIGBINV_*/

#ifndef _FREEZE_WBIGBINV_
double WBIGBINV;
#else
#define WBIGBINV  0.0
#endif /*_FREEZE_WBIGBINV_*/

#ifndef _FREEZE_PBIGBINV_
double PBIGBINV;
#else
#define PBIGBINV  0.0
#endif /*_FREEZE_PBIGBINV_*/

#ifndef _FREEZE_LCIGBINV_
double LCIGBINV;
#else
#define LCIGBINV  0.0
#endif /*_FREEZE_LCIGBINV_*/

#ifndef _FREEZE_WCIGBINV_
double WCIGBINV;
#else
#define WCIGBINV  0.0
#endif /*_FREEZE_WCIGBINV_*/

#ifndef _FREEZE_PCIGBINV_
double PCIGBINV;
#else
#define PCIGBINV  0.0
#endif /*_FREEZE_PCIGBINV_*/

#ifndef _FREEZE_LEIGBINV_
double LEIGBINV;
#else
#define LEIGBINV  0.0
#endif /*_FREEZE_LEIGBINV_*/

#ifndef _FREEZE_WEIGBINV_
double WEIGBINV;
#else
#define WEIGBINV  0.0
#endif /*_FREEZE_WEIGBINV_*/

#ifndef _FREEZE_PEIGBINV_
double PEIGBINV;
#else
#define PEIGBINV  0.0
#endif /*_FREEZE_PEIGBINV_*/

#ifndef _FREEZE_LNIGBINV_
double LNIGBINV;
#else
#define LNIGBINV  0.0
#endif /*_FREEZE_LNIGBINV_*/

#ifndef _FREEZE_WNIGBINV_
double WNIGBINV;
#else
#define WNIGBINV  0.0
#endif /*_FREEZE_WNIGBINV_*/

#ifndef _FREEZE_PNIGBINV_
double PNIGBINV;
#else
#define PNIGBINV  0.0
#endif /*_FREEZE_PNIGBINV_*/

#ifndef _FREEZE_LAIGBACC_
double LAIGBACC;
#else
#define LAIGBACC  0.0
#endif /*_FREEZE_LAIGBACC_*/

#ifndef _FREEZE_WAIGBACC_
double WAIGBACC;
#else
#define WAIGBACC  0.0
#endif /*_FREEZE_WAIGBACC_*/

#ifndef _FREEZE_PAIGBACC_
double PAIGBACC;
#else
#define PAIGBACC  0.0
#endif /*_FREEZE_PAIGBACC_*/

#ifndef _FREEZE_LBIGBACC_
double LBIGBACC;
#else
#define LBIGBACC  0.0
#endif /*_FREEZE_LBIGBACC_*/

#ifndef _FREEZE_WBIGBACC_
double WBIGBACC;
#else
#define WBIGBACC  0.0
#endif /*_FREEZE_WBIGBACC_*/

#ifndef _FREEZE_PBIGBACC_
double PBIGBACC;
#else
#define PBIGBACC  0.0
#endif /*_FREEZE_PBIGBACC_*/

#ifndef _FREEZE_LCIGBACC_
double LCIGBACC;
#else
#define LCIGBACC  0.0
#endif /*_FREEZE_LCIGBACC_*/

#ifndef _FREEZE_WCIGBACC_
double WCIGBACC;
#else
#define WCIGBACC  0.0
#endif /*_FREEZE_WCIGBACC_*/

#ifndef _FREEZE_PCIGBACC_
double PCIGBACC;
#else
#define PCIGBACC  0.0
#endif /*_FREEZE_PCIGBACC_*/

#ifndef _FREEZE_LNIGBACC_
double LNIGBACC;
#else
#define LNIGBACC  0.0
#endif /*_FREEZE_LNIGBACC_*/

#ifndef _FREEZE_WNIGBACC_
double WNIGBACC;
#else
#define WNIGBACC  0.0
#endif /*_FREEZE_WNIGBACC_*/

#ifndef _FREEZE_PNIGBACC_
double PNIGBACC;
#else
#define PNIGBACC  0.0
#endif /*_FREEZE_PNIGBACC_*/

#ifndef _FREEZE_LAIGC_
double LAIGC;
#else
#define LAIGC  0.0
#endif /*_FREEZE_LAIGC_*/

#ifndef _FREEZE_WAIGC_
double WAIGC;
#else
#define WAIGC  0.0
#endif /*_FREEZE_WAIGC_*/

#ifndef _FREEZE_PAIGC_
double PAIGC;
#else
#define PAIGC  0.0
#endif /*_FREEZE_PAIGC_*/

#ifndef _FREEZE_LBIGC_
double LBIGC;
#else
#define LBIGC  0.0
#endif /*_FREEZE_LBIGC_*/

#ifndef _FREEZE_WBIGC_
double WBIGC;
#else
#define WBIGC  0.0
#endif /*_FREEZE_WBIGC_*/

#ifndef _FREEZE_PBIGC_
double PBIGC;
#else
#define PBIGC  0.0
#endif /*_FREEZE_PBIGC_*/

#ifndef _FREEZE_LCIGC_
double LCIGC;
#else
#define LCIGC  0.0
#endif /*_FREEZE_LCIGC_*/

#ifndef _FREEZE_WCIGC_
double WCIGC;
#else
#define WCIGC  0.0
#endif /*_FREEZE_WCIGC_*/

#ifndef _FREEZE_PCIGC_
double PCIGC;
#else
#define PCIGC  0.0
#endif /*_FREEZE_PCIGC_*/

#ifndef _FREEZE_LAIGS_
double LAIGS;
#else
#define LAIGS  0.0
#endif /*_FREEZE_LAIGS_*/

#ifndef _FREEZE_WAIGS_
double WAIGS;
#else
#define WAIGS  0.0
#endif /*_FREEZE_WAIGS_*/

#ifndef _FREEZE_PAIGS_
double PAIGS;
#else
#define PAIGS  0.0
#endif /*_FREEZE_PAIGS_*/

#ifndef _FREEZE_LBIGS_
double LBIGS;
#else
#define LBIGS  0.0
#endif /*_FREEZE_LBIGS_*/

#ifndef _FREEZE_WBIGS_
double WBIGS;
#else
#define WBIGS  0.0
#endif /*_FREEZE_WBIGS_*/

#ifndef _FREEZE_PBIGS_
double PBIGS;
#else
#define PBIGS  0.0
#endif /*_FREEZE_PBIGS_*/

#ifndef _FREEZE_LCIGS_
double LCIGS;
#else
#define LCIGS  0.0
#endif /*_FREEZE_LCIGS_*/

#ifndef _FREEZE_WCIGS_
double WCIGS;
#else
#define WCIGS  0.0
#endif /*_FREEZE_WCIGS_*/

#ifndef _FREEZE_PCIGS_
double PCIGS;
#else
#define PCIGS  0.0
#endif /*_FREEZE_PCIGS_*/

#ifndef _FREEZE_LAIGD_
double LAIGD;
#else
#define LAIGD  0.0
#endif /*_FREEZE_LAIGD_*/

#ifndef _FREEZE_WAIGD_
double WAIGD;
#else
#define WAIGD  0.0
#endif /*_FREEZE_WAIGD_*/

#ifndef _FREEZE_PAIGD_
double PAIGD;
#else
#define PAIGD  0.0
#endif /*_FREEZE_PAIGD_*/

#ifndef _FREEZE_LBIGD_
double LBIGD;
#else
#define LBIGD  0.0
#endif /*_FREEZE_LBIGD_*/

#ifndef _FREEZE_WBIGD_
double WBIGD;
#else
#define WBIGD  0.0
#endif /*_FREEZE_WBIGD_*/

#ifndef _FREEZE_PBIGD_
double PBIGD;
#else
#define PBIGD  0.0
#endif /*_FREEZE_PBIGD_*/

#ifndef _FREEZE_LCIGD_
double LCIGD;
#else
#define LCIGD  0.0
#endif /*_FREEZE_LCIGD_*/

#ifndef _FREEZE_WCIGD_
double WCIGD;
#else
#define WCIGD  0.0
#endif /*_FREEZE_WCIGD_*/

#ifndef _FREEZE_PCIGD_
double PCIGD;
#else
#define PCIGD  0.0
#endif /*_FREEZE_PCIGD_*/

#ifndef _FREEZE_LPOXEDGE_
double LPOXEDGE;
#else
#define LPOXEDGE  0.0
#endif /*_FREEZE_LPOXEDGE_*/

#ifndef _FREEZE_WPOXEDGE_
double WPOXEDGE;
#else
#define WPOXEDGE  0.0
#endif /*_FREEZE_WPOXEDGE_*/

#ifndef _FREEZE_PPOXEDGE_
double PPOXEDGE;
#else
#define PPOXEDGE  0.0
#endif /*_FREEZE_PPOXEDGE_*/

#ifndef _FREEZE_LDLCIG_
double LDLCIG;
#else
#define LDLCIG  0.0
#endif /*_FREEZE_LDLCIG_*/

#ifndef _FREEZE_WDLCIG_
double WDLCIG;
#else
#define WDLCIG  0.0
#endif /*_FREEZE_WDLCIG_*/

#ifndef _FREEZE_PDLCIG_
double PDLCIG;
#else
#define PDLCIG  0.0
#endif /*_FREEZE_PDLCIG_*/

#ifndef _FREEZE_LDLCIGD_
double LDLCIGD;
#else
#define LDLCIGD  0.0
#endif /*_FREEZE_LDLCIGD_*/

#ifndef _FREEZE_WDLCIGD_
double WDLCIGD;
#else
#define WDLCIGD  0.0
#endif /*_FREEZE_WDLCIGD_*/

#ifndef _FREEZE_PDLCIGD_
double PDLCIGD;
#else
#define PDLCIGD  0.0
#endif /*_FREEZE_PDLCIGD_*/

#ifndef _FREEZE_LNTOX_
double LNTOX;
#else
#define LNTOX  0.0
#endif /*_FREEZE_LNTOX_*/

#ifndef _FREEZE_WNTOX_
double WNTOX;
#else
#define WNTOX  0.0
#endif /*_FREEZE_WNTOX_*/

#ifndef _FREEZE_PNTOX_
double PNTOX;
#else
#define PNTOX  0.0
#endif /*_FREEZE_PNTOX_*/

#ifndef _FREEZE_AGIDL_
double AGIDL;
#else
#define AGIDL  0.0
#endif /*_FREEZE_AGIDL_*/

#ifndef _FREEZE_AGIDLL_
double AGIDLL;
#else
#define AGIDLL  0.0
#endif /*_FREEZE_AGIDLL_*/

#ifndef _FREEZE_AGIDLW_
double AGIDLW;
#else
#define AGIDLW  0.0
#endif /*_FREEZE_AGIDLW_*/

#ifndef _FREEZE_LAGIDL_
double LAGIDL;
#else
#define LAGIDL  0.0
#endif /*_FREEZE_LAGIDL_*/

#ifndef _FREEZE_WAGIDL_
double WAGIDL;
#else
#define WAGIDL  0.0
#endif /*_FREEZE_WAGIDL_*/

#ifndef _FREEZE_PAGIDL_
double PAGIDL;
#else
#define PAGIDL  0.0
#endif /*_FREEZE_PAGIDL_*/

#ifndef _FREEZE_BGIDL_
double BGIDL;
#else
#define BGIDL  2.3e9
#endif /*_FREEZE_BGIDL_*/

#ifndef _FREEZE_LBGIDL_
double LBGIDL;
#else
#define LBGIDL  0.0
#endif /*_FREEZE_LBGIDL_*/

#ifndef _FREEZE_WBGIDL_
double WBGIDL;
#else
#define WBGIDL  0.0
#endif /*_FREEZE_WBGIDL_*/

#ifndef _FREEZE_PBGIDL_
double PBGIDL;
#else
#define PBGIDL  0.0
#endif /*_FREEZE_PBGIDL_*/

#ifndef _FREEZE_CGIDL_
double CGIDL;
#else
#define CGIDL  0.5
#endif /*_FREEZE_CGIDL_*/

#ifndef _FREEZE_LCGIDL_
double LCGIDL;
#else
#define LCGIDL  0.0
#endif /*_FREEZE_LCGIDL_*/

#ifndef _FREEZE_WCGIDL_
double WCGIDL;
#else
#define WCGIDL  0.0
#endif /*_FREEZE_WCGIDL_*/

#ifndef _FREEZE_PCGIDL_
double PCGIDL;
#else
#define PCGIDL  0.0
#endif /*_FREEZE_PCGIDL_*/

#ifndef _FREEZE_EGIDL_
double EGIDL;
#else
#define EGIDL  0.8
#endif /*_FREEZE_EGIDL_*/

#ifndef _FREEZE_LEGIDL_
double LEGIDL;
#else
#define LEGIDL  0.0
#endif /*_FREEZE_LEGIDL_*/

#ifndef _FREEZE_WEGIDL_
double WEGIDL;
#else
#define WEGIDL  0.0
#endif /*_FREEZE_WEGIDL_*/

#ifndef _FREEZE_PEGIDL_
double PEGIDL;
#else
#define PEGIDL  0.0
#endif /*_FREEZE_PEGIDL_*/

#ifndef _FREEZE_AGISL_
double AGISL;
#else
#define AGISL  AGIDL
#endif /*_FREEZE_AGISL_*/

#ifndef _FREEZE_AGISLL_
double AGISLL;
#else
#define AGISLL  AGIDLL
#endif /*_FREEZE_AGISLL_*/

#ifndef _FREEZE_AGISLW_
double AGISLW;
#else
#define AGISLW  AGIDLW
#endif /*_FREEZE_AGISLW_*/

#ifndef _FREEZE_LAGISL_
double LAGISL;
#else
#define LAGISL  LAGIDL
#endif /*_FREEZE_LAGISL_*/

#ifndef _FREEZE_WAGISL_
double WAGISL;
#else
#define WAGISL  WAGIDL
#endif /*_FREEZE_WAGISL_*/

#ifndef _FREEZE_PAGISL_
double PAGISL;
#else
#define PAGISL  PAGIDL
#endif /*_FREEZE_PAGISL_*/

#ifndef _FREEZE_BGISL_
double BGISL;
#else
#define BGISL  BGIDL
#endif /*_FREEZE_BGISL_*/

#ifndef _FREEZE_LBGISL_
double LBGISL;
#else
#define LBGISL  LBGIDL
#endif /*_FREEZE_LBGISL_*/

#ifndef _FREEZE_WBGISL_
double WBGISL;
#else
#define WBGISL  WBGIDL
#endif /*_FREEZE_WBGISL_*/

#ifndef _FREEZE_PBGISL_
double PBGISL;
#else
#define PBGISL  PBGIDL
#endif /*_FREEZE_PBGISL_*/

#ifndef _FREEZE_CGISL_
double CGISL;
#else
#define CGISL  CGIDL
#endif /*_FREEZE_CGISL_*/

#ifndef _FREEZE_LCGISL_
double LCGISL;
#else
#define LCGISL  LCGIDL
#endif /*_FREEZE_LCGISL_*/

#ifndef _FREEZE_WCGISL_
double WCGISL;
#else
#define WCGISL  WCGIDL
#endif /*_FREEZE_WCGISL_*/

#ifndef _FREEZE_PCGISL_
double PCGISL;
#else
#define PCGISL  PCGIDL
#endif /*_FREEZE_PCGISL_*/

#ifndef _FREEZE_EGISL_
double EGISL;
#else
#define EGISL  EGIDL
#endif /*_FREEZE_EGISL_*/

#ifndef _FREEZE_LEGISL_
double LEGISL;
#else
#define LEGISL  LEGIDL
#endif /*_FREEZE_LEGISL_*/

#ifndef _FREEZE_WEGISL_
double WEGISL;
#else
#define WEGISL  WEGIDL
#endif /*_FREEZE_WEGISL_*/

#ifndef _FREEZE_PEGISL_
double PEGISL;
#else
#define PEGISL  PEGIDL
#endif /*_FREEZE_PEGISL_*/

#ifndef _FREEZE_CF_
double CF;
#else
#define CF  0.0
#endif /*_FREEZE_CF_*/

#ifndef _FREEZE_LCF_
double LCF;
#else
#define LCF  0.0
#endif /*_FREEZE_LCF_*/

#ifndef _FREEZE_WCF_
double WCF;
#else
#define WCF  0.0
#endif /*_FREEZE_WCF_*/

#ifndef _FREEZE_PCF_
double PCF;
#else
#define PCF  0.0
#endif /*_FREEZE_PCF_*/

#ifndef _FREEZE_CFRCOEFF_
double CFRCOEFF;
#else
#define CFRCOEFF  1.0
#endif /*_FREEZE_CFRCOEFF_*/

#ifndef _FREEZE_CGSO_
double CGSO;
#else
#define CGSO  0.0
#endif /*_FREEZE_CGSO_*/

#ifndef _FREEZE_CGDO_
double CGDO;
#else
#define CGDO  0.0
#endif /*_FREEZE_CGDO_*/

#ifndef _FREEZE_CGBO_
double CGBO;
#else
#define CGBO  0.0
#endif /*_FREEZE_CGBO_*/

#ifndef _FREEZE_CGSL_
double CGSL;
#else
#define CGSL  0.0
#endif /*_FREEZE_CGSL_*/

#ifndef _FREEZE_LCGSL_
double LCGSL;
#else
#define LCGSL  0.0
#endif /*_FREEZE_LCGSL_*/

#ifndef _FREEZE_WCGSL_
double WCGSL;
#else
#define WCGSL  0.0
#endif /*_FREEZE_WCGSL_*/

#ifndef _FREEZE_PCGSL_
double PCGSL;
#else
#define PCGSL  0.0
#endif /*_FREEZE_PCGSL_*/

#ifndef _FREEZE_CGDL_
double CGDL;
#else
#define CGDL  0.0
#endif /*_FREEZE_CGDL_*/

#ifndef _FREEZE_LCGDL_
double LCGDL;
#else
#define LCGDL  0.0
#endif /*_FREEZE_LCGDL_*/

#ifndef _FREEZE_WCGDL_
double WCGDL;
#else
#define WCGDL  0.0
#endif /*_FREEZE_WCGDL_*/

#ifndef _FREEZE_PCGDL_
double PCGDL;
#else
#define PCGDL  0.0
#endif /*_FREEZE_PCGDL_*/

#ifndef _FREEZE_CKAPPAS_
double CKAPPAS;
#else
#define CKAPPAS  0.6
#endif /*_FREEZE_CKAPPAS_*/

#ifndef _FREEZE_LCKAPPAS_
double LCKAPPAS;
#else
#define LCKAPPAS  0.0
#endif /*_FREEZE_LCKAPPAS_*/

#ifndef _FREEZE_WCKAPPAS_
double WCKAPPAS;
#else
#define WCKAPPAS  0.0
#endif /*_FREEZE_WCKAPPAS_*/

#ifndef _FREEZE_PCKAPPAS_
double PCKAPPAS;
#else
#define PCKAPPAS  0.0
#endif /*_FREEZE_PCKAPPAS_*/

#ifndef _FREEZE_CKAPPAD_
double CKAPPAD;
#else
#define CKAPPAD  0.6
#endif /*_FREEZE_CKAPPAD_*/

#ifndef _FREEZE_LCKAPPAD_
double LCKAPPAD;
#else
#define LCKAPPAD  0.0
#endif /*_FREEZE_LCKAPPAD_*/

#ifndef _FREEZE_WCKAPPAD_
double WCKAPPAD;
#else
#define WCKAPPAD  0.0
#endif /*_FREEZE_WCKAPPAD_*/

#ifndef _FREEZE_PCKAPPAD_
double PCKAPPAD;
#else
#define PCKAPPAD  0.0
#endif /*_FREEZE_PCKAPPAD_*/

#ifndef _FREEZE_CKAPPAD1_
double CKAPPAD1;
#else
#define CKAPPAD1  1.0e6
#endif /*_FREEZE_CKAPPAD1_*/

#ifndef _FREEZE_CKAPPAD2_
double CKAPPAD2;
#else
#define CKAPPAD2  1.0
#endif /*_FREEZE_CKAPPAD2_*/

#ifndef _FREEZE_CKAPPAS1_
double CKAPPAS1;
#else
#define CKAPPAS1  1.0e6
#endif /*_FREEZE_CKAPPAS1_*/

#ifndef _FREEZE_CKAPPAS2_
double CKAPPAS2;
#else
#define CKAPPAS2  1.0
#endif /*_FREEZE_CKAPPAS2_*/

#ifndef _FREEZE_SPQBACV_
double SPQBACV;
#else
#define SPQBACV  0.1
#endif /*_FREEZE_SPQBACV_*/

#ifndef _FREEZE_DMCG_
double DMCG;
#else
#define DMCG  0.0
#endif /*_FREEZE_DMCG_*/

#ifndef _FREEZE_DMCI_
double DMCI;
#else
#define DMCI  DMCG
#endif /*_FREEZE_DMCI_*/

#ifndef _FREEZE_DMDG_
double DMDG;
#else
#define DMDG  0.0
#endif /*_FREEZE_DMDG_*/

#ifndef _FREEZE_DMCGT_
double DMCGT;
#else
#define DMCGT  0.0
#endif /*_FREEZE_DMCGT_*/

#ifndef _FREEZE_XGL_
double XGL;
#else
#define XGL  0.0
#endif /*_FREEZE_XGL_*/

#ifndef _FREEZE_RSHG_
double RSHG;
#else
#define RSHG  0.1
#endif /*_FREEZE_RSHG_*/

#ifndef _FREEZE_CJS_
double CJS;
#else
#define CJS  5.0e-4
#endif /*_FREEZE_CJS_*/

#ifndef _FREEZE_CJD_
double CJD;
#else
#define CJD  CJS
#endif /*_FREEZE_CJD_*/

#ifndef _FREEZE_CJSWS_
double CJSWS;
#else
#define CJSWS  5.0e-10
#endif /*_FREEZE_CJSWS_*/

#ifndef _FREEZE_CJSWD_
double CJSWD;
#else
#define CJSWD  CJSWS
#endif /*_FREEZE_CJSWD_*/

#ifndef _FREEZE_CJSWGS_
double CJSWGS;
#else
#define CJSWGS  0.0
#endif /*_FREEZE_CJSWGS_*/

#ifndef _FREEZE_CJSWGD_
double CJSWGD;
#else
#define CJSWGD  CJSWGS
#endif /*_FREEZE_CJSWGD_*/

#ifndef _FREEZE_PBS_
double PBS;
#else
#define PBS  1.0
#endif /*_FREEZE_PBS_*/

#ifndef _FREEZE_PBD_
double PBD;
#else
#define PBD  PBS
#endif /*_FREEZE_PBD_*/

#ifndef _FREEZE_PBSWS_
double PBSWS;
#else
#define PBSWS  1.0
#endif /*_FREEZE_PBSWS_*/

#ifndef _FREEZE_PBSWD_
double PBSWD;
#else
#define PBSWD  PBSWS
#endif /*_FREEZE_PBSWD_*/

#ifndef _FREEZE_PBSWGS_
double PBSWGS;
#else
#define PBSWGS  PBSWS
#endif /*_FREEZE_PBSWGS_*/

#ifndef _FREEZE_PBSWGD_
double PBSWGD;
#else
#define PBSWGD  PBSWGS
#endif /*_FREEZE_PBSWGD_*/

#ifndef _FREEZE_MJS_
double MJS;
#else
#define MJS  0.5
#endif /*_FREEZE_MJS_*/

#ifndef _FREEZE_MJD_
double MJD;
#else
#define MJD  MJS
#endif /*_FREEZE_MJD_*/

#ifndef _FREEZE_MJSWS_
double MJSWS;
#else
#define MJSWS  0.33
#endif /*_FREEZE_MJSWS_*/

#ifndef _FREEZE_MJSWD_
double MJSWD;
#else
#define MJSWD  MJSWS
#endif /*_FREEZE_MJSWD_*/

#ifndef _FREEZE_MJSWGS_
double MJSWGS;
#else
#define MJSWGS  MJSWS
#endif /*_FREEZE_MJSWGS_*/

#ifndef _FREEZE_MJSWGD_
double MJSWGD;
#else
#define MJSWGD  MJSWGS
#endif /*_FREEZE_MJSWGD_*/

#ifndef _FREEZE_JSS_
double JSS;
#else
#define JSS  1.0e-4
#endif /*_FREEZE_JSS_*/

#ifndef _FREEZE_JSD_
double JSD;
#else
#define JSD  JSS
#endif /*_FREEZE_JSD_*/

#ifndef _FREEZE_JSWS_
double JSWS;
#else
#define JSWS  0.0
#endif /*_FREEZE_JSWS_*/

#ifndef _FREEZE_JSWD_
double JSWD;
#else
#define JSWD  JSWS
#endif /*_FREEZE_JSWD_*/

#ifndef _FREEZE_JSWGS_
double JSWGS;
#else
#define JSWGS  0.0
#endif /*_FREEZE_JSWGS_*/

#ifndef _FREEZE_JSWGD_
double JSWGD;
#else
#define JSWGD  JSWGS
#endif /*_FREEZE_JSWGD_*/

#ifndef _FREEZE_NJS_
double NJS;
#else
#define NJS  1.0
#endif /*_FREEZE_NJS_*/

#ifndef _FREEZE_NJD_
double NJD;
#else
#define NJD  NJS
#endif /*_FREEZE_NJD_*/

#ifndef _FREEZE_IJTHSFWD_
double IJTHSFWD;
#else
#define IJTHSFWD  0.1
#endif /*_FREEZE_IJTHSFWD_*/

#ifndef _FREEZE_IJTHDFWD_
double IJTHDFWD;
#else
#define IJTHDFWD  IJTHSFWD
#endif /*_FREEZE_IJTHDFWD_*/

#ifndef _FREEZE_IJTHSREV_
double IJTHSREV;
#else
#define IJTHSREV  0.1
#endif /*_FREEZE_IJTHSREV_*/

#ifndef _FREEZE_IJTHDREV_
double IJTHDREV;
#else
#define IJTHDREV  IJTHSREV
#endif /*_FREEZE_IJTHDREV_*/

#ifndef _FREEZE_BVS_
double BVS;
#else
#define BVS  10.0
#endif /*_FREEZE_BVS_*/

#ifndef _FREEZE_BVD_
double BVD;
#else
#define BVD  BVS
#endif /*_FREEZE_BVD_*/

#ifndef _FREEZE_XJBVS_
double XJBVS;
#else
#define XJBVS  1.0
#endif /*_FREEZE_XJBVS_*/

#ifndef _FREEZE_XJBVD_
double XJBVD;
#else
#define XJBVD  XJBVS
#endif /*_FREEZE_XJBVD_*/

#ifndef _FREEZE_JTSS_
double JTSS;
#else
#define JTSS  0.0
#endif /*_FREEZE_JTSS_*/

#ifndef _FREEZE_JTSD_
double JTSD;
#else
#define JTSD  JTSS
#endif /*_FREEZE_JTSD_*/

#ifndef _FREEZE_JTSSWS_
double JTSSWS;
#else
#define JTSSWS  0.0
#endif /*_FREEZE_JTSSWS_*/

#ifndef _FREEZE_JTSSWD_
double JTSSWD;
#else
#define JTSSWD  JTSSWS
#endif /*_FREEZE_JTSSWD_*/

#ifndef _FREEZE_JTSSWGS_
double JTSSWGS;
#else
#define JTSSWGS  0.0
#endif /*_FREEZE_JTSSWGS_*/

#ifndef _FREEZE_JTSSWGD_
double JTSSWGD;
#else
#define JTSSWGD  JTSSWGS
#endif /*_FREEZE_JTSSWGD_*/

#ifndef _FREEZE_JTWEFF_
double JTWEFF;
#else
#define JTWEFF  0.0
#endif /*_FREEZE_JTWEFF_*/

#ifndef _FREEZE_NJTS_
double NJTS;
#else
#define NJTS  20.0
#endif /*_FREEZE_NJTS_*/

#ifndef _FREEZE_NJTSD_
double NJTSD;
#else
#define NJTSD  NJTS
#endif /*_FREEZE_NJTSD_*/

#ifndef _FREEZE_NJTSSW_
double NJTSSW;
#else
#define NJTSSW  20.0
#endif /*_FREEZE_NJTSSW_*/

#ifndef _FREEZE_NJTSSWD_
double NJTSSWD;
#else
#define NJTSSWD  NJTSSW
#endif /*_FREEZE_NJTSSWD_*/

#ifndef _FREEZE_NJTSSWG_
double NJTSSWG;
#else
#define NJTSSWG  20.0
#endif /*_FREEZE_NJTSSWG_*/

#ifndef _FREEZE_NJTSSWGD_
double NJTSSWGD;
#else
#define NJTSSWGD  NJTSSWG
#endif /*_FREEZE_NJTSSWGD_*/

#ifndef _FREEZE_VTSS_
double VTSS;
#else
#define VTSS  10.0
#endif /*_FREEZE_VTSS_*/

#ifndef _FREEZE_VTSD_
double VTSD;
#else
#define VTSD  VTSS
#endif /*_FREEZE_VTSD_*/

#ifndef _FREEZE_VTSSWS_
double VTSSWS;
#else
#define VTSSWS  10.0
#endif /*_FREEZE_VTSSWS_*/

#ifndef _FREEZE_VTSSWD_
double VTSSWD;
#else
#define VTSSWD  VTSSWS
#endif /*_FREEZE_VTSSWD_*/

#ifndef _FREEZE_VTSSWGS_
double VTSSWGS;
#else
#define VTSSWGS  10.0
#endif /*_FREEZE_VTSSWGS_*/

#ifndef _FREEZE_VTSSWGD_
double VTSSWGD;
#else
#define VTSSWGD  VTSSWGS
#endif /*_FREEZE_VTSSWGD_*/

#ifndef _FREEZE_XRCRG1_
double XRCRG1;
#else
#define XRCRG1  12.0
#endif /*_FREEZE_XRCRG1_*/

#ifndef _FREEZE_XRCRG2_
double XRCRG2;
#else
#define XRCRG2  1.0
#endif /*_FREEZE_XRCRG2_*/

#ifndef _FREEZE_GBMIN_
double GBMIN;
#else
#define GBMIN  1.0e-12
#endif /*_FREEZE_GBMIN_*/

#ifndef _FREEZE_RBPS0_
double RBPS0;
#else
#define RBPS0  50.0
#endif /*_FREEZE_RBPS0_*/

#ifndef _FREEZE_RBPSL_
double RBPSL;
#else
#define RBPSL  0.0
#endif /*_FREEZE_RBPSL_*/

#ifndef _FREEZE_RBPSW_
double RBPSW;
#else
#define RBPSW  0.0
#endif /*_FREEZE_RBPSW_*/

#ifndef _FREEZE_RBPSNF_
double RBPSNF;
#else
#define RBPSNF  0.0
#endif /*_FREEZE_RBPSNF_*/

#ifndef _FREEZE_RBPD0_
double RBPD0;
#else
#define RBPD0  50.0
#endif /*_FREEZE_RBPD0_*/

#ifndef _FREEZE_RBPDL_
double RBPDL;
#else
#define RBPDL  0.0
#endif /*_FREEZE_RBPDL_*/

#ifndef _FREEZE_RBPDW_
double RBPDW;
#else
#define RBPDW  0.0
#endif /*_FREEZE_RBPDW_*/

#ifndef _FREEZE_RBPDNF_
double RBPDNF;
#else
#define RBPDNF  0.0
#endif /*_FREEZE_RBPDNF_*/

#ifndef _FREEZE_RBPBX0_
double RBPBX0;
#else
#define RBPBX0  100.0
#endif /*_FREEZE_RBPBX0_*/

#ifndef _FREEZE_RBPBXL_
double RBPBXL;
#else
#define RBPBXL  0.0
#endif /*_FREEZE_RBPBXL_*/

#ifndef _FREEZE_RBPBXW_
double RBPBXW;
#else
#define RBPBXW  0.0
#endif /*_FREEZE_RBPBXW_*/

#ifndef _FREEZE_RBPBXNF_
double RBPBXNF;
#else
#define RBPBXNF  0.0
#endif /*_FREEZE_RBPBXNF_*/

#ifndef _FREEZE_RBPBY0_
double RBPBY0;
#else
#define RBPBY0  100.0
#endif /*_FREEZE_RBPBY0_*/

#ifndef _FREEZE_RBPBYL_
double RBPBYL;
#else
#define RBPBYL  0.0
#endif /*_FREEZE_RBPBYL_*/

#ifndef _FREEZE_RBPBYW_
double RBPBYW;
#else
#define RBPBYW  0.0
#endif /*_FREEZE_RBPBYW_*/

#ifndef _FREEZE_RBPBYNF_
double RBPBYNF;
#else
#define RBPBYNF  0.0
#endif /*_FREEZE_RBPBYNF_*/

#ifndef _FREEZE_RBSBX0_
double RBSBX0;
#else
#define RBSBX0  100.0
#endif /*_FREEZE_RBSBX0_*/

#ifndef _FREEZE_RBSBY0_
double RBSBY0;
#else
#define RBSBY0  100.0
#endif /*_FREEZE_RBSBY0_*/

#ifndef _FREEZE_RBDBX0_
double RBDBX0;
#else
#define RBDBX0  100.0
#endif /*_FREEZE_RBDBX0_*/

#ifndef _FREEZE_RBDBY0_
double RBDBY0;
#else
#define RBDBY0  100.0
#endif /*_FREEZE_RBDBY0_*/

#ifndef _FREEZE_RBSDBXL_
double RBSDBXL;
#else
#define RBSDBXL  0.0
#endif /*_FREEZE_RBSDBXL_*/

#ifndef _FREEZE_RBSDBXW_
double RBSDBXW;
#else
#define RBSDBXW  0.0
#endif /*_FREEZE_RBSDBXW_*/

#ifndef _FREEZE_RBSDBXNF_
double RBSDBXNF;
#else
#define RBSDBXNF  0.0
#endif /*_FREEZE_RBSDBXNF_*/

#ifndef _FREEZE_RBSDBYL_
double RBSDBYL;
#else
#define RBSDBYL  0.0
#endif /*_FREEZE_RBSDBYL_*/

#ifndef _FREEZE_RBSDBYW_
double RBSDBYW;
#else
#define RBSDBYW  0.0
#endif /*_FREEZE_RBSDBYW_*/

#ifndef _FREEZE_RBSDBYNF_
double RBSDBYNF;
#else
#define RBSDBYNF  0.0
#endif /*_FREEZE_RBSDBYNF_*/

#ifndef _FREEZE_EF_
double EF;
#else
#define EF  1.0
#endif /*_FREEZE_EF_*/

#ifndef _FREEZE_EM_
double EM;
#else
#define EM  4.1e7
#endif /*_FREEZE_EM_*/

#ifndef _FREEZE_NOIA_
double NOIA;
#else
#define NOIA  6.250e40
#endif /*_FREEZE_NOIA_*/

#ifndef _FREEZE_NOIA3_
double NOIA3;
#else
#define NOIA3  0
#endif /*_FREEZE_NOIA3_*/

#ifndef _FREEZE_LNOIA3_
double LNOIA3;
#else
#define LNOIA3  0.0
#endif /*_FREEZE_LNOIA3_*/

#ifndef _FREEZE_WNOIA3_
double WNOIA3;
#else
#define WNOIA3  0.0
#endif /*_FREEZE_WNOIA3_*/

#ifndef _FREEZE_PNOIA3_
double PNOIA3;
#else
#define PNOIA3  0.0
#endif /*_FREEZE_PNOIA3_*/

#ifndef _FREEZE_MPOWER_
double MPOWER;
#else
#define MPOWER  1.2
#endif /*_FREEZE_MPOWER_*/

#ifndef _FREEZE_LMPOWER_
double LMPOWER;
#else
#define LMPOWER  0.0
#endif /*_FREEZE_LMPOWER_*/

#ifndef _FREEZE_WMPOWER_
double WMPOWER;
#else
#define WMPOWER  0.0
#endif /*_FREEZE_WMPOWER_*/

#ifndef _FREEZE_PMPOWER_
double PMPOWER;
#else
#define PMPOWER  0.0
#endif /*_FREEZE_PMPOWER_*/

#ifndef _FREEZE_QSREF_
double QSREF;
#else
#define QSREF  50m
#endif /*_FREEZE_QSREF_*/

#ifndef _FREEZE_LQSREF_
double LQSREF;
#else
#define LQSREF  0.0
#endif /*_FREEZE_LQSREF_*/

#ifndef _FREEZE_WQSREF_
double WQSREF;
#else
#define WQSREF  0.0
#endif /*_FREEZE_WQSREF_*/

#ifndef _FREEZE_PQSREF_
double PQSREF;
#else
#define PQSREF  0.0
#endif /*_FREEZE_PQSREF_*/

#ifndef _FREEZE_SPFN_
double SPFN;
#else
#define SPFN  2
#endif /*_FREEZE_SPFN_*/

#ifndef _FREEZE_NOIB_
double NOIB;
#else
#define NOIB  3.125e25
#endif /*_FREEZE_NOIB_*/

#ifndef _FREEZE_NOIC_
double NOIC;
#else
#define NOIC  8.750e8
#endif /*_FREEZE_NOIC_*/

#ifndef _FREEZE_LINTNOI_
double LINTNOI;
#else
#define LINTNOI  0.0
#endif /*_FREEZE_LINTNOI_*/

#ifndef _FREEZE_NOIA1_
double NOIA1;
#else
#define NOIA1  0.0
#endif /*_FREEZE_NOIA1_*/

#ifndef _FREEZE_NOIAX_
double NOIAX;
#else
#define NOIAX  1.0
#endif /*_FREEZE_NOIAX_*/

#ifndef _FREEZE_BFNS_
double BFNS;
#else
#define BFNS  1.0
#endif /*_FREEZE_BFNS_*/

#ifndef _FREEZE_BFND_
double BFND;
#else
#define BFND  1.0
#endif /*_FREEZE_BFND_*/

#ifndef _FREEZE_KFNS_
double KFNS;
#else
#define KFNS  0.0
#endif /*_FREEZE_KFNS_*/

#ifndef _FREEZE_KFND_
double KFND;
#else
#define KFND  0.0
#endif /*_FREEZE_KFND_*/

#ifndef _FREEZE_AFNS_
double AFNS;
#else
#define AFNS  2.0
#endif /*_FREEZE_AFNS_*/

#ifndef _FREEZE_AFND_
double AFND;
#else
#define AFND  2.0
#endif /*_FREEZE_AFND_*/

#ifndef _FREEZE_NTNOI_
double NTNOI;
#else
#define NTNOI  1.0
#endif /*_FREEZE_NTNOI_*/

#ifndef _FREEZE_RNOIA_
double RNOIA;
#else
#define RNOIA  0.577
#endif /*_FREEZE_RNOIA_*/

#ifndef _FREEZE_RNOIB_
double RNOIB;
#else
#define RNOIB  0.5164
#endif /*_FREEZE_RNOIB_*/

#ifndef _FREEZE_RNOIC_
double RNOIC;
#else
#define RNOIC  0.395
#endif /*_FREEZE_RNOIC_*/

#ifndef _FREEZE_TNOIA_
double TNOIA;
#else
#define TNOIA  1.5
#endif /*_FREEZE_TNOIA_*/

#ifndef _FREEZE_TNOIB_
double TNOIB;
#else
#define TNOIB  3.5
#endif /*_FREEZE_TNOIB_*/

#ifndef _FREEZE_TNOIC_
double TNOIC;
#else
#define TNOIC  0.0
#endif /*_FREEZE_TNOIC_*/

#ifndef _FREEZE_BINUNIT_
int BINUNIT;
#else
#define BINUNIT  1
#endif /*_FREEZE_BINUNIT_*/

#ifndef _FREEZE_DLBIN_
double DLBIN;
#else
#define DLBIN  0.0
#endif /*_FREEZE_DLBIN_*/

#ifndef _FREEZE_DWBIN_
double DWBIN;
#else
#define DWBIN  0.0
#endif /*_FREEZE_DWBIN_*/

#ifndef _FREEZE_TNOM_
double TNOM;
#else
#define TNOM  27.0
#endif /*_FREEZE_TNOM_*/

#ifndef _FREEZE_TBGASUB_
double TBGASUB;
#else
#define TBGASUB  4.73e-4
#endif /*_FREEZE_TBGASUB_*/

#ifndef _FREEZE_TBGBSUB_
double TBGBSUB;
#else
#define TBGBSUB  636.0
#endif /*_FREEZE_TBGBSUB_*/

#ifndef _FREEZE_TNFACTOR_
double TNFACTOR;
#else
#define TNFACTOR  0.0
#endif /*_FREEZE_TNFACTOR_*/

#ifndef _FREEZE_UTE_
double UTE;
#else
#define UTE  -1.5
#endif /*_FREEZE_UTE_*/

#ifndef _FREEZE_LUTE_
double LUTE;
#else
#define LUTE  0.0
#endif /*_FREEZE_LUTE_*/

#ifndef _FREEZE_WUTE_
double WUTE;
#else
#define WUTE  0.0
#endif /*_FREEZE_WUTE_*/

#ifndef _FREEZE_PUTE_
double PUTE;
#else
#define PUTE  0.0
#endif /*_FREEZE_PUTE_*/

#ifndef _FREEZE_UTEL_
double UTEL;
#else
#define UTEL  0.0
#endif /*_FREEZE_UTEL_*/

#ifndef _FREEZE_UA1_
double UA1;
#else
#define UA1  1.0e-3
#endif /*_FREEZE_UA1_*/

#ifndef _FREEZE_LUA1_
double LUA1;
#else
#define LUA1  0.0
#endif /*_FREEZE_LUA1_*/

#ifndef _FREEZE_WUA1_
double WUA1;
#else
#define WUA1  0.0
#endif /*_FREEZE_WUA1_*/

#ifndef _FREEZE_PUA1_
double PUA1;
#else
#define PUA1  0.0
#endif /*_FREEZE_PUA1_*/

#ifndef _FREEZE_UA1L_
double UA1L;
#else
#define UA1L  0.0
#endif /*_FREEZE_UA1L_*/

#ifndef _FREEZE_UC1_
double UC1;
#else
#define UC1  0.056e-9
#endif /*_FREEZE_UC1_*/

#ifndef _FREEZE_LUC1_
double LUC1;
#else
#define LUC1  0.0
#endif /*_FREEZE_LUC1_*/

#ifndef _FREEZE_WUC1_
double WUC1;
#else
#define WUC1  0.0
#endif /*_FREEZE_WUC1_*/

#ifndef _FREEZE_PUC1_
double PUC1;
#else
#define PUC1  0.0
#endif /*_FREEZE_PUC1_*/

#ifndef _FREEZE_UD1_
double UD1;
#else
#define UD1  0.0
#endif /*_FREEZE_UD1_*/

#ifndef _FREEZE_LUD1_
double LUD1;
#else
#define LUD1  0.0
#endif /*_FREEZE_LUD1_*/

#ifndef _FREEZE_WUD1_
double WUD1;
#else
#define WUD1  0.0
#endif /*_FREEZE_WUD1_*/

#ifndef _FREEZE_PUD1_
double PUD1;
#else
#define PUD1  0.0
#endif /*_FREEZE_PUD1_*/

#ifndef _FREEZE_UD1L_
double UD1L;
#else
#define UD1L  0.0
#endif /*_FREEZE_UD1L_*/

#ifndef _FREEZE_EU1_
double EU1;
#else
#define EU1  0.0
#endif /*_FREEZE_EU1_*/

#ifndef _FREEZE_LEU1_
double LEU1;
#else
#define LEU1  0.0
#endif /*_FREEZE_LEU1_*/

#ifndef _FREEZE_WEU1_
double WEU1;
#else
#define WEU1  0.0
#endif /*_FREEZE_WEU1_*/

#ifndef _FREEZE_PEU1_
double PEU1;
#else
#define PEU1  0.0
#endif /*_FREEZE_PEU1_*/

#ifndef _FREEZE_UCSTE_
double UCSTE;
#else
#define UCSTE  -4.775e-3
#endif /*_FREEZE_UCSTE_*/

#ifndef _FREEZE_LUCSTE_
double LUCSTE;
#else
#define LUCSTE  0.0
#endif /*_FREEZE_LUCSTE_*/

#ifndef _FREEZE_WUCSTE_
double WUCSTE;
#else
#define WUCSTE  0.0
#endif /*_FREEZE_WUCSTE_*/

#ifndef _FREEZE_PUCSTE_
double PUCSTE;
#else
#define PUCSTE  0.0
#endif /*_FREEZE_PUCSTE_*/

#ifndef _FREEZE_TETA0_
double TETA0;
#else
#define TETA0  0.0
#endif /*_FREEZE_TETA0_*/

#ifndef _FREEZE_PRT_
double PRT;
#else
#define PRT  0.0
#endif /*_FREEZE_PRT_*/

#ifndef _FREEZE_LPRT_
double LPRT;
#else
#define LPRT  0.0
#endif /*_FREEZE_LPRT_*/

#ifndef _FREEZE_WPRT_
double WPRT;
#else
#define WPRT  0.0
#endif /*_FREEZE_WPRT_*/

#ifndef _FREEZE_PPRT_
double PPRT;
#else
#define PPRT  0.0
#endif /*_FREEZE_PPRT_*/

#ifndef _FREEZE_AT_
double AT;
#else
#define AT  -1.56e-3
#endif /*_FREEZE_AT_*/

#ifndef _FREEZE_LAT_
double LAT;
#else
#define LAT  0.0
#endif /*_FREEZE_LAT_*/

#ifndef _FREEZE_WAT_
double WAT;
#else
#define WAT  0.0
#endif /*_FREEZE_WAT_*/

#ifndef _FREEZE_PAT_
double PAT;
#else
#define PAT  0.0
#endif /*_FREEZE_PAT_*/

#ifndef _FREEZE_ATL_
double ATL;
#else
#define ATL  0.0
#endif /*_FREEZE_ATL_*/

#ifndef _FREEZE_TDELTA_
double TDELTA;
#else
#define TDELTA  0.0
#endif /*_FREEZE_TDELTA_*/

#ifndef _FREEZE_PTWGT_
double PTWGT;
#else
#define PTWGT  0.0
#endif /*_FREEZE_PTWGT_*/

#ifndef _FREEZE_LPTWGT_
double LPTWGT;
#else
#define LPTWGT  0.0
#endif /*_FREEZE_LPTWGT_*/

#ifndef _FREEZE_WPTWGT_
double WPTWGT;
#else
#define WPTWGT  0.0
#endif /*_FREEZE_WPTWGT_*/

#ifndef _FREEZE_PPTWGT_
double PPTWGT;
#else
#define PPTWGT  0.0
#endif /*_FREEZE_PPTWGT_*/

#ifndef _FREEZE_PTWGTL_
double PTWGTL;
#else
#define PTWGTL  0.0
#endif /*_FREEZE_PTWGTL_*/

#ifndef _FREEZE_KT1_
double KT1;
#else
#define KT1  -0.11
#endif /*_FREEZE_KT1_*/

#ifndef _FREEZE_KT1EXP_
double KT1EXP;
#else
#define KT1EXP  1.0
#endif /*_FREEZE_KT1EXP_*/

#ifndef _FREEZE_KT1L_
double KT1L;
#else
#define KT1L  0.0
#endif /*_FREEZE_KT1L_*/

#ifndef _FREEZE_LKT1_
double LKT1;
#else
#define LKT1  0.0
#endif /*_FREEZE_LKT1_*/

#ifndef _FREEZE_WKT1_
double WKT1;
#else
#define WKT1  0.0
#endif /*_FREEZE_WKT1_*/

#ifndef _FREEZE_PKT1_
double PKT1;
#else
#define PKT1  0.0
#endif /*_FREEZE_PKT1_*/

#ifndef _FREEZE_KT2_
double KT2;
#else
#define KT2  0.022
#endif /*_FREEZE_KT2_*/

#ifndef _FREEZE_LKT2_
double LKT2;
#else
#define LKT2  0.0
#endif /*_FREEZE_LKT2_*/

#ifndef _FREEZE_WKT2_
double WKT2;
#else
#define WKT2  0.0
#endif /*_FREEZE_WKT2_*/

#ifndef _FREEZE_PKT2_
double PKT2;
#else
#define PKT2  0.0
#endif /*_FREEZE_PKT2_*/

#ifndef _FREEZE_IIT_
double IIT;
#else
#define IIT  0.0
#endif /*_FREEZE_IIT_*/

#ifndef _FREEZE_LIIT_
double LIIT;
#else
#define LIIT  0.0
#endif /*_FREEZE_LIIT_*/

#ifndef _FREEZE_WIIT_
double WIIT;
#else
#define WIIT  0.0
#endif /*_FREEZE_WIIT_*/

#ifndef _FREEZE_PIIT_
double PIIT;
#else
#define PIIT  0.0
#endif /*_FREEZE_PIIT_*/

#ifndef _FREEZE_IGT_
double IGT;
#else
#define IGT  2.5
#endif /*_FREEZE_IGT_*/

#ifndef _FREEZE_LIGT_
double LIGT;
#else
#define LIGT  0.0
#endif /*_FREEZE_LIGT_*/

#ifndef _FREEZE_WIGT_
double WIGT;
#else
#define WIGT  0.0
#endif /*_FREEZE_WIGT_*/

#ifndef _FREEZE_PIGT_
double PIGT;
#else
#define PIGT  0.0
#endif /*_FREEZE_PIGT_*/

#ifndef _FREEZE_TGIDL_
double TGIDL;
#else
#define TGIDL  0.0
#endif /*_FREEZE_TGIDL_*/

#ifndef _FREEZE_LTGIDL_
double LTGIDL;
#else
#define LTGIDL  0.0
#endif /*_FREEZE_LTGIDL_*/

#ifndef _FREEZE_WTGIDL_
double WTGIDL;
#else
#define WTGIDL  0.0
#endif /*_FREEZE_WTGIDL_*/

#ifndef _FREEZE_PTGIDL_
double PTGIDL;
#else
#define PTGIDL  0.0
#endif /*_FREEZE_PTGIDL_*/

#ifndef _FREEZE_TCJ_
double TCJ;
#else
#define TCJ  0.0
#endif /*_FREEZE_TCJ_*/

#ifndef _FREEZE_TCJSW_
double TCJSW;
#else
#define TCJSW  0.0
#endif /*_FREEZE_TCJSW_*/

#ifndef _FREEZE_TCJSWG_
double TCJSWG;
#else
#define TCJSWG  0.0
#endif /*_FREEZE_TCJSWG_*/

#ifndef _FREEZE_TPB_
double TPB;
#else
#define TPB  0.0
#endif /*_FREEZE_TPB_*/

#ifndef _FREEZE_TPBSW_
double TPBSW;
#else
#define TPBSW  0.0
#endif /*_FREEZE_TPBSW_*/

#ifndef _FREEZE_TPBSWG_
double TPBSWG;
#else
#define TPBSWG  0.0
#endif /*_FREEZE_TPBSWG_*/

#ifndef _FREEZE_XTIS_
double XTIS;
#else
#define XTIS  3.0
#endif /*_FREEZE_XTIS_*/

#ifndef _FREEZE_XTID_
double XTID;
#else
#define XTID  XTIS
#endif /*_FREEZE_XTID_*/

#ifndef _FREEZE_XTSS_
double XTSS;
#else
#define XTSS  0.02
#endif /*_FREEZE_XTSS_*/

#ifndef _FREEZE_XTSD_
double XTSD;
#else
#define XTSD  XTSS
#endif /*_FREEZE_XTSD_*/

#ifndef _FREEZE_XTSSWS_
double XTSSWS;
#else
#define XTSSWS  0.02
#endif /*_FREEZE_XTSSWS_*/

#ifndef _FREEZE_XTSSWD_
double XTSSWD;
#else
#define XTSSWD  XTSSWS
#endif /*_FREEZE_XTSSWD_*/

#ifndef _FREEZE_XTSSWGS_
double XTSSWGS;
#else
#define XTSSWGS  0.02
#endif /*_FREEZE_XTSSWGS_*/

#ifndef _FREEZE_XTSSWGD_
double XTSSWGD;
#else
#define XTSSWGD  XTSSWGS
#endif /*_FREEZE_XTSSWGD_*/

#ifndef _FREEZE_TNJTS_
double TNJTS;
#else
#define TNJTS  0.0
#endif /*_FREEZE_TNJTS_*/

#ifndef _FREEZE_TNJTSD_
double TNJTSD;
#else
#define TNJTSD  TNJTS
#endif /*_FREEZE_TNJTSD_*/

#ifndef _FREEZE_TNJTSSW_
double TNJTSSW;
#else
#define TNJTSSW  0.0
#endif /*_FREEZE_TNJTSSW_*/

#ifndef _FREEZE_TNJTSSWD_
double TNJTSSWD;
#else
#define TNJTSSWD  TNJTSSW
#endif /*_FREEZE_TNJTSSWD_*/

#ifndef _FREEZE_TNJTSSWG_
double TNJTSSWG;
#else
#define TNJTSSWG  0.0
#endif /*_FREEZE_TNJTSSWG_*/

#ifndef _FREEZE_TNJTSSWGD_
double TNJTSSWGD;
#else
#define TNJTSSWGD  TNJTSSWG
#endif /*_FREEZE_TNJTSSWGD_*/

#ifndef _FREEZE_RTH0_
double RTH0;
#else
#define RTH0  0.0
#endif /*_FREEZE_RTH0_*/

#ifndef _FREEZE_CTH0_
double CTH0;
#else
#define CTH0  1.0e-5
#endif /*_FREEZE_CTH0_*/

#ifndef _FREEZE_WTH0_
double WTH0;
#else
#define WTH0  0.0
#endif /*_FREEZE_WTH0_*/

#ifndef _FREEZE_SAREF_
double SAREF;
#else
#define SAREF  1.0e-6
#endif /*_FREEZE_SAREF_*/

#ifndef _FREEZE_SBREF_
double SBREF;
#else
#define SBREF  1.0e-6
#endif /*_FREEZE_SBREF_*/

#ifndef _FREEZE_WLOD_
double WLOD;
#else
#define WLOD  0.0
#endif /*_FREEZE_WLOD_*/

#ifndef _FREEZE_KU0_
double KU0;
#else
#define KU0  0.0
#endif /*_FREEZE_KU0_*/

#ifndef _FREEZE_KVSAT_
double KVSAT;
#else
#define KVSAT  0.0
#endif /*_FREEZE_KVSAT_*/

#ifndef _FREEZE_TKU0_
double TKU0;
#else
#define TKU0  0.0
#endif /*_FREEZE_TKU0_*/

#ifndef _FREEZE_LKU0_
double LKU0;
#else
#define LKU0  0.0
#endif /*_FREEZE_LKU0_*/

#ifndef _FREEZE_WKU0_
double WKU0;
#else
#define WKU0  0.0
#endif /*_FREEZE_WKU0_*/

#ifndef _FREEZE_PKU0_
double PKU0;
#else
#define PKU0  0.0
#endif /*_FREEZE_PKU0_*/

#ifndef _FREEZE_LLODKU0_
double LLODKU0;
#else
#define LLODKU0  0.0
#endif /*_FREEZE_LLODKU0_*/

#ifndef _FREEZE_WLODKU0_
double WLODKU0;
#else
#define WLODKU0  0.0
#endif /*_FREEZE_WLODKU0_*/

#ifndef _FREEZE_KVTH0_
double KVTH0;
#else
#define KVTH0  0.0
#endif /*_FREEZE_KVTH0_*/

#ifndef _FREEZE_LKVTH0_
double LKVTH0;
#else
#define LKVTH0  0.0
#endif /*_FREEZE_LKVTH0_*/

#ifndef _FREEZE_WKVTH0_
double WKVTH0;
#else
#define WKVTH0  0.0
#endif /*_FREEZE_WKVTH0_*/

#ifndef _FREEZE_PKVTH0_
double PKVTH0;
#else
#define PKVTH0  0.0
#endif /*_FREEZE_PKVTH0_*/

#ifndef _FREEZE_LLODVTH_
double LLODVTH;
#else
#define LLODVTH  0.0
#endif /*_FREEZE_LLODVTH_*/

#ifndef _FREEZE_WLODVTH_
double WLODVTH;
#else
#define WLODVTH  0.0
#endif /*_FREEZE_WLODVTH_*/

#ifndef _FREEZE_STK2_
double STK2;
#else
#define STK2  0.0
#endif /*_FREEZE_STK2_*/

#ifndef _FREEZE_LODK2_
double LODK2;
#else
#define LODK2  0.0
#endif /*_FREEZE_LODK2_*/

#ifndef _FREEZE_STETA0_
double STETA0;
#else
#define STETA0  0.0
#endif /*_FREEZE_STETA0_*/

#ifndef _FREEZE_LODETA0_
double LODETA0;
#else
#define LODETA0  0.0
#endif /*_FREEZE_LODETA0_*/

#ifndef _FREEZE_WEB_
double WEB;
#else
#define WEB  0.0
#endif /*_FREEZE_WEB_*/

#ifndef _FREEZE_WEC_
double WEC;
#else
#define WEC  0.0
#endif /*_FREEZE_WEC_*/

#ifndef _FREEZE_KVTH0WE_
double KVTH0WE;
#else
#define KVTH0WE  0.0
#endif /*_FREEZE_KVTH0WE_*/

#ifndef _FREEZE_LKVTH0WE_
double LKVTH0WE;
#else
#define LKVTH0WE  0.0
#endif /*_FREEZE_LKVTH0WE_*/

#ifndef _FREEZE_WKVTH0WE_
double WKVTH0WE;
#else
#define WKVTH0WE  0.0
#endif /*_FREEZE_WKVTH0WE_*/

#ifndef _FREEZE_PKVTH0WE_
double PKVTH0WE;
#else
#define PKVTH0WE  0.0
#endif /*_FREEZE_PKVTH0WE_*/

#ifndef _FREEZE_K2WE_
double K2WE;
#else
#define K2WE  0.0
#endif /*_FREEZE_K2WE_*/

#ifndef _FREEZE_LK2WE_
double LK2WE;
#else
#define LK2WE  0.0
#endif /*_FREEZE_LK2WE_*/

#ifndef _FREEZE_WK2WE_
double WK2WE;
#else
#define WK2WE  0.0
#endif /*_FREEZE_WK2WE_*/

#ifndef _FREEZE_PK2WE_
double PK2WE;
#else
#define PK2WE  0.0
#endif /*_FREEZE_PK2WE_*/

#ifndef _FREEZE_KU0WE_
double KU0WE;
#else
#define KU0WE  0.0
#endif /*_FREEZE_KU0WE_*/

#ifndef _FREEZE_LKU0WE_
double LKU0WE;
#else
#define LKU0WE  0.0
#endif /*_FREEZE_LKU0WE_*/

#ifndef _FREEZE_WKU0WE_
double WKU0WE;
#else
#define WKU0WE  0.0
#endif /*_FREEZE_WKU0WE_*/

#ifndef _FREEZE_PKU0WE_
double PKU0WE;
#else
#define PKU0WE  0.0
#endif /*_FREEZE_PKU0WE_*/

#ifndef _FREEZE_SCREF_
double SCREF;
#else
#define SCREF  1.0e-6
#endif /*_FREEZE_SCREF_*/

#ifndef _FREEZE_SSL0_
double SSL0;
#else
#define SSL0  4.0e2
#endif /*_FREEZE_SSL0_*/

#ifndef _FREEZE_SSL1_
double SSL1;
#else
#define SSL1  3.36e8
#endif /*_FREEZE_SSL1_*/

#ifndef _FREEZE_SSL2_
double SSL2;
#else
#define SSL2  0.185
#endif /*_FREEZE_SSL2_*/

#ifndef _FREEZE_SSL3_
double SSL3;
#else
#define SSL3  0.3
#endif /*_FREEZE_SSL3_*/

#ifndef _FREEZE_SSL4_
double SSL4;
#else
#define SSL4  1.4
#endif /*_FREEZE_SSL4_*/

#ifndef _FREEZE_SSL5_
double SSL5;
#else
#define SSL5  0
#endif /*_FREEZE_SSL5_*/

#ifndef _FREEZE_SSLEXP1_
double SSLEXP1;
#else
#define SSLEXP1  0.490
#endif /*_FREEZE_SSLEXP1_*/

#ifndef _FREEZE_SSLEXP2_
double SSLEXP2;
#else
#define SSLEXP2  1.42
#endif /*_FREEZE_SSLEXP2_*/

#ifndef _FREEZE_AVDSX_
double AVDSX;
#else
#define AVDSX  20.0
#endif /*_FREEZE_AVDSX_*/

#ifndef _FREEZE_WEDGE_
double WEDGE;
#else
#define WEDGE  10.0e-9
#endif /*_FREEZE_WEDGE_*/

#ifndef _FREEZE_DGAMMAEDGE_
double DGAMMAEDGE;
#else
#define DGAMMAEDGE  0.0
#endif /*_FREEZE_DGAMMAEDGE_*/

#ifndef _FREEZE_DGAMMAEDGEL_
double DGAMMAEDGEL;
#else
#define DGAMMAEDGEL  0.0
#endif /*_FREEZE_DGAMMAEDGEL_*/

#ifndef _FREEZE_DGAMMAEDGELEXP_
double DGAMMAEDGELEXP;
#else
#define DGAMMAEDGELEXP  1.0
#endif /*_FREEZE_DGAMMAEDGELEXP_*/

#ifndef _FREEZE_DVTEDGE_
double DVTEDGE;
#else
#define DVTEDGE  0.0
#endif /*_FREEZE_DVTEDGE_*/

#ifndef _FREEZE_NDEPEDGE_
double NDEPEDGE;
#else
#define NDEPEDGE  1e24
#endif /*_FREEZE_NDEPEDGE_*/

#ifndef _FREEZE_LNDEPEDGE_
double LNDEPEDGE;
#else
#define LNDEPEDGE  0.0
#endif /*_FREEZE_LNDEPEDGE_*/

#ifndef _FREEZE_WNDEPEDGE_
double WNDEPEDGE;
#else
#define WNDEPEDGE  0.0
#endif /*_FREEZE_WNDEPEDGE_*/

#ifndef _FREEZE_PNDEPEDGE_
double PNDEPEDGE;
#else
#define PNDEPEDGE  0.0
#endif /*_FREEZE_PNDEPEDGE_*/

#ifndef _FREEZE_NFACTOREDGE_
double NFACTOREDGE;
#else
#define NFACTOREDGE  0.0
#endif /*_FREEZE_NFACTOREDGE_*/

#ifndef _FREEZE_LNFACTOREDGE_
double LNFACTOREDGE;
#else
#define LNFACTOREDGE  0.0
#endif /*_FREEZE_LNFACTOREDGE_*/

#ifndef _FREEZE_WNFACTOREDGE_
double WNFACTOREDGE;
#else
#define WNFACTOREDGE  0.0
#endif /*_FREEZE_WNFACTOREDGE_*/

#ifndef _FREEZE_PNFACTOREDGE_
double PNFACTOREDGE;
#else
#define PNFACTOREDGE  0.0
#endif /*_FREEZE_PNFACTOREDGE_*/

#ifndef _FREEZE_CITEDGE_
double CITEDGE;
#else
#define CITEDGE  0.0
#endif /*_FREEZE_CITEDGE_*/

#ifndef _FREEZE_LCITEDGE_
double LCITEDGE;
#else
#define LCITEDGE  0.0
#endif /*_FREEZE_LCITEDGE_*/

#ifndef _FREEZE_WCITEDGE_
double WCITEDGE;
#else
#define WCITEDGE  0.0
#endif /*_FREEZE_WCITEDGE_*/

#ifndef _FREEZE_PCITEDGE_
double PCITEDGE;
#else
#define PCITEDGE  0.0
#endif /*_FREEZE_PCITEDGE_*/

#ifndef _FREEZE_CDSCDEDGE_
double CDSCDEDGE;
#else
#define CDSCDEDGE  1e-9
#endif /*_FREEZE_CDSCDEDGE_*/

#ifndef _FREEZE_LCDSCDEDGE_
double LCDSCDEDGE;
#else
#define LCDSCDEDGE  0.0
#endif /*_FREEZE_LCDSCDEDGE_*/

#ifndef _FREEZE_WCDSCDEDGE_
double WCDSCDEDGE;
#else
#define WCDSCDEDGE  0.0
#endif /*_FREEZE_WCDSCDEDGE_*/

#ifndef _FREEZE_PCDSCDEDGE_
double PCDSCDEDGE;
#else
#define PCDSCDEDGE  0.0
#endif /*_FREEZE_PCDSCDEDGE_*/

#ifndef _FREEZE_CDSCBEDGE_
double CDSCBEDGE;
#else
#define CDSCBEDGE  0.0
#endif /*_FREEZE_CDSCBEDGE_*/

#ifndef _FREEZE_LCDSCBEDGE_
double LCDSCBEDGE;
#else
#define LCDSCBEDGE  0.0
#endif /*_FREEZE_LCDSCBEDGE_*/

#ifndef _FREEZE_WCDSCBEDGE_
double WCDSCBEDGE;
#else
#define WCDSCBEDGE  0.0
#endif /*_FREEZE_WCDSCBEDGE_*/

#ifndef _FREEZE_PCDSCBEDGE_
double PCDSCBEDGE;
#else
#define PCDSCBEDGE  0.0
#endif /*_FREEZE_PCDSCBEDGE_*/

#ifndef _FREEZE_ETA0EDGE_
double ETA0EDGE;
#else
#define ETA0EDGE  0.08
#endif /*_FREEZE_ETA0EDGE_*/

#ifndef _FREEZE_LETA0EDGE_
double LETA0EDGE;
#else
#define LETA0EDGE  0.0
#endif /*_FREEZE_LETA0EDGE_*/

#ifndef _FREEZE_WETA0EDGE_
double WETA0EDGE;
#else
#define WETA0EDGE  0.0
#endif /*_FREEZE_WETA0EDGE_*/

#ifndef _FREEZE_PETA0EDGE_
double PETA0EDGE;
#else
#define PETA0EDGE  0.0
#endif /*_FREEZE_PETA0EDGE_*/

#ifndef _FREEZE_ETABEDGE_
double ETABEDGE;
#else
#define ETABEDGE  -0.07
#endif /*_FREEZE_ETABEDGE_*/

#ifndef _FREEZE_LETABEDGE_
double LETABEDGE;
#else
#define LETABEDGE  0.0
#endif /*_FREEZE_LETABEDGE_*/

#ifndef _FREEZE_WETABEDGE_
double WETABEDGE;
#else
#define WETABEDGE  0.0
#endif /*_FREEZE_WETABEDGE_*/

#ifndef _FREEZE_PETABEDGE_
double PETABEDGE;
#else
#define PETABEDGE  0.0
#endif /*_FREEZE_PETABEDGE_*/

#ifndef _FREEZE_KT1EDGE_
double KT1EDGE;
#else
#define KT1EDGE  -0.11
#endif /*_FREEZE_KT1EDGE_*/

#ifndef _FREEZE_LKT1EDGE_
double LKT1EDGE;
#else
#define LKT1EDGE  0.0
#endif /*_FREEZE_LKT1EDGE_*/

#ifndef _FREEZE_WKT1EDGE_
double WKT1EDGE;
#else
#define WKT1EDGE  0.0
#endif /*_FREEZE_WKT1EDGE_*/

#ifndef _FREEZE_PKT1EDGE_
double PKT1EDGE;
#else
#define PKT1EDGE  0.0
#endif /*_FREEZE_PKT1EDGE_*/

#ifndef _FREEZE_KT1LEDGE_
double KT1LEDGE;
#else
#define KT1LEDGE  0.0
#endif /*_FREEZE_KT1LEDGE_*/

#ifndef _FREEZE_LKT1LEDGE_
double LKT1LEDGE;
#else
#define LKT1LEDGE  0.0
#endif /*_FREEZE_LKT1LEDGE_*/

#ifndef _FREEZE_WKT1LEDGE_
double WKT1LEDGE;
#else
#define WKT1LEDGE  0.0
#endif /*_FREEZE_WKT1LEDGE_*/

#ifndef _FREEZE_PKT1LEDGE_
double PKT1LEDGE;
#else
#define PKT1LEDGE  0.0
#endif /*_FREEZE_PKT1LEDGE_*/

#ifndef _FREEZE_KT2EDGE_
double KT2EDGE;
#else
#define KT2EDGE  0.022
#endif /*_FREEZE_KT2EDGE_*/

#ifndef _FREEZE_LKT2EDGE_
double LKT2EDGE;
#else
#define LKT2EDGE  0.0
#endif /*_FREEZE_LKT2EDGE_*/

#ifndef _FREEZE_WKT2EDGE_
double WKT2EDGE;
#else
#define WKT2EDGE  0.0
#endif /*_FREEZE_WKT2EDGE_*/

#ifndef _FREEZE_PKT2EDGE_
double PKT2EDGE;
#else
#define PKT2EDGE  0.0
#endif /*_FREEZE_PKT2EDGE_*/

#ifndef _FREEZE_KT1EXPEDGE_
double KT1EXPEDGE;
#else
#define KT1EXPEDGE  1.0
#endif /*_FREEZE_KT1EXPEDGE_*/

#ifndef _FREEZE_LKT1EXPEDGE_
double LKT1EXPEDGE;
#else
#define LKT1EXPEDGE  0.0
#endif /*_FREEZE_LKT1EXPEDGE_*/

#ifndef _FREEZE_WKT1EXPEDGE_
double WKT1EXPEDGE;
#else
#define WKT1EXPEDGE  0.0
#endif /*_FREEZE_WKT1EXPEDGE_*/

#ifndef _FREEZE_PKT1EXPEDGE_
double PKT1EXPEDGE;
#else
#define PKT1EXPEDGE  0.0
#endif /*_FREEZE_PKT1EXPEDGE_*/

#ifndef _FREEZE_TNFACTOREDGE_
double TNFACTOREDGE;
#else
#define TNFACTOREDGE  0.0
#endif /*_FREEZE_TNFACTOREDGE_*/

#ifndef _FREEZE_LTNFACTOREDGE_
double LTNFACTOREDGE;
#else
#define LTNFACTOREDGE  0.0
#endif /*_FREEZE_LTNFACTOREDGE_*/

#ifndef _FREEZE_WTNFACTOREDGE_
double WTNFACTOREDGE;
#else
#define WTNFACTOREDGE  0.0
#endif /*_FREEZE_WTNFACTOREDGE_*/

#ifndef _FREEZE_PTNFACTOREDGE_
double PTNFACTOREDGE;
#else
#define PTNFACTOREDGE  0.0
#endif /*_FREEZE_PTNFACTOREDGE_*/

#ifndef _FREEZE_TETA0EDGE_
double TETA0EDGE;
#else
#define TETA0EDGE  0.0
#endif /*_FREEZE_TETA0EDGE_*/

#ifndef _FREEZE_LTETA0EDGE_
double LTETA0EDGE;
#else
#define LTETA0EDGE  0.0
#endif /*_FREEZE_LTETA0EDGE_*/

#ifndef _FREEZE_WTETA0EDGE_
double WTETA0EDGE;
#else
#define WTETA0EDGE  0.0
#endif /*_FREEZE_WTETA0EDGE_*/

#ifndef _FREEZE_PTETA0EDGE_
double PTETA0EDGE;
#else
#define PTETA0EDGE  0.0
#endif /*_FREEZE_PTETA0EDGE_*/

#ifndef _FREEZE_DVT0EDGE_
double DVT0EDGE;
#else
#define DVT0EDGE  2.2
#endif /*_FREEZE_DVT0EDGE_*/

#ifndef _FREEZE_DVT1EDGE_
double DVT1EDGE;
#else
#define DVT1EDGE  0.53
#endif /*_FREEZE_DVT1EDGE_*/

#ifndef _FREEZE_DVT2EDGE_
double DVT2EDGE;
#else
#define DVT2EDGE  0.0
#endif /*_FREEZE_DVT2EDGE_*/

#ifndef _FREEZE_K2EDGE_
double K2EDGE;
#else
#define K2EDGE  0.0
#endif /*_FREEZE_K2EDGE_*/

#ifndef _FREEZE_LK2EDGE_
double LK2EDGE;
#else
#define LK2EDGE  0.0
#endif /*_FREEZE_LK2EDGE_*/

#ifndef _FREEZE_WK2EDGE_
double WK2EDGE;
#else
#define WK2EDGE  0.0
#endif /*_FREEZE_WK2EDGE_*/

#ifndef _FREEZE_PK2EDGE_
double PK2EDGE;
#else
#define PK2EDGE  0.0
#endif /*_FREEZE_PK2EDGE_*/

#ifndef _FREEZE_KVTH0EDGE_
double KVTH0EDGE;
#else
#define KVTH0EDGE  0.0
#endif /*_FREEZE_KVTH0EDGE_*/

#ifndef _FREEZE_LKVTH0EDGE_
double LKVTH0EDGE;
#else
#define LKVTH0EDGE  0.0
#endif /*_FREEZE_LKVTH0EDGE_*/

#ifndef _FREEZE_WKVTH0EDGE_
double WKVTH0EDGE;
#else
#define WKVTH0EDGE  0.0
#endif /*_FREEZE_WKVTH0EDGE_*/

#ifndef _FREEZE_PKVTH0EDGE_
double PKVTH0EDGE;
#else
#define PKVTH0EDGE  0.0
#endif /*_FREEZE_PKVTH0EDGE_*/

#ifndef _FREEZE_KVTH0EDGEWE_
double KVTH0EDGEWE;
#else
#define KVTH0EDGEWE  0.0
#endif /*_FREEZE_KVTH0EDGEWE_*/

#ifndef _FREEZE_LKVTH0EDGEWE_
double LKVTH0EDGEWE;
#else
#define LKVTH0EDGEWE  0.0
#endif /*_FREEZE_LKVTH0EDGEWE_*/

#ifndef _FREEZE_WKVTH0EDGEWE_
double WKVTH0EDGEWE;
#else
#define WKVTH0EDGEWE  0.0
#endif /*_FREEZE_WKVTH0EDGEWE_*/

#ifndef _FREEZE_PKVTH0EDGEWE_
double PKVTH0EDGEWE;
#else
#define PKVTH0EDGEWE  0.0
#endif /*_FREEZE_PKVTH0EDGEWE_*/

#ifndef _FREEZE_K2EDGEWE_
double K2EDGEWE;
#else
#define K2EDGEWE  0.0
#endif /*_FREEZE_K2EDGEWE_*/

#ifndef _FREEZE_LK2EDGEWE_
double LK2EDGEWE;
#else
#define LK2EDGEWE  0.0
#endif /*_FREEZE_LK2EDGEWE_*/

#ifndef _FREEZE_WK2EDGEWE_
double WK2EDGEWE;
#else
#define WK2EDGEWE  0.0
#endif /*_FREEZE_WK2EDGEWE_*/

#ifndef _FREEZE_PK2EDGEWE_
double PK2EDGEWE;
#else
#define PK2EDGEWE  0.0
#endif /*_FREEZE_PK2EDGEWE_*/

#ifndef _FREEZE_STK2EDGE_
double STK2EDGE;
#else
#define STK2EDGE  0.0
#endif /*_FREEZE_STK2EDGE_*/

#ifndef _FREEZE_LSTK2EDGE_
double LSTK2EDGE;
#else
#define LSTK2EDGE  0.0
#endif /*_FREEZE_LSTK2EDGE_*/

#ifndef _FREEZE_WSTK2EDGE_
double WSTK2EDGE;
#else
#define WSTK2EDGE  0.0
#endif /*_FREEZE_WSTK2EDGE_*/

#ifndef _FREEZE_PSTK2EDGE_
double PSTK2EDGE;
#else
#define PSTK2EDGE  0.0
#endif /*_FREEZE_PSTK2EDGE_*/

#ifndef _FREEZE_STETA0EDGE_
double STETA0EDGE;
#else
#define STETA0EDGE  0.0
#endif /*_FREEZE_STETA0EDGE_*/

#ifndef _FREEZE_LSTETA0EDGE_
double LSTETA0EDGE;
#else
#define LSTETA0EDGE  0.0
#endif /*_FREEZE_LSTETA0EDGE_*/

#ifndef _FREEZE_WSTETA0EDGE_
double WSTETA0EDGE;
#else
#define WSTETA0EDGE  0.0
#endif /*_FREEZE_WSTETA0EDGE_*/

#ifndef _FREEZE_PSTETA0EDGE_
double PSTETA0EDGE;
#else
#define PSTETA0EDGE  0.0
#endif /*_FREEZE_PSTETA0EDGE_*/

#ifndef _FREEZE_IGCLAMP_
int IGCLAMP;
#else
#define IGCLAMP  1
#endif /*_FREEZE_IGCLAMP_*/

#ifndef _FREEZE_LP_
double LP;
#else
#define LP  1.0e-5
#endif /*_FREEZE_LP_*/

#ifndef _FREEZE_RNOIK_
double RNOIK;
#else
#define RNOIK  0.0
#endif /*_FREEZE_RNOIK_*/

#ifndef _FREEZE_TNOIK_
double TNOIK;
#else
#define TNOIK  0.0
#endif /*_FREEZE_TNOIK_*/

#ifndef _FREEZE_TNOIK2_
double TNOIK2;
#else
#define TNOIK2  0.1
#endif /*_FREEZE_TNOIK2_*/

#ifndef _FREEZE_K0_
double K0;
#else
#define K0  0.0
#endif /*_FREEZE_K0_*/

#ifndef _FREEZE_LK0_
double LK0;
#else
#define LK0  0.0
#endif /*_FREEZE_LK0_*/

#ifndef _FREEZE_WK0_
double WK0;
#else
#define WK0  0.0
#endif /*_FREEZE_WK0_*/

#ifndef _FREEZE_PK0_
double PK0;
#else
#define PK0  0.0
#endif /*_FREEZE_PK0_*/

#ifndef _FREEZE_K01_
double K01;
#else
#define K01  0.0
#endif /*_FREEZE_K01_*/

#ifndef _FREEZE_LK01_
double LK01;
#else
#define LK01  0.0
#endif /*_FREEZE_LK01_*/

#ifndef _FREEZE_WK01_
double WK01;
#else
#define WK01  0.0
#endif /*_FREEZE_WK01_*/

#ifndef _FREEZE_PK01_
double PK01;
#else
#define PK01  0.0
#endif /*_FREEZE_PK01_*/

#ifndef _FREEZE_M0_
double M0;
#else
#define M0  1.0
#endif /*_FREEZE_M0_*/

#ifndef _FREEZE_LM0_
double LM0;
#else
#define LM0  0.0
#endif /*_FREEZE_LM0_*/

#ifndef _FREEZE_WM0_
double WM0;
#else
#define WM0  0.0
#endif /*_FREEZE_WM0_*/

#ifndef _FREEZE_PM0_
double PM0;
#else
#define PM0  0.0
#endif /*_FREEZE_PM0_*/

#ifndef _FREEZE_M01_
double M01;
#else
#define M01  0.0
#endif /*_FREEZE_M01_*/

#ifndef _FREEZE_LM01_
double LM01;
#else
#define LM01  0.0
#endif /*_FREEZE_LM01_*/

#ifndef _FREEZE_WM01_
double WM01;
#else
#define WM01  0.0
#endif /*_FREEZE_WM01_*/

#ifndef _FREEZE_PM01_
double PM01;
#else
#define PM01  0.0
#endif /*_FREEZE_PM01_*/

#ifndef _FREEZE_NEDGE_
double NEDGE;
#else
#define NEDGE  1
#endif /*_FREEZE_NEDGE_*/

#ifndef _FREEZE_NOIA1_EDGE_
double NOIA1_EDGE;
#else
#define NOIA1_EDGE  0.0
#endif /*_FREEZE_NOIA1_EDGE_*/

#ifndef _FREEZE_NOIAX_EDGE_
double NOIAX_EDGE;
#else
#define NOIAX_EDGE  1.0
#endif /*_FREEZE_NOIAX_EDGE_*/

#ifndef _FREEZE_FNOIMOD_
int FNOIMOD;
#else
#define FNOIMOD  0
#endif /*_FREEZE_FNOIMOD_*/

#ifndef _FREEZE_LH_
double LH;
#else
#define LH  1.0e-8
#endif /*_FREEZE_LH_*/

#ifndef _FREEZE_NOIA2_
double NOIA2;
#else
#define NOIA2  NOIA
#endif /*_FREEZE_NOIA2_*/

#ifndef _FREEZE_HNDEP_
double HNDEP;
#else
#define HNDEP  NDEP
#endif /*_FREEZE_HNDEP_*/

#ifndef _FREEZE_C0_
double C0;
#else
#define C0  0.0
#endif /*_FREEZE_C0_*/

#ifndef _FREEZE_LC0_
double LC0;
#else
#define LC0  0.0
#endif /*_FREEZE_LC0_*/

#ifndef _FREEZE_WC0_
double WC0;
#else
#define WC0  0.0
#endif /*_FREEZE_WC0_*/

#ifndef _FREEZE_PC0_
double PC0;
#else
#define PC0  0.0
#endif /*_FREEZE_PC0_*/

#ifndef _FREEZE_C01_
double C01;
#else
#define C01  0.0
#endif /*_FREEZE_C01_*/

#ifndef _FREEZE_LC01_
double LC01;
#else
#define LC01  0.0
#endif /*_FREEZE_LC01_*/

#ifndef _FREEZE_WC01_
double WC01;
#else
#define WC01  0.0
#endif /*_FREEZE_WC01_*/

#ifndef _FREEZE_PC01_
double PC01;
#else
#define PC01  0.0
#endif /*_FREEZE_PC01_*/

#ifndef _FREEZE_C0SI_
double C0SI;
#else
#define C0SI  1.0
#endif /*_FREEZE_C0SI_*/

#ifndef _FREEZE_LC0SI_
double LC0SI;
#else
#define LC0SI  0.0
#endif /*_FREEZE_LC0SI_*/

#ifndef _FREEZE_WC0SI_
double WC0SI;
#else
#define WC0SI  0.0
#endif /*_FREEZE_WC0SI_*/

#ifndef _FREEZE_PC0SI_
double PC0SI;
#else
#define PC0SI  0.0
#endif /*_FREEZE_PC0SI_*/

#ifndef _FREEZE_C0SI1_
double C0SI1;
#else
#define C0SI1  0.0
#endif /*_FREEZE_C0SI1_*/

#ifndef _FREEZE_LC0SI1_
double LC0SI1;
#else
#define LC0SI1  0.0
#endif /*_FREEZE_LC0SI1_*/

#ifndef _FREEZE_WC0SI1_
double WC0SI1;
#else
#define WC0SI1  0.0
#endif /*_FREEZE_WC0SI1_*/

#ifndef _FREEZE_PC0SI1_
double PC0SI1;
#else
#define PC0SI1  0.0
#endif /*_FREEZE_PC0SI1_*/

#ifndef _FREEZE_C0SISAT_
double C0SISAT;
#else
#define C0SISAT  0.0
#endif /*_FREEZE_C0SISAT_*/

#ifndef _FREEZE_LC0SISAT_
double LC0SISAT;
#else
#define LC0SISAT  0.0
#endif /*_FREEZE_LC0SISAT_*/

#ifndef _FREEZE_WC0SISAT_
double WC0SISAT;
#else
#define WC0SISAT  0.0
#endif /*_FREEZE_WC0SISAT_*/

#ifndef _FREEZE_PC0SISAT_
double PC0SISAT;
#else
#define PC0SISAT  0.0
#endif /*_FREEZE_PC0SISAT_*/

#ifndef _FREEZE_C0SISAT1_
double C0SISAT1;
#else
#define C0SISAT1  0.0
#endif /*_FREEZE_C0SISAT1_*/

#ifndef _FREEZE_LC0SISAT1_
double LC0SISAT1;
#else
#define LC0SISAT1  0.0
#endif /*_FREEZE_LC0SISAT1_*/

#ifndef _FREEZE_WC0SISAT1_
double WC0SISAT1;
#else
#define WC0SISAT1  0.0
#endif /*_FREEZE_WC0SISAT1_*/

#ifndef _FREEZE_PC0SISAT1_
double PC0SISAT1;
#else
#define PC0SISAT1  0.0
#endif /*_FREEZE_PC0SISAT1_*/

#ifndef _FREEZE_minr_
double minr;
#else
#define minr  $simparam("minr"
#endif /*_FREEZE_minr_*/

#ifndef _FREEZE_HVMOD_
int HVMOD;
#else
#define HVMOD  0
#endif /*_FREEZE_HVMOD_*/

#ifndef _FREEZE_HVCAP_
int HVCAP;
#else
#define HVCAP  0
#endif /*_FREEZE_HVCAP_*/

#ifndef _FREEZE_HVCAPS_
int HVCAPS;
#else
#define HVCAPS  0
#endif /*_FREEZE_HVCAPS_*/

#ifndef _FREEZE_RBODYHVMOD_
int RBODYHVMOD;
#else
#define RBODYHVMOD  0
#endif /*_FREEZE_RBODYHVMOD_*/

#ifndef _FREEZE_IIMOD_
int IIMOD;
#else
#define IIMOD  0
#endif /*_FREEZE_IIMOD_*/

#ifndef _FREEZE_NDRIFTD_
double NDRIFTD;
#else
#define NDRIFTD  5.0e16
#endif /*_FREEZE_NDRIFTD_*/

#ifndef _FREEZE_VDRIFT_
double VDRIFT;
#else
#define VDRIFT  1.0e5
#endif /*_FREEZE_VDRIFT_*/

#ifndef _FREEZE_PTWGHV_
double PTWGHV;
#else
#define PTWGHV  0.0
#endif /*_FREEZE_PTWGHV_*/

#ifndef _FREEZE_PTWGHV1_
double PTWGHV1;
#else
#define PTWGHV1  0.0
#endif /*_FREEZE_PTWGHV1_*/

#ifndef _FREEZE_PSATXHV_
double PSATXHV;
#else
#define PSATXHV  60.0
#endif /*_FREEZE_PSATXHV_*/

#ifndef _FREEZE_PTWGHVII_
double PTWGHVII;
#else
#define PTWGHVII  PTWGHV
#endif /*_FREEZE_PTWGHVII_*/

#ifndef _FREEZE_PTWGHV1II_
double PTWGHV1II;
#else
#define PTWGHV1II  PTWGHV1
#endif /*_FREEZE_PTWGHV1II_*/

#ifndef _FREEZE_PSATXHVII_
double PSATXHVII;
#else
#define PSATXHVII  PSATXHV
#endif /*_FREEZE_PSATXHVII_*/

#ifndef _FREEZE_MDRIFT_
double MDRIFT;
#else
#define MDRIFT  1.0
#endif /*_FREEZE_MDRIFT_*/

#ifndef _FREEZE_DSMOOTH_
double DSMOOTH;
#else
#define DSMOOTH  0
#endif /*_FREEZE_DSMOOTH_*/

#ifndef _FREEZE_NDRIFTS_
double NDRIFTS;
#else
#define NDRIFTS  NDRIFTD
#endif /*_FREEZE_NDRIFTS_*/

#ifndef _FREEZE_RDLCW_
double RDLCW;
#else
#define RDLCW  100.0
#endif /*_FREEZE_RDLCW_*/

#ifndef _FREEZE_RDLCWCV_
double RDLCWCV;
#else
#define RDLCWCV  RDLCW
#endif /*_FREEZE_RDLCWCV_*/

#ifndef _FREEZE_RSLCW_
double RSLCW;
#else
#define RSLCW  0
#endif /*_FREEZE_RSLCW_*/

#ifndef _FREEZE_PDRWB_
double PDRWB;
#else
#define PDRWB  0
#endif /*_FREEZE_PDRWB_*/

#ifndef _FREEZE_VFBOV_
double VFBOV;
#else
#define VFBOV  -1
#endif /*_FREEZE_VFBOV_*/

#ifndef _FREEZE_LOVER_
double LOVER;
#else
#define LOVER  500n
#endif /*_FREEZE_LOVER_*/

#ifndef _FREEZE_LOVERACC_
double LOVERACC;
#else
#define LOVERACC  LOVER
#endif /*_FREEZE_LOVERACC_*/

#ifndef _FREEZE_NDR_
double NDR;
#else
#define NDR  NDEP
#endif /*_FREEZE_NDR_*/

#ifndef _FREEZE_SLHV_
double SLHV;
#else
#define SLHV  0
#endif /*_FREEZE_SLHV_*/

#ifndef _FREEZE_SLHV1_
double SLHV1;
#else
#define SLHV1  1.0
#endif /*_FREEZE_SLHV1_*/

#ifndef _FREEZE_PRTHV_
double PRTHV;
#else
#define PRTHV  0.0
#endif /*_FREEZE_PRTHV_*/

#ifndef _FREEZE_ATHV_
double ATHV;
#else
#define ATHV  0
#endif /*_FREEZE_ATHV_*/

#ifndef _FREEZE_HVFACTOR_
double HVFACTOR;
#else
#define HVFACTOR  1e-3
#endif /*_FREEZE_HVFACTOR_*/

#ifndef _FREEZE_ASYMP_
double ASYMP;
#else
#define ASYMP  0.6
#endif /*_FREEZE_ASYMP_*/

#ifndef _FREEZE_DRB1_
double DRB1;
#else
#define DRB1  0.0
#endif /*_FREEZE_DRB1_*/

#ifndef _FREEZE_DRB2_
double DRB2;
#else
#define DRB2  0.0
#endif /*_FREEZE_DRB2_*/

#ifndef _FREEZE_RDVDS_
double RDVDS;
#else
#define RDVDS  8
#endif /*_FREEZE_RDVDS_*/

#ifndef _FREEZE_GADRIFT_
double GADRIFT;
#else
#define GADRIFT  0
#endif /*_FREEZE_GADRIFT_*/

#ifndef _FREEZE_XPART_
double XPART;
#else
#define XPART  0.0
#endif /*_FREEZE_XPART_*/

#ifndef _FREEZE_ABULK_
double ABULK;
#else
#define ABULK  1.0
#endif /*_FREEZE_ABULK_*/

#ifndef _FREEZE_A0_
double A0;
#else
#define A0  0.0
#endif /*_FREEZE_A0_*/

#ifndef _FREEZE_AGS_
double AGS;
#else
#define AGS  0.0
#endif /*_FREEZE_AGS_*/

#ifndef _FREEZE_AGS1_
double AGS1;
#else
#define AGS1  1.0
#endif /*_FREEZE_AGS1_*/

#ifndef _FREEZE_KETA_
double KETA;
#else
#define KETA  0.0
#endif /*_FREEZE_KETA_*/

#ifndef _FREEZE_A0CV_
double A0CV;
#else
#define A0CV  A0
#endif /*_FREEZE_A0CV_*/

#ifndef _FREEZE_AGSCV_
double AGSCV;
#else
#define AGSCV  AGS
#endif /*_FREEZE_AGSCV_*/

#ifndef _FREEZE_KETACV_
double KETACV;
#else
#define KETACV  KETA
#endif /*_FREEZE_KETACV_*/

#ifndef _FREEZE_CVSLOPE_
double CVSLOPE;
#else
#define CVSLOPE  1.0
#endif /*_FREEZE_CVSLOPE_*/

#endif /*_BSIM_BULK_MODEL_PARAMS_*/
