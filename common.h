// Common variables
double PSiso, PDiso, PSsha, PDsha, PSmer, PDmer, ASiso, ADiso, ASsha, ADsha, ASmer, ADmer;
double T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12;
double Tb;
double epssi, epsox, ni, Weff, Leff, Weff1, Leff1, Wact, Lact, Weffcj, Eg, Eg0, Weff_SH;
double dLIV, dWIV, dLB, dWB, dLCV, dWCV, dWJ, Cox, epsratio;
double Vdb_noswap, Vdb1_noswap, Vsb_noswap, Vsb1_noswap, Vgs_noswap, Vgs1_noswap, Vgd_noswap, Vgd1_noswap, Vds_noswap;
double sigvds, vfb, vgfb, vgfbCV, Vbsx, Vbsxcv, Vfbsdr;
double Vg, vg, Vd, Vd1, Vdcv, Vdcv_noswap, Vs, Vs1, Vscv, vs, Vds, Vdscv, Vdsx, Vgs_eff, Vgd_eff;
double Vth_shift;
double qia, qba, qiaCV, qbaCV, qbs, qbd, qb, dps, phib, phib_n;
double nq, psip, psiavg, psipclamp, sqrtpsisa, sqrtpsisainv, sqrtpsip;
double Cdep, Lnew, L_mult, Wnew, W_mult;
double wf, wr;

// Short channel effects
double n, Fp, nVt, inv_nVt, Vt, inv_Vt;
double PhistVbs, sqrtPhistVbs, Xdep, cdsc;
double T1DEP;
double dVth_ldop, DVTP0_i, DVTP1_i, DVTP2_i, DVTP3_i, DVTP4_i, DVTP5_i;
double dVth_VNUD, dVth_dibl, dvth_temp;
double gam, inv_gam, Phist, sqrtPhist, litl;

// Drain saturation voltage
double qis, qdsat, Eeffs, Dmobs, Esat, EsatL, Vdsat, LambdaC_by2, LambdaC;
double Vdseff, Vdssat, VdssatCV, vdeff, vdsat, qdeff, vdsatcv, VdsatCV;
double ln_T1_T2;
double A1_i, A11_i, A1_t, A2_i, A21_i, A2_t, Nsat;

// Mobility degradation
double EeffFactor, Eeffm, ueff, eta_mu, Dmob, Dtot;

// Velocity saturation
double zsat, Dvsat, Dptwg, PSAT_i, PSATR_i, PSAT_a;

// Output conductance
double diffVds, VaDITS, VaSCBE, Vasat;
double DIBLfactor, PVAGfactor, VaDIBL, Vgst2Vtm, Moc, MdL, Mscbe;

// Impact ionization and GIDL
double Iii, igidl, igisl;
double BETA0_eff, ALPHA0_eff, Vdseffii, Vdssatii, diffVdsii, ALPHADR_eff;

// I-V variables
int devsign;
double ids;

// C-V variables
double Qb, Qs, Qd1, Qd2, Qd, Qi, QBi, QSi, QDi, QGi, WLCOXVtinv;
double qs, qbeff, dqgeff;
double DPD, vgfbPD, gammaPD, gamg2;
double MdL_2, inv_MdL, inv_MdL_2, MdL_less_1;
double sis, sid, vgpqm, Temps, Tempd, DQSD, DQSD2, invgamg2;
double Vgsov, Vgdov, Qovb, Qovg, Qovs, Qovd, Cgsof, Cgdof;
double XDCinv, Coxeffinv, BSIMBULKTOXP;
double Vgd_ov_noswap, Vgs_ov_noswap, Vgd_ov_noswapcv;
double phibCV, gamCV;

// S/D series resistances
double WeffWRFactor, DMCGeff, DMDGeff, DMCIeff;
double RSourceGeo, RDrainGeo, Rsource, Rdrain, Rdss, Rdsi, Dr;

// S/D junction area and perimeters
double temp_ASeff, temp_ADeff, temp_PSeff, temp_PDeff;
double ASeff, ADeff;

// Gate resistances
double Grgeltd, Rgeltd, Gcrg, idsovvds;

// Body resistance
double Lnl, Lnw, Lnnf, Bodymode, Rbpbx, Rbpby, Rbsbx, Rbsby, Rbdbx, Rbdby;
double Rbdb, Rbsb, Rbpb, Rbps, Rbpd;
double Grbsb, Grbdb, Grbpb, Grbps, Grbpd, Grdb;

// Gate currents
double Voxm, Voxminv, Voxmacc, Vdseffx;
double Vaux_Igbinv, Vaux_Igbacc, igbinv, igbacc, igb;
double igcs, igcd, igc0, T1_exp;
double igs, igd, igs_mult, igd_mult;
double Aechvb, Bechvb, AechvbEdge, BechvbEdge, ToxRatio, ToxRatioEdge;

// Junction currents and capacitances
double PSeff, PDeff, OneMinusXpart;
double Ibs, Ibd, Ibd_ext, Vbs_jct, Vbd_jct, Vbd_jctcv, Vbd_ext, arg, sarg;
double Czbs, czbs_p1, czbs_p2, Czbssw, czbssw_p1, czbssw_p2, Czbsswg, czbsswg_p1, czbsswg_p2;
double Czbd, czbd_p1, czbd_p2, Czbdsw, czbdsw_p1, czbdsw_p2, Czbdswg, czbdswg_p1, czbdswg_p2;
double Qbsj, Qbsj1, Qbsj2, Qbsj3;
double Qbdj, Qbdj1, Qbdj2, Qbdj3;
double Qbdj_ext, Qbdj1_ext, Qbdj2_ext;
double Isbs, Isbd, Nvtms, Nvtmd;
double SslpRev, IVjsmRev, VjsmRev, SslpFwd, IVjsmFwd, VjsmFwd, XExpBVS;
double DslpRev, IVjdmRev, VjdmRev, DslpFwd, IVjdmFwd, VjdmFwd, XExpBVD;

// Flicker noise
double LINTNOI_i;
double Esatnoi, Leffnoi, Leffnoisq, DelClm;
double NOIAeff, N0, Nl, Nstar, Ssi, Swi, FNPowerAt1Hz;

// Thermal noise
double gspr, gdpr, gdrift_s, gdrift_d;
double Gtnoi, sidn, Nt;
double mig, migid, mid, Lvsat, Vtn;
double cm_igid, sqid, sqig, ctnoi, betanoisq, thetanoisq, betaLowId;

// Temperature effects
double delTemp1;
double DevTemp, Tnom, Vtm, Vtm0;
double TRatio, delTemp;
double U0_t, U0R_t, UA_t, UAR_t, UC_t, UCR_t, UD_t, UDR_t, UCS_t, UCSR_t, EU_t, rdstemp, VSAT_t, VSATR_t, VSATCV_t;
double DELTA_t, PTWG_t, PTWGR_t, BETA0_t, BETA0R_t, BGIDL_t, BGISL_t;
double igtemp;
double ETA0_t, ETA0R_t, NFACTOR_t;

// Diode temperature effects
double CJS_t, CJSWS_t, CJSWGD_t, CJD_t, CJSWD_t, CJSWGS_t;
double PBS_t, PBSWS_t, PBSWGS_t, PBD_t, PBSWD_t, PBSWGD_t;
double JSS_t, JSWS_t, JSWGS_t, JSD_t, JSWD_t, JSWGD_t;
double JTSS_t, JTSD_t, JTSSWS_t, JTSSWD_t, JTSSWGS_t, JTSSWGD_t;
double NJTS_t, NJTSD_t, NJTSSW_t, NJTSSWD_t, NJTSSWG_t, NJTSSWGD_t;

// Binning
double PSATB_i;
double KT1_i, KT2_i;
double W_by_NF;
double L_LLN, W_LWN, LW_LLN_LWN, L_LLN1, W_LWN1, LW_LLN_LWN1;
double L_WLN, W_WWN, LW_WLN_WWN, L_WLN1, W_WWN1, LW_WLN_WWN1;
double Inv_L, Inv_W, Inv_WL, Inv_Lact, Inv_Wact, Inv_Llong, Inv_Wwide;
double BIN_L, BIN_W, BIN_WL;
double NGATE_i, NSD_i, NDEP_i, VFB_i;
double CIT_i, CDSCD_i, CDSCDR_i, CDSCD_a, CDSCB_i, NFACTOR_i;
double PHIN_i, ETA0_i, ETA0R_i, ETA0_a, ETAB_i, K2_i, K1_i;
double DELTA_i;
double U0_i, U0R_i, U0_a, VSAT_i, VSATR_i, VSAT_a, VSATCV_i, UA_i, UAR_i, UA_a, EU_i, UD_i, UDR_i, UD_a, UCS_i, UCSR_i, UCS_a, UC_i, UCR_i, UC_a;
double PDIBLC_i, PDIBLCR_i, PDIBLC_a, PDIBLCB_i, PSCBE1_i, PSCBE2_i, PDITS_i, PDITSD_i, FPROUT_i;
double PRWG_i, WR_i, RDWMIN_i, RSWMIN_i, RDW_i, RSW_i, RDSW_i, RDSWMIN_i;
double PTWG_i, PTWGR_i, PTWG_a, PVAG_i, XJ_i;
double PCLM_i, PCLMR_i, PCLM_a, PCLMCV_i, PRWB_i;
double CF_i, CGSL_i, CGDL_i, CKAPPAS_i, CKAPPAD_i;
double VFBCV_i, NDEPCV_i;
double ALPHA0_i, ALPHA0R_i, ALPHA0_a, BETA0_i, BETA1_i, BETA2_i, BETA0R_i, BETA0_a;
double AGIDL_i, BGIDL_i, CGIDL_i, EGIDL_i;
double AGISL_i, BGISL_i, CGISL_i, EGISL_i;
double UTE_i, UA1_i, UC1_i, UD1_i, UCSTE_i, PRT_i, AT_i, PTWGT_i, IIT_i, TGIDL_i, EU1_i;
double KVTH0WE_i, K2WE_i, KU0WE_i;
double AIGBINV_i, BIGBINV_i, CIGBINV_i, EIGBINV_i, NIGBINV_i;
double AIGBACC_i, BIGBACC_i, CIGBACC_i, NIGBACC_i;
double AIGC_i, BIGC_i, CIGC_i;
double AIGS_i, BIGS_i, CIGS_i, AIGD_i, BIGD_i, CIGD_i, POXEDGE_i, PIGCD_i;
double DLCIG_i, DLCIGD_i, NTOX_i;
double IGT_i;
double K0_i, M0_i;
double K01_i, M01_i;
double K0_t, M0_t;
double Mnud;
double NFACTOREDGE_i, CITEDGE_i, CDSCDEDGE_i, CDSCBEDGE_i, ETA0EDGE_i, ETABEDGE_i, KT1EDGE_i, KT1LEDGE_i, KT2EDGE_i, KT1EXPEDGE_i, TNFACTOREDGE_i, TETA0EDGE_i, K2EDGE_i, KVTH0EDGE_i, STK2EDGE_i, STETA0EDGE_i;
double Mnud1;
double K2EDGEWE_i, KVTH0EDGEWE_i;
double C0_i, C01_i, C0_t;
double C0SI_i, C0SI1_i, C0SI_t;
double C0SISAT_i, C0SISAT1_i, C0SISAT_t;
double NOIA3_i, QSREF_i, MPOWER_i;

// Stress effects
double W_tmp_stress, tmp1_stress, kstress_u0, tmp1_stress_vth, kstress_vth0, ku0_temp;
double Inv_sa, Inv_sb, Inv_saref, Inv_sbref, Inv_odref, rho_ref, Inv_od, rho;
double mu0_mult, vsat_mult, vth0_stress, k2_stress, eta_stress;
int i;

// Well proximity effects
double vth0_well, k2_well, vth0_well_edge, k2_well_edge, mu_well, Wdrn, local_sca, local_scb, local_scc;

// Edge FET Model Variables
double ids_edge, ETA0EDGE_t, NFACTOREDGE_t, Vbi_edge, theta_sce_edge, dvth_dibl, dvth_sce, litl_edge, DGAMMAEDGE_i, vdsatedge, Vdsatedge, Vdssate, phib_edge, phib_n_edge, NDEPEDGE_i, gam_edge;
double vth0_stress_EDGE, k2_stress_EDGE, eta_stress_EDGE;

// 1/f noise model for Edge FET
double nq_edge, qdeff_edge, qs_edge, Leffnoi_edge, Leffnoisq_edge, noia_edge, noib_edge, noic_edge, FNPowerAtedge;

// Below are used by macros by GEOMOD and RGEOMOD
double nuIntD, nuEndD, nuIntS, nuEndS;
double Rint, Rend;

// Sub-surface punchthrough
double Issl, SSL0_NT, SSL1_NT, PHIB_SSL;

// VTH variables
double q_vth, psip_th;

// 1/f noise model for halo
double vgfbh, gam_h, phib_h, psiph, psiphclamp, qsh, nq_h, U0_i_h, i1, qdh, i2, qsch;
double Np2, beta_ch, beta_h, gds_h, gds_ch, gm_ch, R_ch, R_h, Ssi_ch;
double Swi_ch, FNPowerAt1Hz_ch, FNPowerAt1Hz_h;
double T0a, T0b, T0c, T0d, T0e, Swi_h, t_tot, CF_ch, CF_h, LeffnoiH, LH1;

// Self heating
double gth, cth, Pdiss;

// High Voltage Model variables
double idrift_sat_d, idrift_sat_s, delta_hv, vbi_drift, vdrift_eff, Vdrift_sat_d, Vdrift_sat_s, Vdi1_abs, Vsi1_abs, rdrift_d, Vb_cm, rdrift_s, rdstemphv, VDRIFT_t;
double vgfbdrift, gamhv, phibHV, psip_k, q_k, psipclamp_hv, sqrtpsip_k, psiavg_hv, nq_hv, psi_k, QIOV, QBOV, QIOVS, QBOVS;
double Ntot, Nextra, IsubDR;

// gmin is placed in parallel with drain-bulk and source-bulk diode to increase
// the numerical convergence
double gmin;

// Abulk variables
double AbulkIV, AbulkCV;
