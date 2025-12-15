// **********************************************************************************
// *  BSIM-BULK 107.2.1 released on 02/11/2025                                      *
// *  BSIM Bulk MOSFET Model Equations (Verilog-A)                                  *
// **********************************************************************************

// **********************************************************************************
// *  Copyright © 2025 University of California                                     *
// *                                                                                *
// *  Project directors: Prof. Chenming Hu, Prof.Sayeef Salahuddin                  *
// *  List of developers: https://www.bsim.berkeley.edu/models/bsimbulk/auth_bulk/  *
//                                                                                  *
// This is a modified C version of the original bsimbulk.va                         *
// **********************************************************************************

#include "constants.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Voltages
double V_gm_;
double V_sbulk_;
double V_dbulk_ddbulk_;
double V_gi_si_;
double V_bi_di_;
double V_gi_bi_;
double V_di1_bi_;
double V_gm_bi_;
double V_di_si_;
double V_si1_si_;
double V_b_bi_;
double V_bi_dbulk_;
double V_bi_si_;
double V_ddbulk_d_;
double V_d_ddbulk_;
double V_si_si1_;
double V_di_di1_;
double V_s_si1_;
double V_sbulk_si_;
double V_bi_b_;
double V_bi_b_;
double V_b_dbulk_;
double V_dbulk_;
double V_gi_;
double V_di_;
double V_bi_;
double V_di_;
double V_gi_bi_;
double V_sbulk_;
double V_gm_gi_;
double V_dbulk_di_;
double V_gm_si_;
double V_di1_di_;
double V_si_;
double V_di_bi_;
double V_gi_;
double V_g_gm_;
double V_NC_;
double V_NR_;
double V_b_sbulk_;
double V_gm_di_;
double V_dbulk_;
double V_bi_sbulk_;
double V_si_bi_;
double V_ddbulk_;
double V_si1_bi_;
double V_d_di1_;
double V_bi_;
double V_d_s_;
double V_N2_;

// Currents.
double I_b_bi_ = 0.0;
double I_gi_di_ = 0.0;
double I_sbulk_si_ = 0.0;
double I_dbulk_b_ = 0.0;
double I_gm_di_ = 0.0;
double I_bi_di_ = 0.0;
double I_si1_si_ = 0.0;
double I_bi_dbulk_ = 0.0;
double I_bi_si_ = 0.0;
double I_gi_si_ = 0.0;
double I_bi_sbulk_ = 0.0;
double I_d_di1_ = 0.0;
double I_NI_gnd_ = 0.0;
double I_dbulk_di_ = 0.0;
double I_di_si_ = 0.0;
double I_ddbulk_d_ = 0.0;
double I_di_bi_ = 0.0;
double I_g_gm_ = 0.0;
double I_b_sbulk_ = 0.0;
double I_NC_gnd_ = 0.0;
double I_gm_gi_ = 0.0;
double I_NR_gnd_ = 0.0;
double I_N2_gnd_ = 0.0;
double I_gi_bi_ = 0.0;
double I_b_dbulk_ = 0.0;
double I_gm_bi_ = 0.0;
double I_sbulk_b_ = 0.0;
double I_dbulk_ddbulk_ = 0.0;
double I_si_bi_ = 0.0;
double I_dbulk_bi_ = 0.0;
double I_di1_bi_ = 0.0;
double I_sbulk_bi_ = 0.0;
double I_di1_di_ = 0.0;
double I_s_si1_ = 0.0;
double I_gm_si_ = 0.0;

double simparam(const char* name, const double value)
{
    return value;
}

bool param_given(const double a)
{
    return true;
}

bool port_connected(const int a)
{
    return true;
}

double flicker_noise(const double x, const double y, const char* s)
{
    return 0.0;
}

double white_noise(const double x, const char* s)
{
    return 0.0;
}

double ddx(const double x, const double y)
{
    return 0.0;
}

double ddt(const double x)
{
    return 0.0;
}

// Clamped exponential function
double lexp(const double x)
{
    if (x > EXPL_THRESHOLD) {
        return MAX_EXPL * (1.0 + x - EXPL_THRESHOLD);
    } else if (x < -EXPL_THRESHOLD) {
        return MIN_EXPL;
    } else {
        return exp(x);
    }
}

// Clamped log function
double lln(const double x) { return log(fmax(x, N_MINLOG)); }

// Hyperbolic smoothing function
double hypsmooth(const double x, const double c)
{
    if (x < -1.0e4 * c) {
        return -(c * c) / x;
    }
    return 0.5 * (x + sqrt(x * x + 4.0 * c * c));
}

// log(1+ exp(x)) function
double ln_one_plus_exp(const double x)
{
    if (x > 37) {
        return x;
    } else if (x < -37) {
        return exp(x);
    } else {
        return log(1.0 + exp(x));
    }
}

double JunCap(const double Czbx, const double Vbx_jct, const double PBX_t,
    const double MJX, const double czbx_p1, const double czbx_p2)
{
    double Qbxj = 0.0;
    if (Czbx > 0.0) {
        const double T1 = Vbx_jct / PBX_t;
        if (T1 < 0.9) {
            const double arg = 1.0 - T1;
            if (MJX != 1.0) {
                if (MJX == 0.5) {
                    Qbxj = PBX_t * Czbx * (1.0 - arg * (1.0 / sqrt(arg))) / (1.0 - MJX);
                } else {
                    Qbxj = PBX_t * Czbx * (1.0 - arg * (lexp(-MJX * log(arg)))) / (1.0 - MJX);
                }
            } else {
                Qbxj = PBX_t * Czbx * (-log(arg));
            }
        } else {
            const double T2 = czbx_p1 * (T1 - 1.0) * (5.0 * MJX * (T1 - 1.0) + (1.0 + MJX));
            Qbxj = PBX_t * Czbx * (T2 + czbx_p2);
        }
    }
    return Qbxj;
}

// Normalized pinch-off voltage including PD.
double PO_psip(const double vg_vfb, const double gamma, const double DPD,
    const double phif)
{
    double psip = 0.0;
    const double vgfbPD = vg_vfb / (1.0 + DPD);
    const double gammaPD = gamma / (1.0 + DPD);
    double T1 = 0.5 * vgfbPD - 3.0 * (1.0 + gammaPD / M_SQRT2);
    double T2 = T1 + sqrt(T1 * T1 + 6.0 * vgfbPD);
    if (vgfbPD < 0.0) {
        const double T3 = (vgfbPD - T2) / gammaPD;
        psip = -lln(1.0 - T2 + T3 * T3);
    }
    const double T3 = lexp(-T2);
    T1 = 0.5 * gammaPD;
    T2 = sqrt(vgfbPD - 1.0 + T3 + T1 * T1) - T1;
    psip = T2 * T2 + 1.0 - T3;
    return psip;
}

// Normalized charge-voltage relationship.
double BSIM_q(const double psip, const double phib, const double vch,
    const double gam, const double cslope)
{
    double q0 = 0.0;
    const double A = sqrt(0.5 * (psip + 1.0 + sqrt(psip * (psip - 2.0) + 1.0)));
    const double B = 1.0 / A;
    double T0 = 1.0 / gam + 0.5 * B;
    double T1 = psip - 2.0 * phib - vch;
    double T2 = T1 / cslope - lln(4.0 * T0 * A);
    const double T8 = 0.5 * (T2 - 0.201491 - sqrt(T2 * T2 + 0.402982 * T2 + 2.446562));
    double T3, T4, T5, T6, T7;
    if (T8 <= -68.0) {
        T4 = -100.0;
        T5 = 20.0;
        if (T8 < T4 - 0.5 * T5) {
            T3 = lexp(T4);
        } else {
            if (T8 > T4 + 0.5 * T5)
                T3 = lexp(T8);
            else {
                T2 = (T8 - T4) / T5;
                T6 = T2 * T2;
                T3 = lexp(T4 + T5 * ((5.0 / 64.0) + 0.5 * T2 + T6 * ((15.0 / 16.0) - T6 * (1.25 - T6))));
            }
        }
        q0 = T3 * (1.0 + T1 - cslope * T8 - cslope * lln(2.0 * T0 * (T3 * 2.0 * T0 + 2.0 * A)));
    }
    T3 = lexp(T8);
    T4 = 2.0 * T3 + cslope * lln(4.0 * T0 * T3 * (T0 * T3 + A)) - T1;
    T5 = 2.0 + cslope * (1.0 / T3 + (T0 + B) / (T0 * T3 + A));
    T3 = T3 - T4 / T5;
    T6 = cslope * ((T0 + B) / (T0 * T3 + A)) * ((T0 + B) / (T0 * T3 + A));
    T7 = -cslope / (T3 * T3) - cslope * B * B * B / (T0 * T3 + A) - T6;
    q0 = T3 - (T4 / T5) * (1.0 + 0.5 * T4 * T7 / (T5 * T5));
    return q0;
}

// Smoothing function for (fmax of x, x0 with deltax).
double Smooth(const double x, const double x0, const double deltax)
{
    if (x0 == 0.0 && x < -2500.0 * deltax) {
        return -deltax * deltax / (16.0 * x);
    }
    return 0.5 * (x + x0 + sqrt((x - x0) * (x - x0) + 0.25 * deltax * deltax));
}

// Smoothing function for (fmin of x, x0 with deltax).
double Smooth2(const double x, const double x0, const double deltax)
{
    return 0.5 * (x + x0 - sqrt((x - x0) * (x - x0) + 0.25 * deltax * deltax)) + 0.25 * deltax;
}

// Following macros represent the subroutines to process the geometry dep}ent
// parasitics for BSIM-BULK, which calculates Ps, Pd, As, Ad, and Rs and Rd
// for multi-fingers and various GEO and RGEO options.

// Define GEOMOD and RGEOMOD in the modelcard.
void BSIMBULKNumFingerDiff(const int nf, const int minSD, double* nuIntD,
    double* nuEndD, double* nuIntS, double* nuEndS)
{
    if ((nf % 2) != 0) {
        *nuEndD = 1.0;
        *nuEndS = 1.0;
        *nuIntD = 2.0 * fmax((nf - 1.0) / 2.0, 0.0);
        *nuIntS = *nuIntD;
    } else {
        if (minSD == 1) {
            *nuEndD = 2.0;
            *nuIntD = 2.0 * fmax((nf / 2.0 - 1.0), 0.0);
            *nuEndS = 0.0;
            *nuIntS = nf;
        } else {
            *nuEndD = 0.0;
            *nuIntD = nf;
            *nuEndS = 2.0;
            *nuIntS = 2.0 * fmax((nf / 2.0 - 1.0), 0.0);
        }
    }
}

double BSIMBULKRdsEndIso(const double Weffcj, const double Rsh,
    const double DMCG, const double DMCI,
    const double DMDG, const double nuEnd, const int rgeo,
    const int SRCFLAG)
{
    double Rend = 0.0;
    if (SRCFLAG == 1) {
        switch (rgeo) {
        case 1:
        case 2:
        case 5:
            if (nuEnd == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * DMCG / (Weffcj * nuEnd);
            }
            break;
        case 3:
        case 4:
        case 6:
            if ((DMCG + DMCI) == 0.0) {
                // STROBE("(DMCG + DMCI) can not be equal to zero\n");
            }
            if (nuEnd == 0.0 || (DMCG + DMCI) == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * Weffcj / (3.0 * nuEnd * (DMCG + DMCI));
            }
            break;
        default:
            // STROBE2("Warning: (instance %M) Specified RGEO = %d not matched
            // (BSIMBULKRdsEndIso), Rend is set to zero.", rgeo);
            Rend = 0.0;
        }
    } else {
        switch (rgeo) {
        case 1:
        case 3:
        case 7:
            if (nuEnd == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * DMCG / (Weffcj * nuEnd);
            }
            break;
        case 2:
        case 4:
        case 8:
            if ((DMCG + DMCI) == 0.0) {
                // STROBE("(DMCG + DMCI) can not be equal to zero");
            }
            if (nuEnd == 0.0 || (DMCG + DMCI) == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * Weffcj / (3.0 * nuEnd * (DMCG + DMCI));
            }
            break;
        default:
            // STROBE2("Warning: (instance %M) Specified RGEO = %d not matched
            // (BSIMBULKRdsEndIso type 2), Rend is set to zero.", rgeo);
            Rend = 0.0;
        }
    }
    return Rend;
}

double BSIMBULKRdsEndSha(const double Weffcj, const double Rsh,
    const double DMCG, const double DMCI,
    const double DMDG, const double nuEnd, const int rgeo,
    const int SRCFLAG)
{
    double Rend = 0.0;
    if (SRCFLAG == 1) {
        switch (rgeo) {
        case 1:
        case 2:
        case 5:
            if (nuEnd == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * DMCG / (Weffcj * nuEnd);
            }
            break;
        case 3:
        case 4:
        case 6:
            if (DMCG == 0.0) {
                // STROBE("DMCG can not be equal to zero");
            }
            if (nuEnd == 0.0 || DMCG == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * Weffcj / (6.0 * nuEnd * DMCG);
            }
            break;
        default:
            // STROBE2("Warning: (instance %M) Specified RGEO = %d not matched (BSIMBULKRdsEndSha), Rend is set to zero.", rgeo);
            Rend = 0.0;
        }
    } else {
        switch (rgeo) {
        case 1:
        case 3:
        case 7:
            if (nuEnd == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * DMCG / (Weffcj * nuEnd);
            }
            break;
        case 2:
        case 4:
        case 8:
            if (DMCG == 0.0) {
                // STROBE("DMCG can not be equal to zero");
            }
            if (nuEnd == 0.0 || DMCG == 0.0) {
                Rend = 0.0;
            } else {
                Rend = Rsh * Weffcj / (6.0 * nuEnd * DMCG);
            }
            break;
        default:
            // STROBE2("Warning: (instance %M) Specified RGEO=%d not matched (BSIMBULKRdsEndSha type 2), Rend is set to zero.", rgeo);
            Rend = 0.0;
        }
    }
    return Rend;
}

double BSIMBULKRdseffGeo(const int nf, const int geo, const int rgeo,
    const int minSD, const double Weffcj, const double Rsh,
    const double DMCG, const double DMCI,
    const double DMDG, const int SRCFLAG)
{
    double Rint = 0.0, Rend = 0.0, Rtot = 0.0;
    double nuIntD, nuEndD, nuIntS, nuEndS;
    if (geo < 9) {
        BSIMBULKNumFingerDiff(nf, minSD, &nuIntD, &nuEndD, &nuIntS, &nuEndS);
        if (SRCFLAG == 1) {
            if (nuIntS == 0.0) {
                Rint = 0.0;
            } else {
                Rint = Rsh * DMCG / (Weffcj * nuIntS);
            }
        } else {
            if (nuIntD == 0.0) {
                Rint = 0.0;
            } else {
                Rint = Rsh * DMCG / (Weffcj * nuIntD);
            }
        }
    }
    switch (geo) {
    case 0:
        if (SRCFLAG == 1) {
            Rend = BSIMBULKRdsEndIso(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndS, rgeo, 1);
        } else {
            Rend = BSIMBULKRdsEndIso(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndD, rgeo, 0);
        }
        break;
    case 1:
        if (SRCFLAG == 1) {
            Rend = BSIMBULKRdsEndIso(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndS, rgeo, 1);
        } else {
            Rend = BSIMBULKRdsEndSha(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndD, rgeo, 0);
        }
        break;
    case 2:
        if (SRCFLAG == 1) {
            Rend = BSIMBULKRdsEndSha(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndS, rgeo, 1);
        } else {
            Rend = BSIMBULKRdsEndIso(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndD, rgeo, 0);
        }
        break;
    case 3:
        if (SRCFLAG == 1) {
            Rend = BSIMBULKRdsEndSha(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndS, rgeo, 1);
        } else {
            Rend = BSIMBULKRdsEndSha(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndD, rgeo, 0);
        }
        break;
    case 4:
        if (SRCFLAG == 1) {
            Rend = BSIMBULKRdsEndIso(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndS, rgeo, 1);
        } else {
            Rend = Rsh * DMDG / Weffcj;
        }
        break;
    case 5:
        if (SRCFLAG == 1) {
            Rend = BSIMBULKRdsEndSha(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndS, rgeo, 1);
        } else {
            if (nuEndD == 0) {
                Rend = 0;
            } else {
                Rend = Rsh * DMDG / (Weffcj * nuEndD);
            }
        }
        break;
    case 6:
        if (SRCFLAG == 1) {
            Rend = Rsh * DMDG / Weffcj;
        } else {
            Rend = BSIMBULKRdsEndIso(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndD, rgeo, 0);
        }
        break;
    case 7:
        if (SRCFLAG == 1) {
            if (nuEndS == 0) {
                Rend = 0;
            } else {
                Rend = Rsh * DMDG / (Weffcj * nuEndS);
            }
        } else {
            Rend = BSIMBULKRdsEndSha(Weffcj, Rsh, DMCG, DMCI, DMDG, nuEndD, rgeo, 0);
        }
        break;
    case 8:
        Rend = Rsh * DMDG / Weffcj;
        break;
    case 9: /* all wide contacts assumed for geo = 9 and 10 */
        if (SRCFLAG == 1) {
            Rend = 0.5 * Rsh * DMCG / Weffcj;
            if (nf == 2.0) {
                Rint = 0.0;
            } else {
                Rint = Rsh * DMCG / (Weffcj * (nf - 2.0));
            }
        } else {
            Rend = 0.0;
            Rint = Rsh * DMCG / (Weffcj * nf);
        }
        break;
    case 10:
        if (SRCFLAG == 1) {
            Rend = 0.0;
            Rint = Rsh * DMCG / (Weffcj * nf);
        } else {
            Rend = 0.5 * Rsh * DMCG / Weffcj;
            if (nf == 2.0) {
                Rint = 0.0;
            } else {
                Rint = Rsh * DMCG / (Weffcj * (nf - 2.0));
            }
        }
        break;
    default:
        // STROBE2("Warning: (instance %M) Specified GEO = %d not matched
        // (BSIMBULKRdseffGeo), Rint is set to zero.", geo);
        Rint = 0.0;
    }

    if (Rint <= 0.0) {
        Rtot = Rend;
    } else if (Rend <= 0.0) {
        Rtot = Rint;
    } else {
        Rtot = Rint * Rend / (Rint + Rend);
    }

    if (Rtot == 0.0) {
        // STROBE("Warning: (instance %M) Zero resistance returned from RdseffGeo");
    }
    return Rtot;
}

// Effective PS, PD, AS, AD calculation, Ref: BSIM4
void BSIMBULKPAeffGeo(const int nf, const int geo, const int minSD,
    const double Weffcj, const double DMCG, const double DMCI,
    const double DMDG, double* Ps, double* Pd, double* As,
    double* Ad)
{
    double nuIntD, nuEndD, nuIntS, nuEndS;
    if (geo < 9) {
        BSIMBULKNumFingerDiff(nf, minSD, &nuIntD, &nuEndD, &nuIntS, &nuEndS);
    }
    const double T0 = DMCG + DMCI;
    const double T1 = DMCG + DMCG;
    const double T2 = DMDG + DMDG;
    const double PSiso = T0 + T0 + Weffcj;
    const double PDiso = T0 + T0 + Weffcj;
    const double PSsha = T1;
    const double PDsha = T1;
    const double PSmer = T2;
    const double PDmer = T2;
    const double ASiso = T0 * Weffcj;
    const double ADiso = T0 * Weffcj;
    const double ASsha = DMCG * Weffcj;
    const double ADsha = DMCG * Weffcj;
    const double ASmer = DMDG * Weffcj;
    const double ADmer = DMDG * Weffcj;

    switch (geo) {
    case 0:
        *Ps = nuEndS * PSiso + nuIntS * PSsha;
        *Pd = nuEndD * PDiso + nuIntD * PDsha;
        *As = nuEndS * ASiso + nuIntS * ASsha;
        *Ad = nuEndD * ADiso + nuIntD * ADsha;
        break;
    case 1:
        *Ps = nuEndS * PSiso + nuIntS * PSsha;
        *Pd = (nuEndD + nuIntD) * PDsha;
        *As = nuEndS * ASiso + nuIntS * ASsha;
        *Ad = (nuEndD + nuIntD) * ADsha;
        break;
    case 2:
        *Ps = (nuEndS + nuIntS) * PSsha;
        *Pd = nuEndD * PDiso + nuIntD * PDsha;
        *As = (nuEndS + nuIntS) * ASsha;
        *Ad = nuEndD * ADiso + nuIntD * ADsha;
        break;
    case 3:
        *Ps = (nuEndS + nuIntS) * PSsha;
        *Pd = (nuEndD + nuIntD) * PDsha;
        *As = (nuEndS + nuIntS) * ASsha;
        *Ad = (nuEndD + nuIntD) * ADsha;
        break;
    case 4:
        *Ps = nuEndS * PSiso + nuIntS * PSsha;
        *Pd = nuEndD * PDmer + nuIntD * PDsha;
        *As = nuEndS * ASiso + nuIntS * ASsha;
        *Ad = nuEndD * ADmer + nuIntD * ADsha;
        break;
    case 5:
        *Ps = (nuEndS + nuIntS) * PSsha;
        *Pd = nuEndD * PDmer + nuIntD * PDsha;
        *As = (nuEndS + nuIntS) * ASsha;
        *Ad = nuEndD * ADmer + nuIntD * ADsha;
        break;
    case 6:
        *Ps = nuEndS * PSmer + nuIntS * PSsha;
        *Pd = nuEndD * PDiso + nuIntD * PDsha;
        *As = nuEndS * ASmer + nuIntS * ASsha;
        *Ad = nuEndD * ADiso + nuIntD * ADsha;
        break;
    case 7:
        *Ps = nuEndS * PSmer + nuIntS * PSsha;
        *Pd = (nuEndD + nuIntD) * PDsha;
        *As = nuEndS * ASmer + nuIntS * ASsha;
        *Ad = (nuEndD + nuIntD) * ADsha;
        break;
    case 8:
        *Ps = nuEndS * PSmer + nuIntS * PSsha;
        *Pd = nuEndD * PDmer + nuIntD * PDsha;
        *As = nuEndS * ASmer + nuIntS * ASsha;
        *Ad = nuEndD * ADmer + nuIntD * ADsha;
        break;
    case 9:
        *Ps = PSiso + (nf - 1.0) * PSsha;
        *Pd = nf * PDsha;
        *As = ASiso + (nf - 1.0) * ASsha;
        *Ad = nf * ADsha;
        break;
    case 10:
        *Ps = nf * PSsha;
        *Pd = PDiso + (nf - 1.0) * PDsha;
        *As = nf * ASsha;
        *Ad = ADiso + (nf - 1.0) * ADsha;
        break;
    default:
        // STROBE2("Warning: (instance %M) Specified GEO = %d not matched
        // (BSIMBULKPAeffGeo ), PS,PD,AS,AD set to zero.", geo);
        *Ps = 0.0;
        *Pd = 0.0;
        *As = 0.0;
        *Ad = 0.0;
    }
}

void bsimbulk(int d, int g, int s, int b, int t, double* V, double* I)
{
    // clang-format off
#include "common.h"
#include "iprs.h"
#include "mprs.h"
#include "bprs.h"
#include "oprs.h"
    // clang-format on

    // Internal nodes: Start the new node count from the place where the current
    // node count ends.
    int n_nodes = d;
    n_nodes = g > n_nodes ? g : n_nodes;
    n_nodes = s > n_nodes ? s : n_nodes;
    n_nodes = b > n_nodes ? b : n_nodes;

    n_nodes++;

    int di = n_nodes++;
    int di1 = n_nodes++;
    int si = n_nodes++;
    int si1 = n_nodes++;
    int gi = n_nodes++;
    int gm = n_nodes++;
    int bi = n_nodes++;
    int sbulk = n_nodes++;
    int dbulk = n_nodes++;
    int ddbulk = n_nodes++;
    // Extra internal nodes and branches (TNOIMOD=1) for correlated drain and gate noise
    int N1 = n_nodes++;
    int N2 = n_nodes;

    // branch(N1) NI;
    // branch(N1) NR;
    // branch(N1) NC;
    // Variable initialization to prevent hidden states
    CDSCDR_i = 0.0;
    L_WLN1 = 0.0;
    PTWGR_i = 0.0;
    UAR_i = 0.0;
    UCSR_i = 0.0;
    UD_a = 0.0;
    W_WWN1 = 0.0;
    Inv_sa = 0.0;
    eta_stress = 0.0;
    local_sca = 0.0;
    M0_i = 0.0;
    M0_t = 0.0;
    ETA0EDGE_i = 0.0;
    KT2EDGE_i = 0.0;
    K2EDGE_i = 0.0;
    Mnud1 = 0.0;
    C0SI_i = 0.0;
    C0SISAT1_i = 0.0;
    IsubDR = 0.0;
    gmin = simparam("gmin", 0.0);
    ETA0R_i = 0.0;
    PCLMR_i = 0.0;
    PTWGR_t = 0.0;
    UAR_t = 0.0;
    UCSR_t = 0.0;
    VSATR_i = 0.0;
    Inv_sb = 0.0;
    FNPowerAtedge = 0.0;
    local_scb = 0.0;
    K01_i = 0.0;
    CITEDGE_i = 0.0;
    ETABEDGE_i = 0.0;
    KT1EXPEDGE_i = 0.0;
    KVTH0EDGE_i = 0.0;
    C0_i = 0.0;
    C0SI1_i = 0.0;
    C0SISAT_t = 0.0;
    rdstemphv = 1.0;
    ETA0R_t = 0.0;
    PDIBLCR_i = 0.0;
    U0R_i = 0.0;
    UCR_i = 0.0;
    UDR_i = 0.0;
    VSATR_t = 0.0;
    vth0_stress_EDGE = 0.0;
    eta_stress_EDGE = 0.0;
    local_scc = 0.0;
    M01_i = 0.0;
    CDSCDEDGE_i = 0.0;
    KT1EDGE_i = 0.0;
    TNFACTOREDGE_i = 0.0;
    STK2EDGE_i = 0.0;
    C01_i = 0.0;
    C0SI_t = 0.0;
    rdrift_d = 0.0;
    VDRIFT_t = 1.0;
    L_LLN1 = 0.0;
    PSATR_i = 0.0;
    U0R_t = 0.0;
    UCR_t = 0.0;
    UDR_t = 0.0;
    W_LWN1 = 0.0;
    k2_stress_EDGE = 0.0;
    K0_i = 0.0;
    K0_t = 0.0;
    CDSCBEDGE_i = 0.0;
    KT1LEDGE_i = 0.0;
    TETA0EDGE_i = 0.0;
    STETA0EDGE_i = 0.0;
    C0_t = 0.0;
    C0SISAT_i = 0.0;
    rdrift_s = 0.0;
    K2EDGEWE_i = 0.0;
    KVTH0EDGEWE_i = 0.0;
    temp_ADeff = 0.0;
    temp_ASeff = 0.0;
    temp_PDeff = 0.0;
    temp_PSeff = 0.0;
    AbulkIV = 1.0;
    AbulkCV = 1.0;
    gdpr = 0.0;
    gspr = 0.0;
    gdrift_d = 0.0;
    gdrift_s = 0.0;
    Vd1 = 0.0;
    Vs1 = 0.0;
    idrift_sat_d = 0.0;
    ln_T1_T2 = 0.0;
    Iii = 0.0;
    Vdseffii = 0.0;
    BETA0R_t = 0.0;
    ALPHA0R_i = 0.0;
    BETA0R_i = 0.0;
    Vb_cm = 0.0;

    // Bias-independent calculations
    if (TYPE == NTYPE) {
        devsign = 1;
    } else {
        devsign = -1;
    }

    // Constants
    epssi = EPSRSUB * P_EPS0;
    epsox = EPSROX * P_EPS0;
    Cox = EPSROX * P_EPS0 / TOXE;
    epsratio = EPSRSUB / EPSROX;

    // Physical oxide thickness
    if (!param_given(TOXP)) {
        BSIMBULKTOXP = (TOXE * EPSROX / 3.9) - DTOX;
    } else {
        BSIMBULKTOXP = TOXP;
    }
    L_mult = L * LMLT;
    W_mult = W * WMLT;
    Lnew = L_mult + XL;
    if (Lnew <= 0.0) {
        // error("Fatal: Ldrawn * LMLT + XL = %e for %M is non-positive", Lnew);
    }
    W_by_NF = W_mult / NF;
    Wnew = W_by_NF + XW;
    if (Wnew <= 0.0) {
        // error("Fatal: W / NF * WMLT + XW = %e for %M is non-positive", Wnew);
    }

    // Leff and Weff for I-V
    L_LLN = pow(Lnew, -LLN);
    W_LWN = pow(Wnew, -LWN);
    LW_LLN_LWN = L_LLN * W_LWN;
    dLIV = LINT + LL * L_LLN + LW * W_LWN + LWL * LW_LLN_LWN;
    L_WLN = pow(Lnew, -WLN);
    W_WWN = pow(Wnew, -WWN);
    LW_WLN_WWN = L_WLN * W_WWN;
    dWIV = WINT + WL * L_WLN + WW * W_WWN + WWL * LW_WLN_WWN;
    Leff = Lnew - 2.0 * dLIV;
    if (Leff <= 0.0) {
        // error("Fatal: Effective channel length = %e for  %M is non-positive",
        // Leff);
    } else if (Leff <= 1.0e-9) {
        // strobe("Warning: Effective channel length = %e for %M is <= 1.0e-9.
        // Recommended Leff >= 1e-8", Leff);
    }
    Weff = Wnew - 2.0 * dWIV;
    if (Weff <= 0.0) {
        // error("Fatal: Effective channel Width = %e for %M is non-positive",
        // Weff);
    } else if (Weff <= 1.0e-9) {
        // strobe("Warning: Effective channel width = %e for %M is <= 1.0e-9.
        // Recommended Weff >= 1e-8", Weff);
    }

    // Leff and Weff for C-V
    dLCV = DLC + LLC * L_LLN + LWC * W_LWN + LWLC * LW_LLN_LWN;
    dWCV = DWC + WLC * L_WLN + WWC * W_WWN + WWLC * LW_WLN_WWN;
    Lact = Lnew - 2.0 * dLCV;
    if (Lact <= 0.0) {
        // error("Fatal: Effective channel length for C-V = %e for %M is
        // non-positive", Lact);
    } else if (Lact <= 1.0e-9) {
        // strobe("Warning: Effective channel length for C-V = %e for %M is
        // <= 1.0e-9. Recommended Lact >= 1e-8", Lact);
    }
    Wact = Wnew - 2.0 * dWCV;
    if (Wact <= 0.0) {
        // error("Fatal: Effective channel width for C-V = %e for %M is
        // non-positive", Wact);
    } else if (Wact <= 1.0e-9) {
        // strobe("Warning: Effective channel width for C-V = %e for %M is
        // <= 1.0e-9. Recommended Wact >= 1e-8", Wact);
    }

    // Weffcj for diode, GIDL etc.
    dWJ = DWJ + WLC / pow(Lnew, WLN) + WWC / pow(Wnew, WWN) + WWLC / pow(Lnew, WLN) / pow(Wnew, WWN);
    Weffcj = Wnew - 2.0 * dWJ;
    if (Weffcj <= 0.0) {
        // error("Fatal: Effective channel width for S/D junctions = %e for %M is
        // non-positive", Weffcj);
    }
    Inv_L = 1.0e-6 / Leff;
    Inv_W = 1.0e-6 / Weff;
    Inv_Lact = 1.0e-6 / Lact;
    Inv_Wact = 1.0e-6 / Wact;
    Inv_Llong = 1.0e-6 / LLONG;
    Inv_Wwide = 1.0e-6 / WWIDE;
    Inv_WL = Inv_L * Inv_W;

    // Effective length and width for binning
    L_LLN1 = L_LLN;
    L_WLN1 = L_WLN;
    if (DLBIN != 0.0) {
        if (DLBIN <= -Lnew) {
            // error("Fatal: DLBIN for %M = %e is <= -Ldrawn * LMLT", DLBIN);
        } else {
            L_LLN1 = pow(Lnew + DLBIN, -LLN);
            L_WLN1 = pow(Lnew + DLBIN, -WLN);
        }
    }
    W_LWN1 = W_LWN;
    W_WWN1 = W_WWN;
    if (DWBIN != 0.0) {
        if (DWBIN <= -Wnew) {
            // error("Fatal: DWBIN for %M = %e is <= -Wdrawn * WMLT", DWBIN);
        } else {
            W_LWN1 = pow(Wnew + DWBIN, -LWN);
            W_WWN1 = pow(Wnew + DWBIN, -WWN);
        }
    }
    LW_LLN_LWN1 = L_LLN1 * W_LWN1;
    dLB = LINT + LL * L_LLN1 + LW * W_LWN1 + LWL * LW_LLN_LWN1;
    LW_WLN_WWN1 = L_WLN1 * W_WWN1;
    dWB = WINT + WL * L_WLN1 + WW * W_WWN1 + WWL * LW_WLN_WWN1;
    Leff1 = Lnew - 2.0 * dLB + DLBIN;
    if (Leff1 <= 0.0) {
        // error("Fatal: Effective channel length for binning = %e for %M is
        // non-positive", Leff1);
    }
    Weff1 = Wnew - 2.0 * dWB + DWBIN;
    if (Weff1 <= 0.0) {
        // error("Fatal: Effective channel width for binning = %e for %M is
        // non-positive", Weff1);
    }
    if (BINUNIT == 1) {
        BIN_L = 1.0e-6 / Leff1;
        BIN_W = 1.0e-6 / Weff1;
    } else {
        BIN_L = 1.0 / Leff1;
        BIN_W = 1.0 / Weff1;
    }
    BIN_WL = BIN_L * BIN_W;
    VFB_i = VFB + BIN_L * LVFB + BIN_W * WVFB + BIN_WL * PVFB;
    VFBCV_i = VFBCV + BIN_L * LVFBCV + BIN_W * WVFBCV + BIN_WL * PVFBCV;
    NSD_i = NSD + BIN_L * LNSD + BIN_W * WNSD + BIN_WL * PNSD;
    NDEP_i = NDEP + BIN_L * LNDEP + BIN_W * WNDEP + BIN_WL * PNDEP;
    NDEPCV_i = NDEPCV + BIN_L * LNDEPCV + BIN_W * WNDEPCV + BIN_WL * PNDEPCV;
    NGATE_i = NGATE + BIN_L * LNGATE + BIN_W * WNGATE + BIN_WL * PNGATE;
    CIT_i = CIT + BIN_L * LCIT + BIN_W * WCIT + BIN_WL * PCIT;
    NFACTOR_i = NFACTOR + BIN_L * LNFACTOR + BIN_W * WNFACTOR + BIN_WL * PNFACTOR;
    CDSCD_i = CDSCD + BIN_L * LCDSCD + BIN_W * WCDSCD + BIN_WL * PCDSCD;
    CDSCB_i = CDSCB + BIN_L * LCDSCB + BIN_W * WCDSCB + BIN_WL * PCDSCB;
    DVTP0_i = DVTP0 + BIN_L * LDVTP0 + BIN_W * WDVTP0 + BIN_WL * PDVTP0;
    DVTP1_i = DVTP1 + BIN_L * LDVTP1 + BIN_W * WDVTP1 + BIN_WL * PDVTP1;
    DVTP2_i = DVTP2 + BIN_L * LDVTP2 + BIN_W * WDVTP2 + BIN_WL * PDVTP2;
    DVTP3_i = DVTP3 + BIN_L * LDVTP3 + BIN_W * WDVTP3 + BIN_WL * PDVTP3;
    DVTP4_i = DVTP4 + BIN_L * LDVTP4 + BIN_W * WDVTP4 + BIN_WL * PDVTP4;
    DVTP5_i = DVTP5 + BIN_L * LDVTP5 + BIN_W * WDVTP5 + BIN_WL * PDVTP5;
    K2_i = K2 + BIN_L * LK2 + BIN_W * WK2 + BIN_WL * PK2;
    K1_i = K1 + BIN_L * LK1 + BIN_W * WK1 + BIN_WL * PK1;
    XJ_i = XJ + BIN_L * LXJ + BIN_W * WXJ + BIN_WL * PXJ;
    PHIN_i = PHIN + BIN_L * LPHIN + BIN_W * WPHIN + BIN_WL * PPHIN;
    ETA0_i = ETA0 + BIN_L * LETA0 + BIN_W * WETA0 + BIN_WL * PETA0;
    ETAB_i = ETAB + BIN_L * LETAB + BIN_W * WETAB + BIN_WL * PETAB;
    DELTA_i = DELTA + BIN_L * LDELTA + BIN_W * WDELTA + BIN_WL * PDELTA;
    U0_i = U0 + BIN_L * LU0 + BIN_W * WU0 + BIN_WL * PU0;
    UA_i = UA + BIN_L * LUA + BIN_W * WUA + BIN_WL * PUA;
    UD_i = UD + BIN_L * LUD + BIN_W * WUD + BIN_WL * PUD;
    EU_i = EU + BIN_L * LEU + BIN_W * WEU + BIN_WL * PEU;
    UCS_i = UCS + BIN_L * LUCS + BIN_W * WUCS + BIN_WL * PUCS;
    UC_i = UC + BIN_L * LUC + BIN_W * WUC + BIN_WL * PUC;
    PCLM_i = PCLM + BIN_L * LPCLM + BIN_W * WPCLM + BIN_WL * PPCLM;
    PCLMCV_i = PCLMCV + BIN_L * LPCLMCV + BIN_W * WPCLMCV + BIN_WL * PPCLMCV;
    RSW_i = RSW + BIN_L * LRSW + BIN_W * WRSW + BIN_WL * PRSW;
    RDW_i = RDW + BIN_L * LRDW + BIN_W * WRDW + BIN_WL * PRDW;
    PRWG_i = PRWG + BIN_L * LPRWG + BIN_W * WPRWG + BIN_WL * PPRWG;
    PRWB_i = PRWB + BIN_L * LPRWB + BIN_W * WPRWB + BIN_WL * PPRWB;
    WR_i = WR + BIN_L * LWR + BIN_W * WWR + BIN_WL * PWR;
    RSWMIN_i = RSWMIN + BIN_L * LRSWMIN + BIN_W * WRSWMIN + BIN_WL * PRSWMIN;
    RDWMIN_i = RDWMIN + BIN_L * LRDWMIN + BIN_W * WRDWMIN + BIN_WL * PRDWMIN;
    RDSW_i = RDSW + BIN_L * LRDSW + BIN_W * WRDSW + BIN_WL * PRDSW;
    RDSWMIN_i = RDSWMIN + BIN_L * LRDSWMIN + BIN_W * WRDSWMIN + BIN_WL * PRDSWMIN;
    PTWG_i = PTWG + BIN_L * LPTWG + BIN_W * WPTWG + BIN_WL * PPTWG;
    PDIBLC_i = PDIBLC + BIN_L * LPDIBLC + BIN_W * WPDIBLC + BIN_WL * PPDIBLC;
    PDIBLCB_i = PDIBLCB + BIN_L * LPDIBLCB + BIN_W * WPDIBLCB + BIN_WL * PPDIBLCB;
    PSCBE1_i = PSCBE1 + BIN_L * LPSCBE1 + BIN_W * WPSCBE1 + BIN_WL * PPSCBE1;
    PSCBE2_i = PSCBE2 + BIN_L * LPSCBE2 + BIN_W * WPSCBE2 + BIN_WL * PPSCBE2;
    PDITS_i = PDITS + BIN_L * LPDITS + BIN_W * WPDITS + BIN_WL * PPDITS;
    PDITSD_i = PDITSD + BIN_L * LPDITSD + BIN_W * WPDITSD + BIN_WL * PPDITSD;
    FPROUT_i = FPROUT + BIN_L * LFPROUT + BIN_W * WFPROUT + BIN_WL * PFPROUT;
    PVAG_i = PVAG + BIN_L * LPVAG + BIN_W * WPVAG + BIN_WL * PPVAG;
    VSAT_i = VSAT + BIN_L * LVSAT + BIN_W * WVSAT + BIN_WL * PVSAT;
    PSAT_i = PSAT + BIN_L * LPSAT + BIN_W * WPSAT + BIN_WL * PPSAT;
    VSATCV_i = VSATCV + BIN_L * LVSATCV + BIN_W * WVSATCV + BIN_WL * PVSATCV;
    CF_i = CF + BIN_L * LCF + BIN_W * WCF + BIN_WL * PCF;
    CGSL_i = CGSL + BIN_L * LCGSL + BIN_W * WCGSL + BIN_WL * PCGSL;
    CGDL_i = CGDL + BIN_L * LCGDL + BIN_W * WCGDL + BIN_WL * PCGDL;
    CKAPPAS_i = CKAPPAS + BIN_L * LCKAPPAS + BIN_W * WCKAPPAS + BIN_WL * PCKAPPAS;
    CKAPPAD_i = CKAPPAD + BIN_L * LCKAPPAD + BIN_W * WCKAPPAD + BIN_WL * PCKAPPAD;
    ALPHA0_i = ALPHA0 + BIN_L * LALPHA0 + BIN_W * WALPHA0 + BIN_WL * PALPHA0;
    BETA0_i = BETA0 + BIN_L * LBETA0 + BIN_W * WBETA0 + BIN_WL * PBETA0;
    KVTH0WE_i = KVTH0WE + BIN_L * LKVTH0WE + BIN_W * WKVTH0WE + BIN_WL * PKVTH0WE;
    K2WE_i = K2WE + BIN_L * LK2WE + BIN_W * WK2WE + BIN_WL * PK2WE;
    KU0WE_i = KU0WE + BIN_L * LKU0WE + BIN_W * WKU0WE + BIN_WL * PKU0WE;
    AGIDL_i = AGIDL + BIN_L * LAGIDL + BIN_W * WAGIDL + BIN_WL * PAGIDL;
    BGIDL_i = BGIDL + BIN_L * LBGIDL + BIN_W * WBGIDL + BIN_WL * PBGIDL;
    CGIDL_i = CGIDL + BIN_L * LCGIDL + BIN_W * WCGIDL + BIN_WL * PCGIDL;
    EGIDL_i = EGIDL + BIN_L * LEGIDL + BIN_W * WEGIDL + BIN_WL * PEGIDL;
    AGISL_i = AGISL + BIN_L * LAGISL + BIN_W * WAGISL + BIN_WL * PAGISL;
    BGISL_i = BGISL + BIN_L * LBGISL + BIN_W * WBGISL + BIN_WL * PBGISL;
    CGISL_i = CGISL + BIN_L * LCGISL + BIN_W * WCGISL + BIN_WL * PCGISL;
    EGISL_i = EGISL + BIN_L * LEGISL + BIN_W * WEGISL + BIN_WL * PEGISL;
    UTE_i = UTE + BIN_L * LUTE + BIN_W * WUTE + BIN_WL * PUTE;
    UA1_i = UA1 + BIN_L * LUA1 + BIN_W * WUA1 + BIN_WL * PUA1;
    UC1_i = UC1 + BIN_L * LUC1 + BIN_W * WUC1 + BIN_WL * PUC1;
    UD1_i = UD1 + BIN_L * LUD1 + BIN_W * WUD1 + BIN_WL * PUD1;
    EU1_i = EU1 + BIN_L * LEU1 + BIN_W * WEU1 + BIN_WL * PEU1;
    UCSTE_i = UCSTE + BIN_L * LUCSTE + BIN_W * WUCSTE + BIN_WL * PUCSTE;
    PRT_i = PRT + BIN_L * LPRT + BIN_W * WPRT + BIN_WL * PPRT;
    AT_i = AT + BIN_L * LAT + BIN_W * WAT + BIN_WL * PAT;
    PTWGT_i = PTWGT + BIN_L * LPTWGT + BIN_W * WPTWGT + BIN_WL * PPTWGT;
    IIT_i = IIT + BIN_L * LIIT + BIN_W * WIIT + BIN_WL * PIIT;
    TGIDL_i = TGIDL + BIN_L * LTGIDL + BIN_W * WTGIDL + BIN_WL * PTGIDL;
    IGT_i = IGT + BIN_L * LIGT + BIN_W * WIGT + BIN_WL * PIGT;
    AIGBINV_i = AIGBINV + BIN_L * LAIGBINV + BIN_W * WAIGBINV + BIN_WL * PAIGBINV;
    BIGBINV_i = BIGBINV + BIN_L * LBIGBINV + BIN_W * WBIGBINV + BIN_WL * PBIGBINV;
    CIGBINV_i = CIGBINV + BIN_L * LCIGBINV + BIN_W * WCIGBINV + BIN_WL * PCIGBINV;
    EIGBINV_i = EIGBINV + BIN_L * LEIGBINV + BIN_W * WEIGBINV + BIN_WL * PEIGBINV;
    NIGBINV_i = NIGBINV + BIN_L * LNIGBINV + BIN_W * WNIGBINV + BIN_WL * PNIGBINV;
    AIGBACC_i = AIGBACC + BIN_L * LAIGBACC + BIN_W * WAIGBACC + BIN_WL * PAIGBACC;
    BIGBACC_i = BIGBACC + BIN_L * LBIGBACC + BIN_W * WBIGBACC + BIN_WL * PBIGBACC;
    CIGBACC_i = CIGBACC + BIN_L * LCIGBACC + BIN_W * WCIGBACC + BIN_WL * PCIGBACC;
    NIGBACC_i = NIGBACC + BIN_L * LNIGBACC + BIN_W * WNIGBACC + BIN_WL * PNIGBACC;
    AIGC_i = AIGC + BIN_L * LAIGC + BIN_W * WAIGC + BIN_WL * PAIGC;
    BIGC_i = BIGC + BIN_L * LBIGC + BIN_W * WBIGC + BIN_WL * PBIGC;
    CIGC_i = CIGC + BIN_L * LCIGC + BIN_W * WCIGC + BIN_WL * PCIGC;
    AIGS_i = AIGS + BIN_L * LAIGS + BIN_W * WAIGS + BIN_WL * PAIGS;
    BIGS_i = BIGS + BIN_L * LBIGS + BIN_W * WBIGS + BIN_WL * PBIGS;
    CIGS_i = CIGS + BIN_L * LCIGS + BIN_W * WCIGS + BIN_WL * PCIGS;
    AIGD_i = AIGD + BIN_L * LAIGD + BIN_W * WAIGD + BIN_WL * PAIGD;
    BIGD_i = BIGD + BIN_L * LBIGD + BIN_W * WBIGD + BIN_WL * PBIGD;
    CIGD_i = CIGD + BIN_L * LCIGD + BIN_W * WCIGD + BIN_WL * PCIGD;
    POXEDGE_i = POXEDGE + BIN_L * LPOXEDGE + BIN_W * WPOXEDGE + BIN_WL * PPOXEDGE;
    DLCIG_i = DLCIG + BIN_L * LDLCIG + BIN_W * WDLCIG + BIN_WL * PDLCIG;
    DLCIGD_i = DLCIGD + BIN_L * LDLCIGD + BIN_W * WDLCIGD + BIN_WL * PDLCIGD;
    NTOX_i = NTOX + BIN_L * LNTOX + BIN_W * WNTOX + BIN_WL * PNTOX;
    KT1_i = KT1 + BIN_L * LKT1 + BIN_W * WKT1 + BIN_WL * PKT1;
    KT2_i = KT2 + BIN_L * LKT2 + BIN_W * WKT2 + BIN_WL * PKT2;
    PSATB_i = PSATB + BIN_L * LPSATB + BIN_W * WPSATB + BIN_WL * PPSATB;
    A1_i = A1 + BIN_L * LA1 + BIN_W * WA1 + BIN_WL * PA1;
    A11_i = A11 + BIN_L * LA11 + BIN_W * WA11 + BIN_WL * PA11;
    A2_i = A2 + BIN_L * LA2 + BIN_W * WA2 + BIN_WL * PA2;
    A21_i = A21 + BIN_L * LA21 + BIN_W * WA21 + BIN_WL * PA21;
    K0_i = K0 + BIN_L * LK0 + BIN_W * WK0 + BIN_WL * PK0;
    M0_i = M0 + BIN_L * LM0 + BIN_W * WM0 + BIN_WL * PM0;
    K01_i = K01 + BIN_L * LK01 + BIN_W * WK01 + BIN_WL * PK01;
    M01_i = M01 + BIN_L * LM01 + BIN_W * WM01 + BIN_WL * PM01;
    NFACTOREDGE_i = NFACTOREDGE + BIN_L * LNFACTOREDGE + BIN_W * WNFACTOREDGE + BIN_WL * PNFACTOREDGE;
    NDEPEDGE_i = NDEPEDGE + BIN_L * LNDEPEDGE + BIN_W * WNDEPEDGE + BIN_WL * PNDEPEDGE;
    CITEDGE_i = CITEDGE + BIN_L * LCITEDGE + BIN_W * WCITEDGE + BIN_WL * PCITEDGE;
    CDSCDEDGE_i = CDSCDEDGE + BIN_L * LCDSCDEDGE + BIN_W * WCDSCDEDGE + BIN_WL * PCDSCDEDGE;
    CDSCBEDGE_i = CDSCBEDGE + BIN_L * LCDSCBEDGE + BIN_W * WCDSCBEDGE + BIN_WL * PCDSCBEDGE;
    ETA0EDGE_i = ETA0EDGE + BIN_L * LETA0EDGE + BIN_W * WETA0EDGE + BIN_WL * PETA0EDGE;
    ETABEDGE_i = ETABEDGE + BIN_L * LETABEDGE + BIN_W * WETABEDGE + BIN_WL * PETABEDGE;
    KT1EDGE_i = KT1EDGE + BIN_L * LKT1EDGE + BIN_W * WKT1EDGE + BIN_WL * PKT1EDGE;
    KT1LEDGE_i = KT1LEDGE + BIN_L * LKT1LEDGE + BIN_W * WKT1LEDGE + BIN_WL * PKT1LEDGE;
    KT2EDGE_i = KT2EDGE + BIN_L * LKT2EDGE + BIN_W * WKT2EDGE + BIN_WL * PKT2EDGE;
    KT1EXPEDGE_i = KT1EXPEDGE + BIN_L * LKT1EXPEDGE + BIN_W * WKT1EXPEDGE + BIN_WL * PKT1EXPEDGE;
    TNFACTOREDGE_i = TNFACTOREDGE + BIN_L * LTNFACTOREDGE + BIN_W * WTNFACTOREDGE + BIN_WL * PTNFACTOREDGE;
    TETA0EDGE_i = TETA0EDGE + BIN_L * LTETA0EDGE + BIN_W * WTETA0EDGE + BIN_WL * PTETA0EDGE;
    K2EDGE_i = K2EDGE + BIN_L * LK2EDGE + BIN_W * WK2EDGE + BIN_WL * PK2EDGE;
    KVTH0EDGE_i = KVTH0EDGE + BIN_L * LKVTH0EDGE + BIN_W * WKVTH0EDGE + BIN_WL * PKVTH0EDGE;
    K2EDGEWE_i = K2EDGEWE + BIN_L * LK2EDGEWE + BIN_W * WK2EDGEWE + BIN_WL * PK2EDGEWE;
    KVTH0EDGEWE_i = KVTH0EDGEWE + BIN_L * LKVTH0EDGEWE + BIN_W * WKVTH0EDGEWE + BIN_WL * PKVTH0EDGEWE;
    STK2EDGE_i = STK2EDGE + BIN_L * LSTK2EDGE + BIN_W * WSTK2EDGE + BIN_WL * PSTK2EDGE;
    STETA0EDGE_i = STETA0EDGE + BIN_L * LSTETA0EDGE + BIN_W * WSTETA0EDGE + BIN_WL * PSTETA0EDGE;
    C0_i = C0 + BIN_L * LC0 + BIN_W * WC0 + BIN_WL * PC0;
    C01_i = C01 + BIN_L * LC01 + BIN_W * WC01 + BIN_WL * PC01;
    C0SI_i = C0SI + BIN_L * LC0SI + BIN_W * WC0SI + BIN_WL * PC0SI;
    C0SI1_i = C0SI1 + BIN_L * LC0SI1 + BIN_W * WC0SI1 + BIN_WL * PC0SI1;
    C0SISAT_i = C0SISAT + BIN_L * LC0SISAT + BIN_W * WC0SISAT + BIN_WL * PC0SISAT;
    C0SISAT1_i = C0SISAT1 + BIN_L * LC0SISAT1 + BIN_W * WC0SISAT1 + BIN_WL * PC0SISAT1;
    NOIA3_i = NOIA3 + BIN_L * LNOIA3 + BIN_W * WNOIA3 + BIN_WL * PNOIA3;
    QSREF_i = QSREF + BIN_L * LQSREF + BIN_W * WQSREF + BIN_WL * PQSREF;
    MPOWER_i = MPOWER + BIN_L * LMPOWER + BIN_W * WMPOWER + BIN_WL * PMPOWER;

    if (ASYMMOD != 0) {
        CDSCDR_i = CDSCDR + BIN_L * LCDSCDR + BIN_W * WCDSCDR + BIN_WL * PCDSCDR;
        ETA0R_i = ETA0R + BIN_L * LETA0R + BIN_W * WETA0R + BIN_WL * PETA0R;
        U0R_i = U0R + BIN_L * LU0R + BIN_W * WU0R + BIN_WL * PU0R;
        UAR_i = UAR + BIN_L * LUAR + BIN_W * WUAR + BIN_WL * PUAR;
        UDR_i = UDR + BIN_L * LUDR + BIN_W * WUDR + BIN_WL * PUDR;
        UCSR_i = UCSR + BIN_L * LUCSR + BIN_W * WUCSR + BIN_WL * PUCSR;
        UCR_i = UCR + BIN_L * LUCR + BIN_W * WUCR + BIN_WL * PUCR;
        PCLMR_i = PCLMR + BIN_L * LPCLMR + BIN_W * WPCLMR + BIN_WL * PPCLMR;
        PDIBLCR_i = PDIBLCR + BIN_L * LPDIBLCR + BIN_W * WPDIBLCR + BIN_WL * PPDIBLCR;
        VSATR_i = VSATR + BIN_L * LVSATR + BIN_W * WVSATR + BIN_WL * PVSATR;
        PSATR_i = PSATR + BIN_L * LPSATR + BIN_W * WPSATR + BIN_WL * PPSATR;
        PTWGR_i = PTWGR + BIN_L * LPTWGR + BIN_W * WPTWGR + BIN_WL * PPTWGR;
        ALPHA0R_i = ALPHA0R + BIN_L * LALPHA0R + BIN_W * WALPHA0R + BIN_WL * PALPHA0R;
        BETA0R_i = BETA0R + BIN_L * LBETA0R + BIN_W * WBETA0R + BIN_WL * PBETA0R;
    }

    // Geometrical scaling
    T0 = NDEPL1 * fmax(pow(Inv_L, NDEPLEXP1) - pow(Inv_Llong, NDEPLEXP1), 0.0) + NDEPL2 * fmax(pow(Inv_L, NDEPLEXP2) - pow(Inv_Llong, NDEPLEXP2), 0.0);
    T1 = NDEPW * fmax(pow(Inv_W, NDEPWEXP) - pow(Inv_Wwide, NDEPWEXP), 0.0) + NDEPWL * pow(Inv_W * Inv_L, NDEPWLEXP);
    NDEP_i = NDEP_i * (1.0 + T0 + T1);
    T0 = NFACTORL * fmax(pow(Inv_L, NFACTORLEXP) - pow(Inv_Llong, NFACTORLEXP), 0.0);
    T1 = NFACTORW * fmax(pow(Inv_W, NFACTORWEXP) - pow(Inv_Wwide, NFACTORWEXP), 0.0) + NFACTORWL * pow(Inv_WL, NFACTORWLEXP);
    NFACTOR_i = NFACTOR_i * (1.0 + T0 + T1);
    T0 = (1.0 + CDSCDL * fmax(pow(Inv_L, CDSCDLEXP) - pow(Inv_Llong, CDSCDLEXP), 0.0));
    CDSCD_i = CDSCD_i * T0;
    if (ASYMMOD != 0) {
        CDSCDR_i = CDSCDR_i * T0;
    }
    CDSCB_i = CDSCB_i * (1.0 + CDSCBL * fmax(pow(Inv_L, CDSCBLEXP) - pow(Inv_Llong, CDSCBLEXP), 0.0));
    U0_i = MULU0 * U0_i;
    if (MOBSCALE != 1) {
        if (U0LEXP > 0.0) {
            U0_i = U0_i * (1.0 - U0L * fmax(pow(Inv_L, U0LEXP) - pow(Inv_Llong, U0LEXP), 0.0));
            if (ASYMMOD != 0) {
                U0R_i = U0R_i * (1.0 - U0L * fmax(pow(Inv_L, U0LEXP) - pow(Inv_Llong, U0LEXP), 0.0));
            }
        } else {
            U0_i = U0_i * (1.0 - U0L);
            if (ASYMMOD != 0) {
                U0R_i = U0R_i * (1.0 - U0L);
            }
        }
    } else {
        U0_i = U0_i * (1.0 - (UP1 * lexp(-Leff / LP1)) - (UP2 * lexp(-Leff / LP2)));
        if (ASYMMOD != 0) {
            U0R_i = U0R_i * (1.0 - (UP1 * lexp(-Leff / LP1)) - (UP2 * lexp(-Leff / LP2)));
        }
    }
    T0 = UAL * fmax(pow(Inv_L, UALEXP) - pow(Inv_Llong, UALEXP), 0.0);
    T1 = UAW * fmax(pow(Inv_W, UAWEXP) - pow(Inv_Wwide, UAWEXP), 0.0) + UAWL * pow(Inv_WL, UAWLEXP);
    UA_i = UA_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        UAR_i = UAR_i * (1.0 + T0 + T1);
    }
    T0 = EUL * fmax(pow(Inv_L, EULEXP) - pow(Inv_Llong, EULEXP), 0.0);
    T1 = EUW * fmax(pow(Inv_W, EUWEXP) - pow(Inv_Wwide, EUWEXP), 0.0) + EUWL * pow(Inv_WL, EUWLEXP);
    EU_i = EU_i * (1.0 + T0 + T1);
    T0 = 1.0 + UDL * fmax(pow(Inv_L, UDLEXP) - pow(Inv_Llong, UDLEXP), 0.0);
    UD_i = UD_i * T0;
    if (ASYMMOD != 0) {
        UDR_i = UDR_i * T0;
    }
    T0 = UCL * fmax(pow(Inv_L, UCLEXP) - pow(Inv_Llong, UCLEXP), 0.0);
    T1 = UCW * fmax(pow(Inv_W, UCWEXP) - pow(Inv_Wwide, UCWEXP), 0.0) + UCWL * pow(Inv_WL, UCWLEXP);
    UC_i = UC_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        UCR_i = UCR_i * (1.0 + T0 + T1);
    }
    T0 = fmax(pow(Inv_L, DSUB) - pow(Inv_Llong, DSUB), 0.0);
    ETA0_i = ETA0_i * T0;
    if (ASYMMOD != 0) {
        ETA0R_i = ETA0R_i * T0;
    }
    ETAB_i = ETAB_i * fmax(pow(Inv_L, ETABEXP) - pow(Inv_Llong, ETABEXP), 0.0);
    T0 = 1.0 + PDIBLCL * fmax(pow(Inv_L, PDIBLCLEXP) - pow(Inv_Llong, PDIBLCLEXP), 0.0);
    PDIBLC_i = PDIBLC_i * T0;
    if (ASYMMOD != 0) {
        PDIBLCR_i = PDIBLCR_i * T0;
    }
    T0 = DELTA_i * (1.0 + DELTAL * fmax(pow(Inv_L, DELTALEXP) - pow(Inv_Llong, DELTALEXP), 0.0));
    DELTA_i = fmin(T0, 0.5);
    FPROUT_i = FPROUT_i * (1.0 + FPROUTL * fmax(pow(Inv_L, FPROUTLEXP) - pow(Inv_Llong, FPROUTLEXP), 0.0));
    T0 = (1.0 + PCLML * fmax(pow(Inv_L, PCLMLEXP) - pow(Inv_Llong, PCLMLEXP), 0.0));
    PCLM_i = PCLM_i * T0;
    PCLM_i = fmax(PCLM_i, 0.0);
    if (ASYMMOD != 0) {
        PCLMR_i = PCLMR_i * T0;
        PCLMR_i = fmax(PCLMR_i, 0.0);
    }
    T0 = VSATL * fmax(pow(Inv_L, VSATLEXP) - pow(Inv_Llong, VSATLEXP), 0.0);
    T1 = VSATW * fmax(pow(Inv_W, VSATWEXP) - pow(Inv_Wwide, VSATWEXP), 0.0) + VSATWL * pow(Inv_WL, VSATWLEXP);
    VSAT_i = VSAT_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        VSATR_i = VSATR_i * (1.0 + T0 + T1);
    }
    PSAT_i = fmax(PSAT_i * (1.0 + PSATL * fmax(pow(Inv_L, PSATLEXP) - pow(Inv_Llong, PSATLEXP), 0.0)),
        0.25);
    if (ASYMMOD != 0) {
        PSATR_i = fmax(PSATR_i * (1.0 + PSATL * fmax(pow(Inv_L, PSATLEXP) - pow(Inv_Llong, PSATLEXP), 0.0)),
            0.25);
    }
    T0 = (1.0 + PTWGL * fmax(pow(Inv_L, PTWGLEXP) - pow(Inv_Llong, PTWGLEXP), 0.0));
    PTWG_i = PTWG_i * T0;
    if (ASYMMOD != 0) {
        PTWGR_i = PTWGR_i * T0;
    }
    // Geometrical scaling for Impact Ionization parameters
    T0 = ALPHA0L * fmax(pow(Inv_L, ALPHA0LEXP) - pow(Inv_Llong, ALPHA0LEXP), 0.0);
    T1 = ALPHA0W * fmax(pow(Inv_W, ALPHA0WEXP) - pow(Inv_Wwide, ALPHA0WEXP), 0.0);
    ALPHA0_i = ALPHA0_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        ALPHA0R_i = ALPHA0R_i * (1.0 + T0 + T1);
    }
    T1 = BETA0W * fmax(pow(Inv_W, BETA0WEXP) - pow(Inv_Wwide, BETA0WEXP), 0.0);
    BETA0_i = BETA0_i * (1.0 + T1);
    T1 = BETA1W * fmax(pow(Inv_W, BETA1WEXP) - pow(Inv_Wwide, BETA1WEXP), 0.0);
    BETA1_i = BETA1;
    BETA1_i = BETA1_i * (1.0 + T1);
    T1 = BETA2W * fmax(pow(Inv_W, BETA2WEXP) - pow(Inv_Wwide, BETA2WEXP), 0.0);
    BETA2_i = BETA2;
    BETA2_i = BETA2_i * (1.0 + T1);
    // End of Geometrical scaling for Impact Ionization parameters
    AGIDL_i = AGIDL_i * (1.0 + AGIDLL * Inv_L + AGIDLW * Inv_W);
    AGISL_i = AGISL_i * (1.0 + AGISLL * Inv_L + AGISLW * Inv_W);
    AIGC_i = AIGC_i * (1.0 + AIGCL * Inv_L + AIGCW * Inv_W);
    AIGS_i = AIGS_i * (1.0 + AIGSL * Inv_L + AIGSW * Inv_W);
    AIGD_i = AIGD_i * (1.0 + AIGDL * Inv_L + AIGDW * Inv_W);
    PIGCD_i = PIGCD * (1.0 + PIGCDL * Inv_L);
    T0 = NDEPCVL1 * fmax(pow(Inv_Lact, NDEPCVLEXP1) - pow(Inv_Llong, NDEPCVLEXP1), 0.0) + NDEPCVL2 * fmax(pow(Inv_Lact, NDEPCVLEXP2) - pow(Inv_Llong, NDEPCVLEXP2), 0.0);
    T1 = NDEPCVW * fmax(pow(Inv_Wact, NDEPCVWEXP) - pow(Inv_Wwide, NDEPCVWEXP), 0.0) + NDEPCVWL * pow(Inv_Wact * Inv_Lact, NDEPCVWLEXP);
    NDEPCV_i = NDEPCV_i * (1.0 + T0 + T1);
    T0 = VFBL * fmax(pow(Inv_Lact, VFBLEXP) - pow(Inv_Llong, VFBLEXP), 0.0);
    T1 = VFBW * fmax(pow(Inv_Wact, VFBWEXP) - pow(Inv_Wwide, VFBWEXP), 0.0) + VFBWL * pow(Inv_WL, VFBWLEXP);
    VFB_i = VFB_i * (1.0 + T0 + T1);
    T0 = VFBCVL * fmax(pow(Inv_Lact, VFBCVLEXP) - pow(Inv_Llong, VFBCVLEXP), 0.0);
    T1 = VFBCVW * fmax(pow(Inv_Wact, VFBCVWEXP) - pow(Inv_Wwide, VFBCVWEXP), 0.0) + VFBCVWL * pow(Inv_WL, VFBCVWLEXP);
    VFBCV_i = VFBCV_i * (1.0 + T0 + T1);
    T0 = VSATCVL * fmax(pow(Inv_Lact, VSATCVLEXP) - pow(Inv_Llong, VSATCVLEXP), 0.0);
    T1 = VSATCVW * fmax(pow(Inv_W, VSATCVWEXP) - pow(Inv_Wwide, VSATCVWEXP), 0.0) + VSATCVWL * pow(Inv_WL, VSATCVWLEXP);
    VSATCV_i = VSATCV_i * (1.0 + T0 + T1);
    PCLMCV_i = PCLMCV_i * (1.0 + PCLMCVL * fmax(pow(Inv_Lact, PCLMCVLEXP) - pow(Inv_Llong, PCLMCVLEXP), 0.0));
    PCLMCV_i = fmax(PCLMCV_i, 0.0);
    T0 = K1L * fmax(pow(Inv_L, K1LEXP) - pow(Inv_Llong, K1LEXP), 0.0);
    T1 = K1W * fmax(pow(Inv_W, K1WEXP) - pow(Inv_Wwide, K1WEXP), 0.0) + K1WL * pow(Inv_WL, K1WLEXP);
    K1_i = K1_i * (1.0 + T0 + T1);
    T0 = K2L * fmax(pow(Inv_L, K2LEXP) - pow(Inv_Llong, K2LEXP), 0.0);
    T1 = K2W * fmax(pow(Inv_W, K2WEXP) - pow(Inv_Wwide, K2WEXP), 0.0) + K2WL * pow(Inv_WL, K2WLEXP);
    K2_i = K2_i * (1.0 + T0 + T1);
    PRWB_i = PRWB_i * (1.0 + PRWBL * fmax(pow(Inv_L, PRWBLEXP) - pow(Inv_Llong, PRWBLEXP), 0));
    //
    // Global scaling parameters for temperature
    UTE_i = UTE_i * (1.0 + Inv_L * UTEL);
    UA1_i = UA1_i * (1.0 + Inv_L * UA1L);
    UD1_i = UD1_i * (1.0 + Inv_L * UD1L);
    AT_i = AT_i * (1.0 + Inv_L * ATL);
    PTWGT_i = PTWGT_i * (1.0 + Inv_L * PTWGTL);
    if (port_connected(t) == 0) {
        if (SHMOD == 0 || RTH0 == 0.0) {
            // Temp(t)  = 0.0;
        } else {
            // strobe("5 terminal Module, while 't' node is not connected, SH is
            // activated.");
        }
    }
    if (RDSMOD == 1) {
        RSW_i = RSW_i * (1.0 + RSWL * fmax(pow(Inv_L, RSWLEXP) - pow(Inv_Llong, RSWLEXP), 0.0));
        RDW_i = RDW_i * (1.0 + RDWL * fmax(pow(Inv_L, RDWLEXP) - pow(Inv_Llong, RDWLEXP), 0.0));
    } else {
        RDSW_i = RDSW_i * (1.0 + RDSWL * fmax(pow(Inv_L, RDSWLEXP) - pow(Inv_Llong, RDSWLEXP), 0.0));
    }
    //
    // Parameter checking
    if (UCS_i < 1.0) {
        UCS_i = 1.0;
    } else if (UCS_i > 2.0) {
        UCS_i = 2.0;
    }
    if (ASYMMOD != 0) {
        if (UCSR_i < 1.0) {
            UCSR_i = 1.0;
        } else if (UCSR_i > 2.0) {
            UCSR_i = 2.0;
        }
    }
    if (CGIDL_i < 0.0) {
        // error("Fatal: CGIDL_i = %e is negative.", CGIDL_i);
    }
    if (CGISL_i < 0.0) {
        // error("Fatal: CGISL_i = %e is negative.", CGISL_i);
    }
    if (CKAPPAD_i <= 0.0) {
        // error("Fatal: CKAPPAD_i = %e is non-positive.", CKAPPAD_i);
    }
    if (CKAPPAS_i <= 0.0) {
        // error("Fatal: CKAPPAS_i = %e is non-positive.", CKAPPAS_i);
    }
    if (PDITS_i < 0.0) {
        // error("Fatal: PDITS_i = %e is negative.", PDITS_i);
    }
    if (CIT_i < 0.0) {
        // error("Fatal: CIT_i = %e is negative.", CIT_i);
    }
    if (NFACTOR_i < 0.0) {
        // error("Fatal: NFACTOR_i = %e is negative.", NFACTOR_i);
    }
    if (K1_i < 0.0) {
        // error("Fatal: K1_i = %e is negative.", K1_i);
    }

    if (NSD_i <= 0.0) {
        // error("Fatal: NSD_i = %e is non-positive.", NSD_i);
    }
    if (NDEP_i <= 0.0) {
        // error("Fatal: NDEP_i = %e is non-positive.", NDEP_i);
    }
    if (NDEPCV_i <= 0.0) {
        // error("Fatal: NDEPCV_i = %e is non-positive.", NDEPCV_i);
    }
    if (IGBMOD != 0) {
        if (NIGBINV_i <= 0.0) {
            // error("Fatal: NIGBINV_i = %e is non-positive.", NIGBINV_i);
        }
        if (NIGBACC_i <= 0.0) {
            // error("Fatal: NIGBACC_i = %e is non-positive.", NIGBACC_i);
        }
    }
    if (IGCMOD != 0) {
        if (POXEDGE_i <= 0.0) {
            // error("Fatal: POXEDGE_i = %e is non-positive.", POXEDGE_i);
        }
    }
    if (CDSCD_i < 0.0) {
        // error("Fatal: CDSCD_i = %e is negative.", CDSCD_i);
    }
    if (ASYMMOD != 0) {
        if (CDSCDR_i < 0.0) {
            // error("Fatal: CDSCDR_i = %e is negative.", CDSCDR_i);
        }
    }
    if (DLCIG_i < 0.0) {
        // strobe("Warning: DLCIG = %e is negative, setting it to 0.",  DLCIG_i);
        DLCIG_i = 0.0;
    }
    if (DLCIGD_i < 0.0) {
        // strobe("Warning: DLCIGD = %e is negative, setting it to 0.",  DLCIGD_i);
        DLCIGD_i = 0.0;
    }
    if (M0_i < 0.0) {
        // strobe("Warning: M0_i = %e is negative, setting it to 0.",  M0_i);
        M0_i = 0.0;
    }
    if (U0_i <= 0.0) {
        // strobe("Warning: U0_i = %e is non-positive, setting it to the  default
        // value.", U0_i);
        U0_i = 0.067;
    }
    if (UA_i < 0.0) {
        // strobe("Warning: UA_i = %e is negative, setting it to 0.",   UA_i);
        UA_i = 0.0;
    }
    if (EU_i < 0.0) {
        // strobe("Warning: EU_i = %e is negative, setting it to 0.",  EU_i);
        EU_i = 0.0;
    }
    if (UD_i < 0.0) {
        // strobe("Warning: UD_i = %e is negative, setting it to 0.",    UD_i);
        UD_i = 0.0;
    }
    if (UCS_i < 0.0) {
        // strobe("Warning: UCS_i = %e is negative, setting it to 0.",   UCS_i);
        UCS_i = 0.0;
    }
    if (BETA1_i < 0.0) {
        // strobe("Warning: BETA1_i = %e is negative, setting it to 0.",  BETA1_i);
        BETA1_i = 0.0;
    }
    if (FNOIMOD == 1) {
        LH1 = LH;
        if (Leff > LH1) {
            T0 = (Leff - LH1);
        } else {
            LH1 = Leff;
            T0 = LH1;
        }
        if (LINTNOI >= T0 / 2.0) {
            // strobe("Warning: LINTNOI = %e is too large - Leff for noise is
            // negative.Re - setting LINTNOI = 0. ", LINTNOI);
            LINTNOI_i = 0.0;
        } else {
            LINTNOI_i = LINTNOI;
        }
    }

    // Initialize variables used in geometry macros
    nuEndD = 0.0;
    nuEndS = 0.0;
    nuIntD = 0.0;
    nuIntS = 0.0;
    Rend = 0.0;
    Rint = 0.0;

    // Process drain series resistance
    DMCGeff = DMCG - DMCGT;
    DMCIeff = DMCI;
    DMDGeff = DMDG - DMCGT;

    // Processing S/D resistances and conductances
    if (param_given(NRS)) {
        RSourceGeo = RSH * NRS;
    } else if (RGEOMOD > 0 && RSH > 0.0) {
        RSourceGeo = BSIMBULKRdseffGeo(NF, GEOMOD, RGEOMOD, MINZ, Weff, RSH, DMCGeff, DMCIeff, DMDGeff, 1);
    } else {
        RSourceGeo = 0.0;
    }
    //
    if (param_given(NRD)) {
        RDrainGeo = RSH * NRD;
    } else if (RGEOMOD > 0 && RSH > 0.0) {
        RDrainGeo = BSIMBULKRdseffGeo(NF, GEOMOD, RGEOMOD, MINZ, Weff, RSH, DMCGeff,
            DMCIeff, DMDGeff, 0);
    } else {
        RDrainGeo = 0.0;
    }
    // Clamping of S/D resistances

    if (RDSMOD == 0) {
        if (RSourceGeo < minr) {
            RSourceGeo = 0;
        }
        if (RDrainGeo < minr) {
            RDrainGeo = 0;
        }
    } else {
        if (RSourceGeo <= minr) {
            RSourceGeo = minr;
        }
        if (RDrainGeo <= minr) {
            RDrainGeo = minr;
        }
    }

    if (RDSMOD == 1) {
        if (RSWMIN_i <= 0.0) {
            RSWMIN_i = 0.0;
        }
        if (RDWMIN_i <= 0.0) {
            RDWMIN_i = 0.0;
        }
        if (RSW_i <= 0.0) {
            RSW_i = 0.0;
        }
        if (RDW_i <= 0.0) {
            RDW_i = 0.0;
        }
    } else {
        if (RDSWMIN_i <= 0.0) {
            RDSWMIN_i = 0.0;
        }
        if (RDSW_i <= 0.0) {
            RDSW_i = 0.0;
        }
    }
    // Body resistance network
    Grbsb = 0.0;
    Grbdb = 0.0;
    Grbpb = 0.0;
    Grbps = 0.0;
    Grbpd = 0.0;
    Grdb = 0.0;

    if (RBODYMOD != 0) {
        Lnl = lln(Leff * 1.0e6);
        Lnw = lln(Weff * 1.0e6);
        Lnnf = lln(NF);
        Bodymode = 5;
        Rbpb = RBPB;
        Rbpd = RBPD;
        Rbps = RBPS;
        Rbdb = RBDB;
        Rbsb = RBSB;
        if (!param_given(RBPS0) || !param_given(RBPD0)) {
            Bodymode = 1;
        } else if (!param_given(RBSBX0) && !param_given(RBSBY0) || !param_given(RBDBX0) && !param_given(RBDBY0)) {
            Bodymode = 3;
        }
        if (RBODYMOD == 2) {
            if (Bodymode == 5) {
                Rbsbx = RBSBX0 * lexp(RBSDBXL * Lnl + RBSDBXW * Lnw + RBSDBXNF * Lnnf);
                Rbsby = RBSBY0 * lexp(RBSDBYL * Lnl + RBSDBYW * Lnw + RBSDBYNF * Lnnf);
                Rbsb = Rbsbx * Rbsby / (Rbsbx + Rbsby);
                Rbdbx = RBDBX0 * lexp(RBSDBXL * Lnl + RBSDBXW * Lnw + RBSDBXNF * Lnnf);
                Rbdby = RBDBY0 * lexp(RBSDBYL * Lnl + RBSDBYW * Lnw + RBSDBYNF * Lnnf);
                Rbdb = Rbdbx * Rbdby / (Rbdbx + Rbdby);
            }
            if (Bodymode == 3 || Bodymode == 5) {
                Rbps = RBPS0 * lexp(RBPSL * Lnl + RBPSW * Lnw + RBPSNF * Lnnf);
                Rbpd = RBPD0 * lexp(RBPDL * Lnl + RBPDW * Lnw + RBPDNF * Lnnf);
            }
            Rbpbx = RBPBX0 * lexp(RBPBXL * Lnl + RBPBXW * Lnw + RBPBXNF * Lnnf);
            Rbpby = RBPBY0 * lexp(RBPBYL * Lnl + RBPBYW * Lnw + RBPBYNF * Lnnf);
            Rbpb = Rbpbx * Rbpby / (Rbpbx + Rbpby);
        }
        if (RBODYMOD == 1 || (RBODYMOD == 2 && Bodymode == 5)) {
            if (Rbdb < 1.0e-3) {
                Grbdb = 1.0e3; // in mho
            } else {
                Grbdb = GBMIN + 1.0 / Rbdb;
            }
            if (Rbpb < 1.0e-3) {
                Grbpb = 1.0e3;
            } else {
                Grbpb = GBMIN + 1.0 / Rbpb;
            }
            if (Rbps < 1.0e-3) {
                Grbps = 1.0e3;
            } else {
                Grbps = GBMIN + 1.0 / Rbps;
            }
            if (Rbsb < 1.0e-3) {
                Grbsb = 1.0e3;
            } else {
                Grbsb = GBMIN + 1.0 / Rbsb;
            }
            if (Rbpd < 1.0e-3) {
                Grbpd = 1.0e3;
            } else {
                Grbpd = GBMIN + 1.0 / Rbpd;
            }
        } else if (RBODYMOD == 2 && Bodymode == 3) {
            Grbdb = GBMIN;
            Grbsb = GBMIN;
            if (Rbpb < 1.0e-3) {
                Grbpb = 1.0e3;
            } else {
                Grbpb = GBMIN + 1.0 / Rbpb;
            }
            if (Rbps < 1.0e-3) {
                Grbps = 1.0e3;
            } else {
                Grbps = GBMIN + 1.0 / Rbps;
            }
            if (Rbpd < 1.0e-3) {
                Grbpd = 1.0e3;
            } else {
                Grbpd = GBMIN + 1.0 / Rbpd;
            }
        } else if (RBODYMOD == 2 && Bodymode == 1) {
            Grbdb = GBMIN;
            Grbsb = GBMIN;
            Grbps = 1.0e3;
            Grbpd = 1.0e3;
            if (Rbpb < 1.0e-3) {
                Grbpb = 1.0e3;
            } else {
                Grbpb = GBMIN + 1.0 / Rbpb;
            }
        }
    }

    if (RBODYHVMOD == 1) {
        if (RDB < 1.0e-3) {
            Grdb = 1.0e3;
        } else {
            Grdb = GBMIN + 1.0 / RDB;
        }
        OneMinusXpart = 1.0 - XPART;
    } else {
        OneMinusXpart = 1.0;
    }
    // Gate process resistance
    Grgeltd = RSHG * (XGW + Weffcj / 3.0 / NGCON) / (NGCON * NF * (Lnew - XGL));
    if (Grgeltd > 0.0) {
        Grgeltd = 1.0 / Grgeltd;
    } else {
        Grgeltd = 1.0e3;
        if (RGATEMOD != 0) {
            // STROBE("Warning: (instance %M) The gate conductance   reset to 1.0e3
            // mho.");
        }
    }
    T0 = TOXE * TOXE;
    T1 = TOXE * POXEDGE_i;
    T2 = T1 * T1;
    ToxRatio = lexp(NTOX_i * lln(TOXREF / TOXE)) / T0;
    ToxRatioEdge = lexp(NTOX_i * lln(TOXREF / T1)) / T2;
    Aechvb = (TYPE == NTYPE) ? 4.97232e-7 : 3.42537e-7;
    Bechvb = (TYPE == NTYPE) ? 7.45669e11 : 1.16645e12;
    AechvbEdge = Aechvb * Weff * ToxRatioEdge;
    BechvbEdge = -Bechvb * TOXE * POXEDGE_i;
    Aechvb = Aechvb * (Weff * Leff * ToxRatio);
    Bechvb = -Bechvb * TOXE;
    Weff_SH = WTH0 + Weff;

    // Parameters for self-heating effects.
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        gth = Weff_SH * NF / RTH0;
        cth = CTH0 * Weff_SH * NF;
    } else {
        // Set gth to some value to prevent a singular G matrix.
        gth = 1.0;
        cth = 0.0;
    }
    //
    // Temperature-dependent calculations
    if (TNOM <= -P_CELSIUS0) {
        T0 = REFTEMP - P_CELSIUS0;
        // strobe("Warning: TNOM = %e C <= %e C. Setting TNOM to %e C.",
        // TNOM,-P_CELSIUS0, T0);
        Tnom = REFTEMP;
    } else {
        Tnom = TNOM + P_CELSIUS0;
    }
    // TODO DevTemp = $temperature + DTEMP;
    //  Calculate temperature dependent values for self-heating effects
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        // TODO delTemp1 = Temp(t);
    } else {
        delTemp1 = 0.0;
    }
    DevTemp = delTemp1 + DevTemp;
    // TODO T_DELTA_SH = Temp(t);
    T_TOTAL_K = DevTemp;
    T_TOTAL_C = DevTemp - P_CELSIUS0;
    Vt = P_KBOQ * DevTemp;
    inv_Vt = 1.0 / Vt;
    TRatio = DevTemp / Tnom;
    delTemp = DevTemp - Tnom;
    Vtm = P_KBOQ * DevTemp;
    Vtm0 = P_KBOQ * Tnom;
    Eg = BG0SUB - TBGASUB * DevTemp * DevTemp / (DevTemp + TBGBSUB);
    Eg0 = BG0SUB - TBGASUB * Tnom * Tnom / (Tnom + TBGBSUB);
    T1 = (DevTemp / Tnom) * sqrt(DevTemp / Tnom);
    ni = NI0SUB * T1 * lexp(Eg / (2.0 * Vtm0) - Eg / (2.0 * Vtm));
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        T0 = lln(NDEP_i / ni);
        phib = sqrt(T0 * T0 + 1.0e-6);
    } else {
        phib = lln(NDEP_i / ni);
    }
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        T0 = lln(NDEPEDGE_i * NSD_i / (ni * ni));
        Vbi_edge = sqrt(T0 * T0 + 1.0e-6);
    } else {
        Vbi_edge = lln(NDEPEDGE_i * NSD_i / (ni * ni));
    }
    if (NGATE_i > 0.0) {
        Vfbsdr = -devsign * Vt * lln(NGATE_i / NSD_i) + VFBSDOFF;
    } else {
        Vfbsdr = 0.0;
    }

    // Short channel effects
    Phist = fmax(0.4 + Vt * phib + PHIN_i, 0.4);
    sqrtPhist = sqrt(Phist);
    T1DEP = sqrt(2.0 * epssi / (P_Q * NDEP_i));
    litl = sqrt((epssi / epsox) * TOXE * XJ_i);
    NFACTOR_t = NFACTOR_i * hypsmooth((1.0 + TNFACTOR * (TRatio - 1.0)), 1e-3);
    ETA0_t = ETA0_i * (1.0 + TETA0 * (TRatio - 1.0));
    if (ASYMMOD != 0) {
        ETA0R_t = ETA0R_i * (1.0 + TETA0 * (TRatio - 1.0));
    }

    // Mobility degradation
    eta_mu = (TYPE != NTYPE) ? (ONE_THIRD * ETAMOB) : (0.5 * ETAMOB);
    U0_t = U0_i * pow(TRatio, UTE_i);
    UA_t = UA_i * hypsmooth(1.0 + UA1_i * delTemp - 1.0e-6, 1.0e-3);
    UC_t = UC_i * hypsmooth(1.0 + UC1_i * delTemp - 1.0e-6, 1.0e-3);
    UD_t = UD_i * pow(TRatio, UD1_i);
    UCS_t = UCS_i * pow(TRatio, UCSTE_i);
    EU_t = EU_i * hypsmooth((1.0 + EU1_i * (TRatio - 1.0)), 1e-3);
    if (ASYMMOD != 0) {
        U0R_t = U0R_i * pow(TRatio, UTE_i);
        UAR_t = UAR_i * hypsmooth(1.0 + UA1_i * delTemp - 1.0e-6, 1.0e-3);
        UCR_t = UCR_i * hypsmooth(1.0 + UC1_i * delTemp - 1.0e-6, 1.0e-3);
        UDR_t = UDR_i * pow(TRatio, UD1_i);
        UCSR_t = UCSR_i * pow(TRatio, UCSTE_i);
    }
    rdstemp = pow(TRatio, PRT_i);
    VSAT_t = VSAT_i * pow(TRatio, -AT_i);
    if (VSAT_t < 100.0) {
        VSAT_t = 100.0;
    }
    if (HVMOD == 1) {
        rdstemphv = pow(TRatio, PRTHV);
        VDRIFT_t = VDRIFT * pow(TRatio, -ATHV);
    }
    if (ASYMMOD != 0) {
        VSATR_t = VSATR_i * pow(TRatio, -AT_i);
        if (VSATR_t < 100.0) {
            VSATR_t = 100.0;
        }
    }
    VSATCV_t = VSATCV_i * pow(TRatio, -AT_i);
    if (VSATCV_t < 100.0) {
        VSATCV_t = 100.0;
    }
    DELTA_t = 1.0 / (hypsmooth((1.0 / DELTA_i) * (1.0 + TDELTA * delTemp) - 2.0, 1.0e-3) + 2.0);
    PTWG_t = PTWG_i * hypsmooth(1.0 - PTWGT_i * delTemp - 1.0e-6, 1.0e-3);
    if (ASYMMOD != 0) {
        PTWGR_t = PTWGR_i * hypsmooth(1.0 - PTWGT_i * delTemp - 1.0e-6, 1.0e-3);
    }
    A1_t = A1_i * hypsmooth(1.0 + A11_i * delTemp - 1.0e-6, 1.0e-3);
    A2_t = A2_i * hypsmooth(1.0 + A21_i * delTemp - 1.0e-6, 1.0e-3);
    BETA0_t = BETA0_i * pow(TRatio, IIT_i);
    if (ASYMMOD != 0) {
        BETA0R_t = BETA0R_i * pow(TRatio, IIT_i);
    }
    BGIDL_t = BGIDL_i * hypsmooth(1.0 + TGIDL_i * delTemp - 1.0e-6, 1.0e-3);
    BGISL_t = BGISL_i * hypsmooth(1.0 + TGIDL_i * delTemp - 1.0e-6, 1.0e-3);
    igtemp = lexp(IGT_i * lln(TRatio));
    K0_t = K0_i * hypsmooth(1.0 + K01_i * delTemp - 1.0e-6, 1.0e-3);
    M0_t = M0_i * hypsmooth(1.0 + M01_i * delTemp - 1.0e-6, 1.0e-3);
    C0_t = C0_i * hypsmooth(1.0 + C01_i * delTemp - 1.0e-6, 1.0e-3);
    C0SI_t = C0SI_i * hypsmooth(1.0 + C0SI1_i * delTemp - 1.0e-6, 1.0e-3);
    C0SISAT_t = C0SISAT_i * hypsmooth(1.0 + C0SISAT1_i * delTemp - 1.0e-6, 1.0e-3);

    // Diode model temperature effects
    CJS_t = CJS * hypsmooth(1.0 + TCJ * delTemp - 1.0e-6, 1.0e-3);
    CJD_t = CJD * hypsmooth(1.0 + TCJ * delTemp - 1.0e-6, 1.0e-3);
    CJSWS_t = CJSWS * hypsmooth(1.0 + TCJSW * delTemp - 1.0e-6, 1.0e-3);
    CJSWD_t = CJSWD * hypsmooth(1.0 + TCJSW * delTemp - 1.0e-6, 1.0e-3);
    CJSWGS_t = CJSWGS * hypsmooth(1.0 + TCJSWG * delTemp - 1.0e-6, 1.0e-3);
    CJSWGD_t = CJSWGD * hypsmooth(1.0 + TCJSWG * delTemp - 1.0e-6, 1.0e-3);
    PBS_t = hypsmooth(PBS - TPB * delTemp - 0.01, 1.0e-3) + 0.01;
    PBD_t = hypsmooth(PBD - TPB * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWS_t = hypsmooth(PBSWS - TPBSW * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWD_t = hypsmooth(PBSWD - TPBSW * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWGS_t = hypsmooth(PBSWGS - TPBSWG * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWGD_t = hypsmooth(PBSWGD - TPBSWG * delTemp - 0.01, 1.0e-3) + 0.01;
    T0 = Eg0 / Vtm0 - Eg / Vtm;
    T1 = lln(TRatio);
    T3 = lexp((T0 + XTIS * T1) / NJS);
    JSS_t = JSS * T3;
    JSWS_t = JSWS * T3;
    JSWGS_t = JSWGS * T3;
    T3 = lexp((T0 + XTID * T1) / NJD);
    JSD_t = JSD * T3;
    JSWD_t = JSWD * T3;
    JSWGD_t = JSWGD * T3;
    JTSS_t = JTSS * lexp(Eg0 * XTSS * (TRatio - 1.0) / Vtm);
    JTSSWS_t = JTSSWS * lexp(Eg0 * XTSSWS * (TRatio - 1.0) / Vtm);
    JTSSWGS_t = JTSSWGS * (sqrt(JTWEFF / Weffcj) + 1.0) * lexp(Eg0 * XTSSWGS * (TRatio - 1) / Vtm);
    JTSD_t = JTSD * lexp(Eg0 * XTSD * (TRatio - 1.0) / Vtm);
    JTSSWD_t = JTSSWD * lexp(Eg0 * XTSSWD * (TRatio - 1.0) / Vtm);
    JTSSWGD_t = JTSSWGD * (sqrt(JTWEFF / Weffcj) + 1.0) * lexp(Eg0 * XTSSWGD * (TRatio - 1) / Vtm);

    // All NJT*'s smoothed to 0.01 to prevent divide by zero/negative values
    NJTS_t = hypsmooth(NJTS * (1.0 + TNJTS * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSW_t = hypsmooth(NJTSSW * (1.0 + TNJTSSW * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSWG_t = hypsmooth(NJTSSWG * (1.0 + TNJTSSWG * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSD_t = hypsmooth(NJTSD * (1.0 + TNJTSD * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSWD_t = hypsmooth(NJTSSWD * (1.0 + TNJTSSWD * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSWGD_t = hypsmooth(NJTSSWGD * (1.0 + TNJTSSWGD * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;

    // Effective S/D junction area and perimeters
    BSIMBULKPAeffGeo(NF, GEOMOD, MINZ, Weffcj, DMCGeff, DMCIeff, DMDGeff,
        &temp_PSeff, &temp_PDeff, &temp_ASeff, &temp_ADeff);
    if (param_given(AS)) {
        ASeff = AS * WMLT * LMLT;
    } else {
        ASeff = temp_ASeff;
    }
    if (ASeff < 0.0) {
        // strobe("Warning: (instance %M) ASeff = %e is negative. Set to 0.0.",
        // ASeff);
        ASeff = 0.0;
    }
    if (param_given(AD)) {
        ADeff = AD * WMLT * LMLT;
    } else {
        ADeff = temp_ADeff;
    }
    if (ADeff < 0.0) {
        // strobe("Warning: (instance %M) ADeff = %e is negative. Set to 0.0.",
        // ADeff);
        ADeff = 0.0;
    }
    if (param_given(PS)) {
        if (PERMOD == 0) {
            // PS does not include gate-edge perimeters
            PSeff = PS * WMLT;
        } else {
            // PS includes gate-edge perimeters
            PSeff = fmax(PS * WMLT - Weffcj * NF, 0.0);
        }
    } else {
        PSeff = temp_PSeff;
        if (PSeff < 0.0) {
            // strobe("Warning: (instance %M) PSeff = %e is negative. Set to 0.0.",
            // PSeff);
            PSeff = 0.0;
        }
    }
    if (param_given(PD)) {
        if (PERMOD == 0) {
            // PD does not include gate-edge perimeters
            PDeff = PD * WMLT;
        } else {
            // PD includes gate-edge perimeters
            PDeff = fmax(PD * WMLT - Weffcj * NF, 0.0);
        }
    } else {
        PDeff = temp_PDeff;
        if (PDeff < 0.0) {
            // strobe("Warning: (instance %M) PDeff = %e is negative. Set to 0.0.",
            // PDeff);
            PDeff = 0.0;
        }
    }
    Isbs = ASeff * JSS_t + PSeff * JSWS_t + Weffcj * NF * JSWGS_t;
    if (Isbs > 0.0) {
        Nvtms = Vtm * NJS;
        XExpBVS = lexp(-BVS / Nvtms) * XJBVS;
        T2 = fmax(IJTHSFWD / Isbs, 10.0);
        Tb = 1.0 + T2 - XExpBVS;
        VjsmFwd = Nvtms * lln(0.5 * (Tb + sqrt(Tb * Tb + 4.0 * XExpBVS)));
        T0 = lexp(VjsmFwd / Nvtms);
        IVjsmFwd = Isbs * (T0 - XExpBVS / T0 + XExpBVS - 1.0);
        SslpFwd = Isbs * (T0 + XExpBVS / T0) / Nvtms;
        T2 = hypsmooth(IJTHSREV / Isbs - 10.0, 1.0e-3) + 10.0;
        VjsmRev = -BVS - Nvtms * lln((T2 - 1.0) / XJBVS);
        T1 = XJBVS * lexp(-(BVS + VjsmRev) / Nvtms);
        IVjsmRev = Isbs * (1.0 + T1);
        SslpRev = -Isbs * T1 / Nvtms;
    } else {
        Nvtms = 0.0;
        XExpBVS = 0.0;
        VjsmFwd = 0.0;
        IVjsmFwd = 0.0;
        SslpFwd = 0.0;
        VjsmRev = 0.0;
        IVjsmRev = 0.0;
        SslpRev = 0.0;
    }
    //
    // Drain-side junction currents
    Isbd = ADeff * JSD_t + PDeff * JSWD_t + Weffcj * NF * JSWGD_t;
    if (Isbd > 0.0) {
        Nvtmd = Vtm * NJD;
        XExpBVD = lexp(-BVD / Nvtmd) * XJBVD;
        T2 = fmax(IJTHDFWD / Isbd, 10.0);
        Tb = 1.0 + T2 - XExpBVD;
        VjdmFwd = Nvtmd * lln(0.5 * (Tb + sqrt(Tb * Tb + 4.0 * XExpBVD)));
        T0 = lexp(VjdmFwd / Nvtmd);
        IVjdmFwd = Isbd * (T0 - XExpBVD / T0 + XExpBVD - 1.0);
        DslpFwd = Isbd * (T0 + XExpBVD / T0) / Nvtmd;
        T2 = hypsmooth(IJTHDREV / Isbd - 10.0, 1.0e-3) + 10.0;
        VjdmRev = -BVD - Nvtmd * lln((T2 - 1.0) / XJBVD);
        T1 = XJBVD * lexp(-(BVD + VjdmRev) / Nvtmd);
        IVjdmRev = Isbd * (1.0 + T1);
        DslpRev = -Isbd * T1 / Nvtmd;
    } else {
        Nvtmd = 0.0;
        XExpBVD = 0.0;
        VjdmFwd = 0.0;
        IVjdmFwd = 0.0;
        DslpFwd = 0.0;
        VjdmRev = 0.0;
        IVjdmRev = 0.0;
        DslpRev = 0.0;
    }

    // STI stress equations
    if ((SA > 0.0) && (SB > 0.0) && ((NF == 1.0) || ((NF > 1.0) && (SD > 0.0)))) {
        T0 = pow(Lnew, LLODKU0);
        W_tmp_stress = Wnew + WLOD;
        T1 = pow(W_tmp_stress, WLODKU0);
        tmp1_stress = LKU0 / T0 + WKU0 / T1 + PKU0 / (T0 * T1);
        kstress_u0 = 1.0 + tmp1_stress;
        T0 = pow(Lnew, LLODVTH);
        T1 = pow(W_tmp_stress, WLODVTH);
        tmp1_stress_vth = LKVTH0 / T0 + WKVTH0 / T1 + PKVTH0 / (T0 * T1);
        kstress_vth0 = 1.0 + tmp1_stress_vth;
        T0 = TRatio - 1.0;
        ku0_temp = kstress_u0 * (1.0 + TKU0 * T0) + 1.0e-9;
        for (i = 0; i < NF; i++) {
            T0 = 1.0 / NF / (SA + 0.5 * L_mult + i * (SD + L_mult));
            T1 = 1.0 / NF / (SB + 0.5 * L_mult + i * (SD + L_mult));
            Inv_sa = Inv_sa + T0;
            Inv_sb = Inv_sb + T1;
        }
        Inv_saref = 1.0 / (SAREF + 0.5 * L_mult);
        Inv_sbref = 1.0 / (SBREF + 0.5 * L_mult);
        Inv_odref = Inv_saref + Inv_sbref;
        rho_ref = (KU0 / ku0_temp) * Inv_odref;
        Inv_od = Inv_sa + Inv_sb;
        rho = (KU0 / ku0_temp) * Inv_od;
        mu0_mult = (1.0 + rho) / (1.0 + rho_ref);
        vsat_mult = (1.0 + rho * KVSAT) / (1.0 + rho_ref * KVSAT);
        vth0_stress = (KVTH0 / kstress_vth0) * (Inv_od - Inv_odref);
        k2_stress = (STK2 / pow(kstress_vth0, LODK2)) * (Inv_od - Inv_odref);
        eta_stress = (STETA0 / pow(kstress_vth0, LODETA0)) * (Inv_od - Inv_odref);
        U0_t = U0_t * mu0_mult;
        VSAT_t = VSAT_t * vsat_mult;
        K2_i = K2_i + k2_stress;
        ETA0_t = ETA0_t + eta_stress;
        if (EDGEFET == 1) {
            vth0_stress_EDGE = (KVTH0EDGE_i / kstress_vth0) * (Inv_od - Inv_odref);
            k2_stress_EDGE = (STK2EDGE_i / pow(kstress_vth0, LODK2)) * (Inv_od - Inv_odref);
            eta_stress_EDGE = (STETA0EDGE_i / pow(kstress_vth0, LODETA0)) * (Inv_od - Inv_odref);
        }
        K2EDGE_i = K2EDGE_i + k2_stress_EDGE;
        ETA0EDGE_i = ETA0EDGE_i + eta_stress_EDGE;
    } else {
        vth0_stress = 0.0;
        vth0_stress_EDGE = 0.0;
    }

    // Well proximity effect
    if (WPEMOD == 1) {
        Wdrn = W / NF;
        local_sca = SCA;
        local_scb = SCB;
        local_scc = SCC;
        if (!param_given(SCA) && !param_given(SCB) && !param_given(SCC)) {
            if (param_given(SC) && SC > 0.0) {
                T1 = SC + Wdrn;
                T2 = 1.0 / SCREF;
                local_sca = SCREF * SCREF / (SC * T1);
                local_scb = ((0.1 * SC + 0.01 * SCREF) * lexp(-10.0 * SC * T2) - (0.1 * T1 + 0.01 * SCREF) * lexp(-10.0 * T1 * T2)) / Wdrn;
                local_scc = ((0.05 * SC + 0.0025 * SCREF) * lexp(-20.0 * SC * T2) - (0.05 * T1 + 0.0025 * SCREF) * lexp(-20.0 * T1 * T2)) / Wdrn;
            } else {
                // STROBE("Warning: (Instance %M) No WPE as none of SCA,SCB, SCC, SC is
                // given and/or SC not positive.");
            }
        }
    }

    vth0_well = KVTH0WE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    k2_well = K2WE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    vth0_well_edge = KVTH0EDGEWE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    k2_well_edge = K2EDGEWE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    mu_well = 1.0 + KU0WE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    U0_t = U0_t * mu_well;
    K2_i = K2_i + k2_well;

    // Load terminal voltages
    Vg = devsign * V_gi_bi_;
    Vd = devsign * V_di_bi_;
    Vs = devsign * V_si_bi_;
    Vds = Vd - Vs;
    Vdcv = Vd;
    Vds_noswap = Vds;
    Vsb_noswap = Vs;
    Vdb_noswap = Vd;
    Vbs_jct = devsign * V_sbulk_si_;
    Vbd_jct = devsign * V_dbulk_di_;
    Vbd_jctcv = devsign * V_dbulk_di_;
    Vbd_ext = devsign * V_dbulk_ddbulk_;
    Vgd_noswap = Vg - Vd;
    Vgs_noswap = Vg - Vs;
    Vgd_ov_noswap = devsign * V_gm_di_;
    Vgs_ov_noswap = devsign * V_gm_si_;
    Vgd_ov_noswapcv = Vgd_ov_noswap;
    //
    if (RDLCW != 0 && RDSMOD == 1 && HVCAP == 1 && HVMOD == 1) {
        Vdcv = Vd + devsign * (1.0 - RDLCWCV / RDLCW) * (V_di1_di_);
        Vbd_jctcv = Vbd_jct + Vd - Vdcv;
        Vgd_ov_noswapcv = Vgd_ov_noswap + Vd - Vdcv;
    }
    Vdcv_noswap = Vdcv;
    Vscv = devsign * V_si_bi_;
    // Terminal voltage conditioning
    // Source-drain interchange
    sigvds = 1.0;
    if (Vds < 0.0) {
        sigvds = -1.0;
        Vd = devsign * V_si_bi_;
        Vs = devsign * V_di_bi_;
        Vscv = Vdcv_noswap;
        Vdcv = devsign * V_si_bi_;
    }
    Vds = Vd - Vs;
    Vdscv = Vdcv - Vscv;

    T0 = AVDSX * Vdscv;
    T1 = ln_one_plus_exp(T0);
    Vdsx = ((2.0 / AVDSX) * T1) - Vdscv - ((2.0 / AVDSX) * log(2.0));
    Vbsxcv = -(Vscv + 0.5 * (Vdscv - Vdsx));

    T0 = AVDSX * Vds;
    T1 = ln_one_plus_exp(T0);
    Vdsx = ((2.0 / AVDSX) * T1) - Vds - ((2.0 / AVDSX) * log(2.0));
    Vbsx = -(Vs + 0.5 * (Vds - Vdsx));

    // Asymmetry model
    T0 = tanh(ASYMP * Vds_noswap / Vtm);
    wf = 0.5 + 0.5 * T0;
    wr = 1.0 - wf;
    if (ASYMMOD != 0) {
        CDSCD_a = CDSCDR_i * wr + CDSCD_i * wf;
        ETA0_a = ETA0R_t * wr + ETA0_t * wf;
        PDIBLC_a = PDIBLCR_i * wr + PDIBLC_i * wf;
        PCLM_a = PCLMR_i * wr + PCLM_i * wf;
        PSAT_a = PSATR_i * wr + PSAT_i * wf;
        VSAT_a = VSATR_t * wr + VSAT_t * wf;
        PTWG_a = PTWGR_t * wr + PTWG_t * wf;
        U0_a = U0R_t * wr + U0_t * wf;
        UA_a = UAR_t * wr + UA_t * wf;
        UC_a = UCR_t * wr + UC_t * wf;
        UD_a = UDR_t * wr + UD_t * wf;
        UCS_a = UCSR_t * wr + UCS_t * wf;
        ALPHA0_a = ALPHA0R_i * wr + ALPHA0_i * wf;
        BETA0_a = BETA0R_t * wr + BETA0_t * wf;
    } else {
        CDSCD_a = CDSCD_i;
        ETA0_a = ETA0_t;
        PDIBLC_a = PDIBLC_i;
        PCLM_a = PCLM_i;
        PSAT_a = PSAT_i;
        VSAT_a = VSAT_t;
        PTWG_a = PTWG_t;
        U0_a = U0_t;
        UA_a = UA_t;
        UC_a = UC_t;
        UD_a = UD_t;
        UCS_a = UCS_t;
        ALPHA0_a = ALPHA0_i;
        BETA0_a = BETA0_t;
    }

    // SCE, DIBL, SS degradation effects, Ref: BSIM4
    PhistVbs = Smooth(Phist - Vbsx, 0.05, 0.1);
    sqrtPhistVbs = sqrt(PhistVbs);
    Xdep = T1DEP * sqrtPhistVbs;
    Cdep = epssi / Xdep;
    cdsc = CIT_i + NFACTOR_t + CDSCD_a * Vdsx - CDSCB_i * Vbsx;
    T1 = 1.0 + cdsc / Cox;
    n = Smooth(T1, 1.0, 0.05);
    nVt = n * Vt;
    inv_nVt = 1.0 / nVt;

    // Vth shift for DIBL
    dVth_dibl = -(ETA0_a + ETAB_i * Vbsx) * Vdsx;
    dVth_dibl = Smooth2(dVth_dibl, 0.0, 5.0e-3);
    // Vth shift with temperature
    dvth_temp = (KT1_i + KT1L / Leff + KT2_i * Vbsx) * (pow(TRatio, KT1EXP) - 1.0);

    // Vth correction for pocket implants
    if (DVTP0_i > 0.0) {
        T0 = -DVTP1_i * Vdsx;
        if (T0 < -EXPL_THRESHOLD) {
            T2 = MIN_EXPL;
        } else {
            T2 = lexp(T0);
        }
        T3 = Leff + DVTP0_i * (1.0 + T2);
        dVth_ldop = -nVt * lln(Leff / T3);
    } else {
        dVth_ldop = 0.0;
    }
    T4 = DVTP5_i + DVTP2_i / pow(Leff, DVTP3_i);
    dVth_ldop = dVth_ldop - T4 * tanh(DVTP4_i * Vdsx);

    // Normalization of terminal and flatband voltage by nVt
    VFB_i = VFB_i + DELVTO;
    vg = Vg * inv_nVt;
    vs = Vs * inv_nVt;
    vfb = VFB_i * inv_nVt;

    // Compute dVth_VNUD with "first-order" and "second-order" body-bias effect
    dVth_VNUD = K1_i * (sqrtPhistVbs - sqrtPhist) - K2_i * Vbsx;
    Vth_shift = dVth_dibl + dVth_ldop + dVth_VNUD - dvth_temp + vth0_stress + vth0_well;
    vgfb = vg - vfb - Vth_shift * inv_nVt;

    // Threshold voltage for operating point information
    gam = sqrt(2.0 * P_Q * epssi * NDEP_i * inv_Vt) / Cox;
    q_vth = 0.5;
    T0 = hypsmooth((2.0 * phib + Vs * inv_Vt), 1.0e-3);
    nq = 1.0 + gam / (2.0 * sqrt(T0));
    psip_th = hypsmooth(
        (Vs * inv_Vt + 2.0 * phib + lln(q_vth) + 2.0 * q_vth + lln(2.0 * nq / gam * (2.0 * q_vth * nq / gam + 2.0 * sqrt(T0)))),
        1.0e-3);
    VTH = devsign * (VFB_i + (psip_th - Vs * inv_Vt) * Vt + Vt * gam * sqrt(psip_th) + Vth_shift);

    // Normalized body factor
    gam = sqrt(2.0 * P_Q * epssi * NDEP_i * inv_nVt) / Cox;
    inv_gam = 1.0 / gam;

    // psip: pinch-off voltage
    phib_n = phib / n;
    psip = PO_psip(vgfb, gam, 0.0, phib_n);

    // Normalized inversion charge at source } of channel
    qs = BSIM_q(psip, phib_n, vs, gam, 1.0);

    // Average charge-surface potential slope, Ref: Charge-based MOS
    // Transistor Modeling by C.Enz E.Vittoz
    psipclamp = Smooth(psip, 1.0, 2.0);
    sqrtpsip = sqrt(psipclamp);

    // Source side surface potential
    psiavg = psip - 2.0 * qs;
    T0 = Smooth(psiavg, 1.0, 2.0);
    nq = 1.0 + gam / (sqrtpsip + sqrt(T0));

    // Drain saturation voltage
    EeffFactor = 1.0e-8 / (epsratio * TOXE);
    T0 = nVt * (vgfb - psip - 2.0 * qs * (nq - 1.0));
    qbs = Smooth(T0, 0.0, 0.1);

    // Source side qi and qb for Vdsat- normalized to Cox
    qis = 2.0 * nq * nVt * qs;
    Eeffs = EeffFactor * (qbs + eta_mu * qis);

    // Ref: BSIM4 mobility model
    T2 = pow(0.5 * (1.0 + (qis / qbs)), UCS_a);
    T3 = (UA_a + UC_a * Vbsx) * pow(Eeffs, EU_t) + UD_a / T2;
    T4 = 1.0 + T3;
    Dmobs = Smooth(T4, 1.0, 0.0015);
    WeffWRFactor = 1.0 / (pow(Weff * 1.0e6, WR_i) * NF);

    if (RDSMOD == 1) {
        Rdss = 0.0;
    } else {
        T0 = 1.0 + PRWG_i * qis;
        T1 = PRWB_i * (sqrtPhistVbs - sqrtPhist);
        T2 = 1.0 / T0 + T1;
        T3 = T2 + sqrt(T2 * T2 + 0.01);
        if (RDSMOD == 0) {
            Rdss = (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF * rdstemp;
        } else {
            Rdss = (RSourceGeo + (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF + RDrainGeo) * rdstemp;
        }
    }
    T0 = pow(Dmobs, 1.0 / PSAT_a);
    T11 = PSATB_i * Vbsx;
    T12 = sqrt(0.1 + T11 * T11);
    T1 = 0.5 * (1 - T11 + sqrt((1 - T11) * (1 - T11) + T12));
    T2 = 10.0 * PSATX * qs * T1 / (10.0 * PSATX + qs * T1);
    if (PTWG_a < 0.0) {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 / (1.0 - PTWG_a * T2));
    } else {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 + PTWG_a * T2);
    }

    // qdsat for external Rds
    if (Rdss > 0.0) {
        // Accurate qdsat derived from consistent I-V
        T11 = Weff * 2.0 * nq * Cox * nVt * VSAT_a;
        T12 = T11 * LambdaC * Rdss / (2.0 * nVt);
        T0 = 0.5 * LambdaC * (qs * qs + qs) / (1.0 + 0.5 * LambdaC * (1.0 + qs));
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 + T12 * T0 * (qs + T0 + 1.0) - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + T12 * (qs + 2.0 * T0 + 1.0) + LambdaC * (2.0 * T0 + 1.0);
        T0 = T0 - T4 / T6;
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 + T12 * T0 * (qs + T0 + 1.0) - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + T12 * (qs + 2.0 * T0 + 1.0) + LambdaC * (2.0 * T0 + 1.0);
        qdsat = T0 - T4 / T6;
    } else {
        // Accurate qdsat derived from consistent I-V
        T0 = 0.5 * LambdaC * (qs * qs + qs) / (1.0 + 0.5 * LambdaC * (1.0 + qs));
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + LambdaC * (2.0 * T0 + 1.0);
        T0 = T0 - (T4 / T6);
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + LambdaC * (2.0 * T0 + 1.0);
        qdsat = T0 - (T4 / T6);
        // qdsat for internal Rds, Ref: BSIM4
    }
    vdsat = psip - 2.0 * phib_n - (2.0 * qdsat + lln((qdsat * 2.0 * nq * inv_gam) * ((qdsat * 2.0 * nq * inv_gam) + (gam / (nq - 1.0)))));
    Vdsat = vdsat * nVt;

    // Normalized charge qdeff at drain } of channel
    // Vdssat clamped to avoid negative values during transient    simulation

    if (A0 == 0.0 && AGS == 0.0) {
        AbulkIV = 1.0;
    } else {
        T1 = Leff / (Leff + sqrt(XJ_i * Xdep));
        AbulkIV = 1.0 + (A0 * T1 - AGS * T1 * pow(qs, AGS1) * nVt) / (1.0 + KETA * Vbsx);
        AbulkIV = Smooth(AbulkIV, 0.1, 0.0005);
    }
    Vdssat = Smooth(Vdsat - Vs, 0.0, 1.0e-3);
    Vdssat = Vdssat / AbulkIV;
    T7 = pow((Vds / Vdssat) + 1e-6, 1.0 / DELTA_t);
    T8 = pow(1.0 + T7, -DELTA_t);
    Vdseff = Vds * T8;
    vdeff = (Vdseff + Vs) * inv_nVt;
    qdeff = BSIM_q(psip, phib_n, vdeff, gam, 1.0);

    // Reevaluation of nq to include qdeff
    psiavg = psip - qs - qdeff - 1.0;
    T0 = Smooth(psiavg, 1.0, 2.0);
    T2 = sqrt(T0);
    nq = 1.0 + gam / (sqrtpsip + T2);

    // Inversion and bulk charge
    DQSD2 = (qs - qdeff) * (qs - qdeff);
    T0 = 1.0 / (1.0 + qs + qdeff);
    T1 = DQSD2 * T0;
    Qb = vgfb - psip - (nq - 1.0) * (qs + qdeff + ONE_THIRD * T1);
    T2 = ONE_THIRD * nq;
    T3 = T1 * T0;
    Qs = T2 * (2.0 * qs + qdeff + 0.5 * (1.0 + 0.8 * qs + 1.2 * qdeff) * T3);
    Qd = T2 * (qs + 2.0 * qdeff + 0.5 * (1.0 + 1.2 * qs + 0.8 * qdeff) * T3);

    // Mobility degradation, Ref: BSIM4
    // Average charges (qba and qia) - normalized to Cox
    qba = Smooth(nVt * Qb, 0.0, 0.1);
    qia = nVt * (Qs + Qd);

    Eeffm = EeffFactor * (qba + eta_mu * qia);
    T2 = pow(0.5 * (1.0 + (qia / qba)), UCS_a);
    T3 = (UA_a + UC_a * Vbsx) * pow(Eeffm, EU_t) + UD_a / T2;
    T4 = 1.0 + T3;
    Dmob = Smooth(T4, 1.0, 0.0015);

    // Output conductance
    Esat = 2.0 * VSAT_a / (U0_a / Dmob);
    EsatL = Esat * Leff;
    if (PVAG_i > 0.0) {
        PVAGfactor = 1.0 + PVAG_i * qia / EsatL;
    } else {
        PVAGfactor = 1.0 / (1.0 - PVAG_i * qia / EsatL);
    }

    // Output conductance due to DIBL, Ref: BSIM4
    DIBLfactor = PDIBLC_a;
    diffVds = Vds - Vdseff;
    Vgst2Vtm = qia + 2.0 * nVt;
    if (DIBLfactor > 0.0) {
        T3 = Vgst2Vtm / (Vdssat + Vgst2Vtm);
        T4 = hypsmooth((1.0 + PDIBLCB_i * Vbsx), 1.0e-3);
        T5 = 1.0 / T4;
        VaDIBL = Vgst2Vtm / DIBLfactor * T3 * PVAGfactor * T5;
        Moc = 1.0 + diffVds / VaDIBL;
    } else {
        Moc = 1.0;
    }

    // Degradation factor due to pocket implants, Ref: BSIM4
    if (FPROUT_i <= 0.0) {
        Fp = 1.0;
    } else {
        T9 = FPROUT_i * sqrt(Leff) / Vgst2Vtm;
        Fp = 1.0 / (1.0 + T9);
    }

    // Channel length modulation, Ref: BSIM4
    Vasat = Vdssat + EsatL;
    if (PCLM_a > 0.0) {
        if (PCLMG < 0.0) {
            T1 = PCLM_a / (1.0 - PCLMG * qia / EsatL) / Fp;
        } else {
            T1 = PCLM_a * (1.0 + PCLMG * qia / EsatL) / Fp;
        }
        MdL = 1.0 + T1 * lln(1.0 + diffVds / T1 / Vasat);
    } else {
        if (PCLMG < 0.0) {
            T1 = PCLM_a / (1.0 - PCLMG * qia / EsatL) / Fp;
        } else {
            T1 = PCLM_a * (1.0 + PCLMG * qia / EsatL) / Fp;
        }
        MdL = 1.0 + T1;
    }
    Moc = Moc * MdL;

    // Calculate Va_DITS, Ref: BSIM4
    T1 = lexp(PDITSD_i * Vds);
    if (PDITS_i > 0.0) {
        T2 = 1.0 + PDITSL * Leff;
        VaDITS = (1.0 + T2 * T1) / PDITS_i;
        VaDITS = VaDITS * Fp;
    } else {
        VaDITS = MAX_EXPL;
    }
    T4 = diffVds / VaDITS;
    T0 = 1.0 + T4;
    Moc = Moc * T0;

    // Calculate Va_SCBE, Ref: BSIM4
    if (PSCBE2_i > 0.0) {
        if (diffVds > PSCBE1_i * litl / EXPL_THRESHOLD) {
            T0 = PSCBE1_i * litl / diffVds;
            VaSCBE = Leff * lexp(T0) / PSCBE2_i;
        } else {
            VaSCBE = MAX_EXPL * Leff / PSCBE2_i;
        }
    } else {
        VaSCBE = MAX_EXPL;
    }
    Mscbe = 1.0 + (diffVds / VaSCBE);
    Moc = Moc * Mscbe;

    // Velocity saturation
    T0 = pow(Dmob, 1.0 / PSAT_a);
    T11 = PSATB_i * Vbsx;
    T12 = sqrt(0.1 + T11 * T11);
    T1 = 0.5 * (1 - T11 + sqrt((1 - T11) * (1 - T11) + T12));
    T2 = 10.0 * PSATX * qia * T1 / (10.0 * PSATX + qia * T1);
    if (PTWG_a < 0.0) {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 / (1.0 - PTWG_a * T2));
    } else {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 + PTWG_a * T2);
    }
    T1 = 2.0 * LambdaC * (qs - qdeff);
    T2 = sqrt(1.0 + T1 * T1);
    if (T1 != 0.0) {
        Dvsat = 0.5 * (T2 + (1.0 / T1) * asinh(T1));
    } else {
        Dvsat = 0.5 * (T2 + (1.0 / T2));
    }
    Dptwg = Dvsat;

    // S/D series resistances, Ref: BSIM4
    Rsource = 0.0;
    Rdrain = 0.0;
    if (RDSMOD == 1) {
        Rdsi = 0.0;
        Dr = 1.0;
        // Rs (Source side resistance for all fingers)
        Vs1 = devsign * V_si1_bi_;
        Vgs1_noswap = Vg - Vs1;
        T2 = Vgs1_noswap - Vfbsdr;
        T3 = sqrt(T2 * T2 + 0.01);
        Vgs_eff = 0.5 * (T2 + T3);
        T5 = 1.0 + PRWG_i * Vgs_eff;
        Vsb1_noswap = Vs1;
        T6 = (1.0 / T5) + PRWB_i * Vsb1_noswap;
        T4 = 0.5 * (T6 + sqrt(T6 * T6 + 0.01));
        Rsource = rdstemp * (RSourceGeo + (RSWMIN_i + RSW_i * T4) * WeffWRFactor);
        // Rd (Drain side resistance for all fingers)
        Vd1 = devsign * V_di1_bi_;
        Vgd1_noswap = Vg - Vd1;
        T2 = Vgd1_noswap - Vfbsdr;
        T3 = sqrt(T2 * T2 + 0.01);
        Vgd_eff = 0.5 * (T2 + T3);
        T5 = 1.0 + PRWG_i * Vgd_eff;
        Vdb1_noswap = Vd1;
        T6 = (1.0 / T5) + PRWB_i * Vdb1_noswap;
        T4 = 0.5 * (T6 + sqrt(T6 * T6 + 0.01));
        Rdrain = rdstemp * (RDrainGeo + (RDWMIN_i + RDW_i * T4) * WeffWRFactor);
    } else {
        // Ref: (1) BSIM4 (2) "Operation and Modeling of the MOS
        // Transistor by Yannis Tsividis
        T0 = 1.0 + PRWG_i * qia;
        T1 = PRWB_i * (sqrtPhistVbs - sqrtPhist);
        T2 = 1.0 / T0 + T1;
        T3 = 0.5 * (T2 + sqrt(T2 * T2 + 0.01));
        Rdsi = rdstemp * (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF;
        Rdrain = RDrainGeo;
        Rsource = RSourceGeo;
        Dr = 1.0 + U0_a / (Dvsat * Dmob) * Cox * Weff / Leff * qia * Rdsi;
        if (RDSMOD == 2) {
            Rdsi = rdstemp * (RSourceGeo + (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF + RDrainGeo);
            Rdrain = 0.0;
            Rsource = 0.0;
            Dr = 1.0 + U0_a / (Dvsat * Dmob) * Cox * Weff / Leff * qia * Rdsi;
        }
    }

    // Non-saturation effect
    T0 = A1_t + A2_t / (qia + 2.0 * n * Vtm);
    DQSD = qs - qdeff;
    T1 = T0 * DQSD * DQSD;
    T2 = T1 + 1.0 - 0.001;
    T3 = -1.0 + 0.5 * (T2 + sqrt(T2 * T2 + 0.004));
    Nsat = 0.5 * (1.0 + sqrt(1.0 + T3));
    Nsat = Smooth2(Nsat, 1.0, 0.01);

    // MNUD model to enhance Id-Vd fitting flexibility
    T0 = (qs + qdeff);
    T1 = (qs - qdeff);
    T2 = T1 / (T0 + M0_t);
    T3 = K0_t * T2 * T2;
    Mnud = 1.0 + T3;

    // MNUD1 to enhance the fitting flexibility for the gm/Id - similar
    // approach used in BSIM - CMG
    T9 = C0_t / (fmax(0, C0SI_t + C0SISAT_t * T1 * T1) * T0 + 2.0 * n * Vtm);
    Mnud1 = lexp(-T9);
    Dtot = Dmob * Dvsat * Dr;

    // Effective mobility including mobility degradation
    ueff = U0_a / Dtot;

    // I-V
    ids = 2.0 * NF * nq * ueff * Weff / Leff * Cox * nVt * nVt * ((qs - qdeff) * (1.0 + qs + qdeff)) * Moc / Nsat * Mnud * Mnud1;
    ids = ids * IDS0MULT;

    // High-voltage model begins: Ref. - Harshit Agarwal et.al., IEEE TED vol.66,
    // issue 10, pp.4258,       2019

    if (RDSMOD == 1 && HVMOD == 1) {
        vbi_drift = Vt * log(NDEP_i * NDR / pow(ni, 2.0));
        if ((SHMOD != 0.0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
            vbi_drift = Vt * sqrt(vbi_drift * vbi_drift + 1.0e-6);
        }
        T4 = 1.0 - PDRWB * Vsb_noswap;
        T4 = Smooth(T4, 0.0, 1.0e-3);
        T1 = qs - PTWGHV1;
        T1 = Smooth(T1, 0.1, 2.0);
        T2 = 10.0 * PSATXHV * T1 / (10.0 * PSATXHV + T1);
        vdrift_eff = VDRIFT_t * (1.0 + PTWGHV * T2);
        T11 = NF * Weff * P_Q * vdrift_eff;
        if (RDLCW != 0) {
            Vdi1_abs = abs(V_di1_di_);
            if (GADRIFT == 0) {
                T9 = 1.0;
            } else {
                T10 = Smooth(Vdi1_abs - RDVDS, 0, 0.5);
                T9 = 1.0 + T10 * GADRIFT;
            }
            if (CMD1 != 0 && RBODYMOD != 2) {
                // strobe("Warning: Enable RBODYMOD=2");
            }
            if ((IIMOD != 0) && (CMD1 > 0)) {
                Vb_cm = sqrt(V_bi_b_ * V_bi_b_ + pow(10, 2 * (-3 - log(CMD1)) / CMD2));
                idrift_sat_d = T11 * NDRIFTD * T9 * (1 + CMD1 * pow(Vb_cm, CMD2));
            } else {
                idrift_sat_d = T11 * NDRIFTD * T9;
            }
            T2 = 1.0 + Vsb_noswap / vbi_drift;
            T2 = Smooth(T2, 0.0, 0.05);
            T6 = (1.0 - DRB1 * (sqrt(T2) - 1.0) - DRB2 * Vsb_noswap);
            T6 = Smooth(T6, 0.0, 0.05);
            idrift_sat_d = T6 * idrift_sat_d;
            T7 = rdstemphv * RDLCW * WeffWRFactor * T4;
            Vdrift_sat_d = idrift_sat_d * T7;
            delta_hv = pow(Vdi1_abs, 4 - MDRIFT) / (pow(Vdi1_abs, 4 - MDRIFT) + HVFACTOR * pow(Vdrift_sat_d, 4 - MDRIFT));
            T5 = pow(delta_hv, 1.0 / MDRIFT);
            T8 = T5 * Vdi1_abs / Vdrift_sat_d;
            T8 = Smooth(T8, 0.0, 1.0e-3);
            rdrift_d = T7 * pow(1.0 + pow(T8, MDRIFT), 1.0 / MDRIFT);
        }
        if (RSLCW != 0) {
            Vsi1_abs = abs(V_si_si1_);
            if (CMS1 != 0 && RBODYMOD != 2) {
                // strobe("Warning: Enable RBODYMOD=2");
            }
            if ((IIMOD != 0) && (CMS1 > 0)) {
                Vb_cm = sqrt(V_bi_b_ * V_bi_b_ + pow(10, 2 * (-3 - log(CMS1)) / CMS2));
                idrift_sat_s = T11 * NDRIFTS * (1 + CMS1 * pow(Vb_cm, CMS2));
            } else {
                idrift_sat_s = T11 * NDRIFTS;
            }
            T2 = 1.0 + Vsb_noswap / vbi_drift;
            T2 = Smooth(T2, 0.0, 0.05);
            T6 = (1.0 - DRB1 * (sqrt(T2) - 1.0) - DRB2 * Vsb_noswap);
            T6 = Smooth(T6, 0.0, 0.05);
            idrift_sat_s = T6 * idrift_sat_s;
            T7 = rdstemphv * RSLCW * WeffWRFactor * T4;
            Vdrift_sat_s = idrift_sat_s * T7;
            delta_hv = pow(Vsi1_abs, 4 - MDRIFT) / (pow(Vsi1_abs, 4 - MDRIFT) + HVFACTOR * pow(Vdrift_sat_s, 4 - MDRIFT));
            T5 = pow(delta_hv, 1.0 / MDRIFT);
            T8 = T5 * Vsi1_abs / Vdrift_sat_s;
            T8 = Smooth(T8, 0.0, 1.0e-3);
            rdrift_s = T7 * pow(1.0 + pow(T8, MDRIFT), 1.0 / MDRIFT);
        }
        if (RDLCW != 0 && RSLCW != 0) {
            T5 = sigvds * ids / fmin(idrift_sat_d, idrift_sat_s);
            T5 = Smooth2(T5, 1.0, DSMOOTH);
            T5 = T5 + 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) - 0.5 - 0.25 * DSMOOTH;
            T5 = Smooth(T5, -1.0, DSMOOTH);
            T5 = T5 - 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) + 0.5;
            ids = sigvds * fmin(idrift_sat_d, idrift_sat_s) * T5;
        } else {
            if (RDLCW != 0) {
                T5 = sigvds * ids / idrift_sat_d;
                T5 = Smooth2(T5, 1.0, DSMOOTH);
                T5 = T5 + 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) - 0.5 - 0.25 * DSMOOTH;
                T5 = Smooth(T5, -1.0, DSMOOTH);
                T5 = T5 - 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) + 0.5;
                ids = sigvds * idrift_sat_d * T5;
            }
            if (RSLCW != 0) {
                T5 = sigvds * ids / idrift_sat_s;
                T5 = Smooth2(T5, 1.0, DSMOOTH);
                T5 = T5 + 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) - 0.5 - 0.25 * DSMOOTH;
                T5 = Smooth(T5, -1.0, DSMOOTH);
                T5 = T5 - 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) + 0.5;
                ids = sigvds * idrift_sat_s * T5;
            }
        }
    }
    IDRIFTSATD = MULT_I * idrift_sat_d;

    QIOV = 0;
    QBOV = 0;
    QIOVS = 0;
    QBOVS = 0;

    // CV calculations for HVMOD
    if (RDSMOD == 1 && HVCAP == 1 && HVMOD == 1) {
        vgfbdrift = -Vgd_ov_noswapcv - VFBOV;
        vgfbdrift = vgfbdrift / Vt;
        gamhv = sqrt(2.0 * P_Q * epssi * NDR * inv_Vt) / Cox;
        phibHV = lln(NDR / ni);
        psip_k = PO_psip(vgfbdrift, gamhv, 0, phibHV);
        q_k = BSIM_q(psip_k, phibHV, Vdcv_noswap / Vt, gamhv, 1.0);

        // calculate nq for the drift region
        psipclamp_hv = Smooth(psip_k, 1.0, 2.0);
        sqrtpsip_k = sqrt(psipclamp_hv);
        psiavg_hv = psip_k - 2.0 * q_k;
        T0 = Smooth(psiavg_hv, 1.0, 2.0);
        nq_hv = 1.0 + gamhv / (sqrtpsip_k + sqrt(T0));
        psi_k = psip_k - 2 * q_k;

        // contribution due to accumulation of the overlap region
        QBOV = NF * Wact * LOVER * P_EPS0 * EPSROX / BSIMBULKTOXP * Vt * (vgfbdrift - psi_k - 2 * nq_hv * q_k);

        // contribution due to inversion of the overlap region
        if (SLHV > 0) {
            T1 = 1 + q_k / SLHV1;
            T2 = SLHV * 1.9e-9 / T1;
            T0 = 3.9 * P_EPS0 / (BSIMBULKTOXP * 3.9 / EPSROX + T2 / epsratio);
        } else {
            T0 = P_EPS0 * EPSROX / BSIMBULKTOXP;
        }
        QIOV = NF * Wact * LOVERACC * 2 * nq_hv * Vt * T0 * q_k;

        // For symmetric device, adding contribution of the source side drift region

        if (HVCAPS == 1) {
            vgfbdrift = -devsign * V_gm_si_ - VFBOV;
            vgfbdrift = vgfbdrift / Vt;
            psip_k = PO_psip(vgfbdrift, gamhv, 0, phibHV);
            q_k = BSIM_q(psip_k, phibHV, devsign * V_si_bi_ / Vt, gamhv, 1.0);

            psipclamp_hv = Smooth(psip_k, 1.0, 2.0);
            sqrtpsip_k = sqrt(psipclamp_hv);
            psiavg_hv = psip_k - 2.0 * q_k;
            T0 = Smooth(psiavg_hv, 1.0, 2.0);
            nq_hv = 1.0 + gamhv / (sqrtpsip_k + sqrt(T0));
            psi_k = psip_k - 2 * q_k;

            QBOVS = NF * Wact * LOVER * P_EPS0 * EPSROX / BSIMBULKTOXP * Vt * (vgfbdrift - psi_k - 2 * nq_hv * q_k);

            if (SLHV > 0) {
                T1 = 1 + q_k / SLHV1;
                T2 = SLHV * 1.9e-9 / T1;
                T0 = 3.9 * P_EPS0 / (BSIMBULKTOXP * 3.9 / EPSROX + T2 / epsratio);
            } else {
                T0 = P_EPS0 * EPSROX / BSIMBULKTOXP;
            }
            QIOVS = NF * Wact * LOVERACC * 2 * nq_hv * Vt * T0 * q_k;
        }
    }

    Gcrg = 0.0;
    if (RGATEMOD > 1) {
        idsovvds = ueff * Weff / Leff * Cox * qia;
        T9 = XRCRG2 * Vt;
        T0 = T9 * ueff * Weff / Leff * Cox;
        Gcrg = XRCRG1 * NF * (T0 + idsovvds);
        if (RGATEMOD == 2) {
            Rgeltd = 1.0 / Grgeltd;
            if (Rgeltd < minr) {
                Rgeltd = minr;
                Grgeltd = 1.0 / Rgeltd;
            }
            T11 = Grgeltd + Gcrg;
            Gcrg = Grgeltd * Gcrg / T11;
        }
    }

    // Impact ionization currents, Ref: BSIM4
    if (HVMOD == 0) {
        if ((ALPHA0_a <= 0.0) || (BETA0_a <= 0.0)) {
            Iii = 0.0;
        } else if (diffVds > BETA0_a / EXPL_THRESHOLD) {
            T1 = -BETA0_a / diffVds;
            Iii = ALPHA0_a * diffVds * ids * lexp(T1) / Mscbe;
        } else {
            Iii = ALPHA0_a * diffVds * ids * MIN_EXPL / Mscbe;
        }
    } else if (HVMOD == 1) {
        Vdssatii = (1.0 + BETA1_i * Vds) * Vdssat;
        T7 = pow((Vds / Vdssatii) + 1.0e-6, 1.0 / DELTA_t);
        T8 = pow(1.0 + T7, -DELTA_t);
        Vdseffii = Vds * T8;
        diffVdsii = Vds - Vdseffii;
        diffVdsii = Smooth(diffVdsii, 0.0, 1.0e-3);
        BETA0_eff = 0.5 * BETA0_a * (1.0 + pow(Vdseffii, BETA2_i));
        T1 = 1.0 + ALPHA4 * lexp(ALPHA3 * Vdsx);
        ALPHA0_eff = ALPHA0_a / T1;
        T2 = ALPHA0_eff * (1.0 + ALPHA1 * Vbsx + ALPHA2 * Vbsx * Vbsx);
        ALPHA0_eff = Smooth(T2, 0.0, 1.0e-12);
        if ((ALPHA0_a <= 0.0) || (BETA0_a <= 0.0)) {
            Iii = 0.0;
        } else if (diffVdsii > BETA0_eff / EXPL_THRESHOLD) {
            T1 = -BETA0_eff / pow(diffVdsii, BETA3);
            Iii = ALPHA0_eff * diffVdsii * ids * lexp(T1) / Mscbe;
        } else {
            Iii = ALPHA0_eff * diffVdsii * ids * MIN_EXPL / Mscbe;
        }
    }
    // Secondary impact ionization in the drift region
    if (HVMOD == 1 && IIMOD == 1) {
        T1 = qs - PTWGHV1II;
        T1 = Smooth(T1, 0.1, 2.0);
        T2 = 10.0 * PSATXHVII * T1 / (10.0 * PSATXHVII + T1);
        vdrift_eff = VDRIFT_t * (1.0 + PTWGHVII * T2);
        Ntot = DRII1 * ids / (NF * Weff * P_Q * vdrift_eff);
        Nextra = Ntot / NDRIFTD - 1.0;
        Nextra = Smooth(Nextra, 0.0, DELTAII);
        Nextra = NDRIFTD * Nextra;
        if (CMD1 > 0) {
            T2 = Smooth(devsign * V_d_s_ - DRII3 * Vdseffii - DRII2 - CMD1 * pow(Vb_cm, DRII4), 0.0, 0.05);
        } else {
            T2 = Smooth(devsign * V_d_s_ - DRII3 * Vdseffii - DRII2, 0.0, 0.05);
        }
        T3 = 2.0 * P_Q / (EPSRSUB * P_EPS0) * Nextra;
        T3 = pow(T3 * T2, 0.5);
        T4 = ALPHADR1 * Vbsx + ALPHADR2 * Vbsx * Vbsx;
        T5 = ALPHADR3 * T2 + ALPHADR4 * pow(T2, DREXP);
        T6 = ALPHADR * (1.0 + T4 + T5);
        ALPHADR_eff = Smooth(T6, 0.0, 1.0e-12);
        if (T3 > BETADR / EXPL_THRESHOLD) {
            T1 = -BETADR / T3;
            IsubDR = ALPHADR_eff * T3 * ids * lexp(T1);
        } else {
            IsubDR = ALPHADR_eff * T3 * ids * MIN_EXPL;
        }
    }

    ISUB = Iii * MULT_I * devsign;

    // Gate currents, Ref: BSIM4
    igbinv = 0.0;
    igbacc = 0.0;
    igb = 0.0;
    igcs = 0.0;
    igcd = 0.0;
    igs = 0.0;
    igd = 0.0;

    if ((IGCMOD != 0) || (IGBMOD != 0)) {
        Voxm = nVt * (vgfb - psip + qs + qdeff);
        T1 = sqrt(Voxm * Voxm + 1.0e-4);
        Voxmacc = 0.5 * (-Voxm + T1);
        Voxminv = 0.5 * (Voxm + T1);
        // Igbinv
        if (IGBMOD != 0) {
            T1 = Voxm / NIGBACC_i / Vt;
            Vaux_Igbacc = NIGBACC_i * Vt * ln_one_plus_exp(-T1);
            T2 = AIGBACC_i - BIGBACC_i * Voxmacc;
            T3 = 1.0 + CIGBACC_i * Voxmacc;
            T4 = -7.45669e11 * TOXE * T2 * T3;
            T5 = lexp(T4);
            T6 = 4.97232e-7;
            igbacc = NF * Weff * Leff * T6 * ToxRatio * Vg * Vaux_Igbacc * T5;
            igbacc = igbacc * igtemp;
            T1 = (Voxm - EIGBINV_i) / NIGBINV_i / Vt;
            Vaux_Igbinv = NIGBINV_i * Vt * ln_one_plus_exp(T1);
            T2 = AIGBINV_i - BIGBINV_i * Voxminv;
            T3 = 1.0 + CIGBINV_i * Voxminv;
            T4 = -9.82222e11 * TOXE * T2 * T3;
            T5 = lexp(T4);
            T6 = 3.75956e-7;
            igbinv = NF * Weff * Leff * T6 * ToxRatio * Vg * Vaux_Igbinv * T5;
            igbinv = igbinv * igtemp;
            igb = igbacc + igbinv;
        }
        if (IGCMOD != 0) {
            // Igcinv
            T1 = AIGC_i - BIGC_i * Voxminv;
            T2 = 1.0 + CIGC_i * Voxminv;
            T3 = Bechvb * T1 * T2;
            T4 = nq * nVt * (qs + qdeff) * lexp(T3);
            igc0 = NF * Aechvb * T4 * (Vg + 0.5 * Vdsx - 0.5 * (Vs + Vd)) * igtemp;
            // Gate-current partitioning
            Vdseffx = sqrt(Vdseff * Vdseff + 0.01) - 0.1;
            T1 = PIGCD_i * Vdseffx;
            T1_exp = lexp(-T1);
            T3 = T1 + T1_exp - 1.0 + 1.0e-4;
            T4 = 1.0 - (T1 + 1.0) * T1_exp + 1.0e-4;
            T5 = T1 * T1 + 2.0e-4;
            if (sigvds > 0) {
                igcd = igc0 * T4 / T5;
                igcs = igc0 * T3 / T5;
            } else {
                igcs = igc0 * T4 / T5;
                igcd = igc0 * T3 / T5;
            }
            // Igs
            T2 = Vgs_noswap - Vfbsdr;
            Vgs_eff = sqrt(T2 * T2 + 1.0e-4);
            if (IGCLAMP == 1) {
                T1 = hypsmooth((AIGS_i - BIGS_i * Vgs_eff), 1.0e-6);
                if (CIGS_i < 0.01) {
                    CIGS_i = 0.01;
                }
            } else {
                T1 = AIGS_i - BIGS_i * Vgs_eff;
            }
            T2 = 1.0 + CIGS_i * Vgs_eff;
            T3 = BechvbEdge * T1 * T2;
            T4 = lexp(T3);
            igs_mult = igtemp * NF * AechvbEdge * DLCIG_i;
            igs = igs_mult * Vgs_noswap * Vgs_eff * T4;
            // Igd
            T2 = Vgd_noswap - Vfbsdr;
            Vgd_eff = sqrt(T2 * T2 + 1.0e-4);
            if (IGCLAMP == 1) {
                T1 = hypsmooth((AIGD_i - BIGD_i * Vgd_eff), 1.0e-6);
                if (CIGD_i < 0.01) {
                    CIGD_i = 0.01;
                }
            } else {
                T1 = AIGD_i - BIGD_i * Vgd_eff;
            }
            T2 = 1.0 + CIGD_i * Vgd_eff;
            T3 = BechvbEdge * T1 * T2;
            T4 = lexp(T3);
            igd_mult = igtemp * NF * AechvbEdge * DLCIGD_i;
            igd = igd_mult * Vgd_noswap * Vgd_eff * T4;
        }
    }
    IGS = devsign * MULT_I * igs;
    IGD = devsign * MULT_I * igd;
    IGB = devsign * MULT_I * igb;
    IGCS = devsign * MULT_I * igcs;
    IGCD = devsign * MULT_I * igcd;

    // GIDL and GISL currents, Ref: BSIM4
    igisl = 0.0;
    igidl = 0.0;
    if (GIDLMOD != 0) {
        T0 = epsratio * TOXE;
        // GIDL
        if ((AGIDL_i <= 0.0) || (BGIDL_t <= 0.0) || (CGIDL_i < 0.0)) {
            T6 = 0.0;
        } else {
            T1 = (-Vgd_noswap - EGIDL_i + Vfbsdr) / T0;
            T1 = hypsmooth(T1, 1.0e-2);
            T2 = BGIDL_t / (T1 + 1.0e-3);
            if (CGIDL_i != 0.0) {
                T3 = Vdb_noswap * Vdb_noswap * Vdb_noswap;
                T4 = CGIDL_i + abs(T3) + 1.0e-4;
                T5 = hypsmooth(T3 / T4, 1.0e-6) - 1.0e-6;
            } else {
                T5 = 1.0;
            }
            T6 = AGIDL_i * Weff * T1 * lexp(-T2) * T5;
        }
        igidl = T6;
        // GISL
        if ((AGISL_i <= 0.0) || (BGISL_t <= 0.0) || (CGISL_i < 0.0)) {
            T6 = 0.0;
        } else {
            T1 = (-Vgs_noswap - EGISL_i + Vfbsdr) / T0;
            T1 = hypsmooth(T1, 1.0e-2);
            T2 = BGISL_t / (T1 + 1.0e-3);
            if (CGISL_i != 0.0) {
                T3 = Vsb_noswap * Vsb_noswap * Vsb_noswap;
                T4 = CGISL_i + abs(T3) + 1.0e-4;
                T5 = hypsmooth(T3 / T4, 1.0e-6) - 1.0e-6;
            } else {
                T5 = 1.0;
            }
            T6 = AGISL_i * Weff * T1 * lexp(-T2) * T5;
        }
        igisl = T6;
    }
    IGIDL = devsign * MULT_I * NF * igidl;
    IGISL = devsign * MULT_I * NF * igisl;

    // Junction currents and capacitances
    // Source-side junction currents
    T0 = Vbs_jct / Nvtms;
    T1 = lexp(T0) - 1.0;
    T2 = IVjsmRev + SslpRev * (Vbs_jct - VjsmRev);
    T3 = T1 * T2;
    T1 = (BVS + Vbs_jct) / Nvtms;
    T2 = lexp(-T1);
    T4 = Isbs * (lexp(T0) + XExpBVS - 1.0 - XJBVS * T2);
    T5 = IVjsmFwd + SslpFwd * (Vbs_jct - VjsmFwd);

    if (Isbs > 0.0) {
        T6 = T3 / 2.0 * (1.0 - tanh((Vbs_jct - VjsmRev) / Nvtms)) + T4 / 2.0 * (1.0 + tanh((Vbs_jct - VjsmRev) / Nvtms));
        Ibs = T6 / 2.0 * (1.0 - tanh((Vbs_jct - VjsmFwd) / Nvtms)) + T5 / 2.0 * (1.0 + tanh((Vbs_jct - VjsmFwd) / Nvtms));
    } else {
        Ibs = 0.0;
    }

    // Source-side junction tunneling currents
    if (JTSS_t > 0.0) {
        if ((VTSS - Vbs_jct) < (VTSS * 1.0e-3)) {
            T0 = -Vbs_jct / Vtm0 / NJTS_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibs = Ibs - ASeff * JTSS_t * T1;
        } else {
            T0 = -Vbs_jct / Vtm0 / NJTS_t;
            T1 = lexp(T0 * VTSS / (VTSS - Vbs_jct)) - 1.0;
            Ibs = Ibs - ASeff * JTSS_t * T1;
        }
    }
    if (JTSSWS_t > 0.0) {
        if ((VTSSWS - Vbs_jct) < (VTSSWS * 1.0e-3)) {
            T0 = -Vbs_jct / Vtm0 / NJTSSW_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibs = Ibs - PSeff * JTSSWS_t * T1;
        } else {
            T0 = -Vbs_jct / Vtm0 / NJTSSW_t;
            T1 = lexp(T0 * VTSSWS / (VTSSWS - Vbs_jct)) - 1.0;
            Ibs = Ibs - PSeff * JTSSWS_t * T1;
        }
    }
    if (JTSSWGS_t > 0.0) {
        if ((VTSSWGS - Vbs_jct) < (VTSSWGS * 1.0e-3)) {
            T0 = -Vbs_jct / Vtm0 / NJTSSWG_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibs = Ibs - Weffcj * NF * JTSSWGS_t * T1;
        } else {
            T0 = -Vbs_jct / Vtm0 / NJTSSWG_t;
            T1 = lexp(T0 * VTSSWGS / (VTSSWGS - Vbs_jct)) - 1.0;
            Ibs = Ibs - Weffcj * NF * JTSSWGS_t * T1;
        }
    }

    // Drain-side junction currents
    T0 = Vbd_jct / Nvtmd;
    T1 = lexp(T0) - 1.0;
    T2 = IVjdmRev + DslpRev * (Vbd_jct - VjdmRev);
    T3 = OneMinusXpart * T1 * T2;
    T1 = (BVD + Vbd_jct) / Nvtmd;
    T2 = lexp(-T1);
    T4 = OneMinusXpart * Isbd * (lexp(T0) + XExpBVD - 1.0 - XJBVD * T2);
    T5 = OneMinusXpart * (IVjdmFwd + DslpFwd * (Vbd_jct - VjdmFwd));

    if (Isbd > 0.0) {
        if (OneMinusXpart > 0.0) {
            T6 = T3 / 2.0 * (1.0 - tanh((Vbd_jct - VjdmRev) / Nvtmd)) + T4 / 2.0 * (1.0 + tanh((Vbd_jct - VjdmRev) / Nvtmd));
            Ibd = T6 / 2.0 * (1.0 - tanh((Vbd_jct - VjdmFwd) / Nvtmd)) + T5 / 2.0 * (1.0 + tanh((Vbd_jct - VjdmFwd) / Nvtmd));
        } else {
            Ibd = 0.0;
        }
        if (XPART > 0.0 && RBODYHVMOD == 1) {
            T0 = Vbd_ext / Nvtmd;
            T1 = lexp(T0) - 1.0;
            T2 = IVjdmRev + DslpRev * (Vbd_ext - VjdmRev);
            T3 = XPART * T1 * T2;
            T1 = (BVD + Vbd_ext) / Nvtmd;
            T2 = lexp(-T1);
            T4 = XPART * Isbd * (lexp(T0) + XExpBVD - 1.0 - XJBVD * T2);
            T5 = XPART * (IVjdmFwd + DslpFwd * (Vbd_ext - VjdmFwd));

            T6 = T3 / 2.0 * (1.0 - tanh((Vbd_ext - VjdmRev) / Nvtmd)) + T4 / 2.0 * (1.0 + tanh((Vbd_ext - VjdmRev) / Nvtmd));
            Ibd_ext = T6 / 2.0 * (1.0 - tanh((Vbd_ext - VjdmFwd) / Nvtmd)) + T5 / 2.0 * (1.0 + tanh((Vbd_ext - VjdmFwd) / Nvtmd));
        } else {
            Ibd_ext = 0.0;
        }
    } else {
        Ibd = 0.0;
        Ibd_ext = 0.0;
    }

    // Drain-side junction tunneling currents
    if (JTSD_t > 0.0) {
        if ((VTSD - Vbd_jct) < (VTSD * 1.0e-3)) {
            T0 = -Vbd_jct / Vtm0 / NJTSD_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibd = Ibd - OneMinusXpart * ADeff * JTSD_t * T1;
        } else {
            T0 = -Vbd_jct / Vtm0 / NJTSD_t;
            T1 = lexp(T0 * VTSD / (VTSD - Vbd_jct)) - 1.0;
            Ibd = Ibd - OneMinusXpart * ADeff * JTSD_t * T1;
        }
    }
    if (JTSSWD_t > 0.0) {
        if (XPART > 0.0 && RBODYHVMOD == 1) {
            if (PDeff > Weffcj * NF) {
                T2 = OneMinusXpart * (PDeff - Weffcj * NF) * JTSSWD_t;
            } else {
                T2 = OneMinusXpart * PDeff * JTSSWD_t;
            }
        } else {
            T2 = OneMinusXpart * PDeff * JTSSWD_t;
        }
        if ((VTSSWD - Vbd_jct) < (VTSSWD * 1.0e-3)) {
            T0 = -Vbd_jct / Vtm0 / NJTSSWD_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibd = Ibd - T2 * T1;
        } else {
            T0 = -Vbd_jct / Vtm0 / NJTSSWD_t;
            T1 = lexp(T0 * VTSSWD / (VTSSWD - Vbd_jct)) - 1.0;
            Ibd = Ibd - T2 * T1;
        }
    }
    if (JTSSWGD_t > 0.0) {
        if ((VTSSWGD - Vbd_jct) < (VTSSWGD * 1.0e-3)) {
            T0 = -Vbd_jct / Vtm0 / NJTSSWGD_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibd = Ibd - Weffcj * NF * JTSSWGD_t * T1;
        } else {
            T0 = -Vbd_jct / Vtm0 / NJTSSWGD_t;
            T1 = lexp(T0 * VTSSWGD / (VTSSWGD - Vbd_jct)) - 1.0;
            Ibd = Ibd - Weffcj * NF * JTSSWGD_t * T1;
        }
    }
    if (XPART > 0.0) {
        if (JTSD_t > 0.0) {
            if ((VTSD - Vbd_ext) < (VTSD * 1.0e-3)) {
                T0 = -Vbd_ext / Vtm0 / NJTSD_t;
                T1 = lexp(T0 * 1.0e3) - 1.0;
                Ibd_ext = Ibd_ext - XPART * ADeff * JTSD_t * T1;
            } else {
                T0 = -Vbd_ext / Vtm0 / NJTSD_t;
                T1 = lexp(T0 * VTSD / (VTSD - Vbd_ext)) - 1.0;
                Ibd_ext = Ibd_ext - XPART * ADeff * JTSD_t * T1;
            }
        }
        if (JTSSWD_t > 0.0) {
            if (PDeff > Weffcj * NF) {
                T2 = (XPART * (PDeff - Weffcj * NF) + Weffcj * NF) * JTSSWD_t;
            } else {
                T2 = XPART * PDeff * JTSSWD_t;
            }
            if ((VTSSWD - Vbd_ext) < (VTSSWD * 1.0e-3)) {
                T0 = -Vbd_ext / Vtm0 / NJTSSWD_t;
                T1 = lexp(T0 * 1.0e3) - 1.0;
                Ibd_ext = Ibd_ext - T2 * T1;
            } else {
                T0 = -Vbd_ext / Vtm0 / NJTSSWD_t;
                T1 = lexp(T0 * VTSSWD / (VTSSWD - Vbd_ext)) - 1.0;
                Ibd_ext = Ibd_ext - T2 * T1;
            }
        }
    }

    // Junction capacitances (no swapping)
    // Source-to-bulk junction
    Czbs = CJS_t * ASeff;
    Czbssw = CJSWS_t * PSeff;
    Czbsswg = CJSWGS_t * Weffcj * NF;
    czbs_p1 = pow(0.1, -MJS);
    if (MJS == 1) {
        czbs_p2 = 1.5 - log(0.1);
    } else {
        czbs_p2 = 1.0 / (1.0 - MJS) * (1.0 - 0.05 * MJS * (1.0 + MJS) * czbs_p1);
    }
    czbssw_p1 = pow(0.1, -MJSWS);
    if (MJSWS == 1) {
        czbssw_p2 = 1.5 - log(0.1);
    } else {
        czbssw_p2 = 1.0 / (1.0 - MJSWS) * (1.0 - 0.05 * MJSWS * (1.0 + MJSWS) * czbssw_p1);
    }
    czbsswg_p1 = pow(0.1, -MJSWGS);
    if (MJSWGS == 1) {
        czbsswg_p2 = 1.5 - log(0.1);
    } else {
        czbsswg_p2 = 1.0 / (1.0 - MJSWGS) * (1.0 - 0.05 * MJSWGS * (1.0 + MJSWGS) * czbsswg_p1);
    }
    Qbsj1 = JunCap(Czbs, Vbs_jct, PBS_t, MJS, czbs_p1, czbs_p2);
    Qbsj2 = JunCap(Czbssw, Vbs_jct, PBSWS_t, MJSWS, czbssw_p1, czbssw_p2);
    Qbsj3 = JunCap(Czbsswg, Vbs_jct, PBSWGS_t, MJSWGS, czbsswg_p1, czbsswg_p2);
    Qbsj = Qbsj1 + Qbsj2 + Qbsj3;

    // Drain-to-bulk junction
    Czbd = OneMinusXpart * CJD_t * ADeff;
    if (PDeff > Weffcj * NF) {
        if (XPART > 0.0 && RBODYHVMOD == 1) {
            Czbdsw = OneMinusXpart * CJSWD_t * (PDeff - Weffcj * NF);
        } else {
            Czbdsw = OneMinusXpart * CJSWD_t * PDeff;
        }
    } else {
        Czbdsw = OneMinusXpart * CJSWD_t * PDeff;
    }
    Czbdswg = CJSWGD_t * Weffcj * NF;
    czbd_p1 = pow(0.1, -MJD);
    if (MJD == 1) {
        czbd_p2 = 1.5 - log(0.1);
    } else {
        czbd_p2 = 1.0 / (1.0 - MJD) * (1.0 - 0.05 * MJD * (1.0 + MJD) * czbd_p1);
    }
    czbdsw_p1 = pow(0.1, -MJSWD);
    if (MJSWD == 1) {
        czbdsw_p2 = 1.5 - log(0.1);
    } else {
        czbdsw_p2 = 1.0 / (1.0 - MJSWD) * (1.0 - 0.05 * MJSWD * (1.0 + MJSWD) * czbdsw_p1);
    }
    czbdswg_p1 = pow(0.1, -MJSWGD);
    if (MJSWGD == 1) {
        czbdswg_p2 = 1.5 - log(0.1);
    } else {
        czbdswg_p2 = 1.0 / (1.0 - MJSWGD) * (1.0 - 0.05 * MJSWGD * (1.0 + MJSWGD) * czbdswg_p1);
    }
    Qbdj1 = JunCap(Czbd, Vbd_jctcv, PBD_t, MJD, czbd_p1, czbd_p2);
    Qbdj2 = JunCap(Czbdsw, Vbd_jctcv, PBSWD_t, MJSWD, czbdsw_p1, czbdsw_p2);
    Qbdj3 = JunCap(Czbdswg, Vbd_jctcv, PBSWGD_t, MJSWGD, czbdswg_p1, czbdswg_p2);
    Qbdj = Qbdj1 + Qbdj2 + Qbdj3;
    if (XPART > 0.0 && RBODYHVMOD == 1) {
        Czbd = XPART * CJD_t * ADeff;
        if (PDeff > Weffcj * NF) {
            Czbdsw = CJSWD_t * (XPART * (PDeff - Weffcj * NF) + Weffcj * NF);
        } else {
            Czbdsw = XPART * CJSWD_t * PDeff;
        }
        // Czbdswg    = 0.0 >> (no gate-edge contribution to Qbdj_ext)
        Qbdj1_ext = JunCap(Czbd, Vbd_ext, PBD_t, MJD, czbd_p1, czbd_p2);
        Qbdj2_ext = JunCap(Czbdsw, Vbd_ext, PBSWD_t, MJSWD, czbdsw_p1, czbdsw_p2);
        Qbdj_ext = Qbdj1_ext + Qbdj2_ext;
    } else {
        Qbdj_ext = 0.0;
    }

    // Sub-surface leakage drain current
    if (SSLMOD != 0) {
        T1 = pow(NDEP_i / 1.0e23, SSLEXP1);
        T2 = pow(300.0 / DevTemp, SSLEXP2);
        T3 = (devsign * SSL5 * V_bi_si_) / Vt;
        SSL0_NT = SSL0 * lexp(-T1 * T2);
        SSL1_NT = SSL1 * T2 * T1;
        PHIB_SSL = SSL3 * tanh(lexp(devsign * SSL4 * (V_gi_bi_ - VTH - V_si_bi_)));
        Issl = sigvds * NF * Weff * SSL0_NT * lexp(T3) * lexp(-SSL1_NT * Leff) * lexp(PHIB_SSL / Vt) * (lexp(SSL2 * Vdsx / Vt) - 1.0);
        I_di_si_ = devsign * MULT_I * Issl;
    }

    // Harshit's new flicker noise model. Ref: H. Agarwal et. al., IEEE J - EDS, vol.3, no.4, April 2015.
    Nt = 4.0 * Vt * P_Q;
    Esatnoi = 2.0 * VSAT_a / ueff;
    if (EM <= 0.0) {
        DelClm = 0.0;
    } else {
        T0 = (diffVds / litl + EM) / Esatnoi;
        DelClm = litl * lln(T0);
        if (DelClm < 0.0) {
            DelClm = 0.0;
        }
    }
    Nstar = Vt / P_Q * (Cox + Cdep + CIT_i);
    Nl = 2.0 * nq * Cox * Vt * qdeff * Mnud1 * Mnud / P_Q;
    T0a = P_Q * P_Q * P_Q * Vt * abs(ids) * ueff;
    T0b = P_Q * Vt * ids * ids;
    T0c = NOIA + NOIB * Nl + NOIC * Nl * Nl;
    T0d = (Nl + Nstar) * (Nl + Nstar);
    T0e = NOIA * P_Q * Vt;
    if (FNOIMOD == 1) {
        LeffnoiH = Leff;
        vgfbh = (Vg - VFB_i) / Vt;
        gam_h = sqrt(2.0 * P_Q * epssi * HNDEP / Vt) / Cox;
        phib_h = log(HNDEP / ni);

        // Pinch-Off potential for halo region
        psiph = PO_psip(vgfbh, gam_h, 0.0, phib_h);

        // Normalized inversion charge at source } of halo MOSFET
        qsh = BSIM_q(psiph, phib_h, vs, gam_h, 1.0);
        psiphclamp = Smooth(psiph, 1.0, 2.0);
        nq_h = 1.0 + gam_h / (2.0 * sqrt(psiphclamp));

        // Setting mobility of halo region equal to the mobility of the channel. In general, U0H < ueff
        U0_i_h = ueff;
        beta_h = U0_i_h * Cox * Weff;
        beta_ch = ueff * Cox * Weff;

        // Normalized drain current for halo transistor. Eq. (14) of the paper
        i1 = ids * LH1 / (2.0 * nq_h * beta_h * Vt * Vt);

        // Normalized drain current for channel transistor. Eq. (15) of the paper
        i2 = ids * (LeffnoiH - LH1) / (2.0 * nq * beta_ch * nVt * nVt);
        T0 = (1.0 + 4.0 * (qsh * qsh + qsh - i1));
        if (T0 < 1.0) {
            qdh = 0.0;
        } else {
            // Drain charge of halo transistor. Eq. (16) of the paper
            qdh = -0.5 + 0.5 * sqrt(T0);
        }

        // Source charge of channel transistor. Eq. (17) of the paper
        qsch = -0.5 + 0.5 * sqrt(1.0 + 4.0 * (qdeff * qdeff + qdeff + i2));
        gds_h = 2.0 * nq_h * beta_h * Vt * qdh;
        gds_ch = 2.0 * nq * beta_ch * Vt * qdeff;
        gm_ch = 2.0 * beta_ch * Vt * (qsch - qdeff);
        R_ch = gds_h * (LeffnoiH - LH1);
        R_h = gm_ch * LH1 + gds_ch * LH1;
        t_tot = 1.0 / (R_ch + R_h) / (R_ch + R_h);
        CF_ch = R_ch * R_ch * t_tot;
        CF_h = R_h * R_h * t_tot;

        // Local noise source
        if (Leff != LH1) {
            Np2 = 2.0 * nq * Cox * Vt * qsch / P_Q;
            Leffnoi = LeffnoiH - 2.0 * LINTNOI_i - LH1;
            Leffnoisq = Leffnoi * Leffnoi;
            // Channel transistor LNS
            T1 = 1.0e10 * Cox * Leffnoisq;
            T2 = NOIA * lln((Np2 + Nstar) / (Nl + Nstar));
            T3 = NOIB * (Np2 - Nl);
            T4 = 0.5 * NOIC * (Np2 * Np2 - Nl * Nl);
            T5 = 1.0e10 * Leffnoisq * Weff * NF;
            Ssi_ch = T0a / T1 * (T2 + T3 + T4) + T0b / T5 * DelClm * T0c / T0d;
            T6 = Weff * NF * Leffnoi * 1.0e10 * Nstar * Nstar;
            Swi_ch = T0e / T6 * ids * ids;
            T7 = Swi_ch + Ssi_ch;
            if (T7 > 0.0) {
                FNPowerAt1Hz_ch = (Ssi_ch * Swi_ch) / T7;
            } else {
                FNPowerAt1Hz_ch = 0.0;
            }
        } else {
            FNPowerAt1Hz_ch = 0.0;
        }

        // Halo transistor LNS
        T8 = NOIA2 * P_Q * Vt;
        T9 = Weff * NF * LH1 * 1.0e10 * Nstar * Nstar;
        Swi_h = T8 / T9 * ids * ids;
        T10 = Swi_h;
        if (T10 > 0.0) {
            FNPowerAt1Hz_h = Swi_h;
        } else {
            FNPowerAt1Hz_h = 0.0;
        }
        // Overall noise
        FNPowerAt1Hz = FNPowerAt1Hz_ch * CF_ch + FNPowerAt1Hz_h * CF_h;
        I_di_si_ = flicker_noise(sigvds * MULT_FN * FNPowerAt1Hz, EF, "1overf");
    } else {
        // Parameter checking
        if (LINTNOI >= Leff / 2.0) {
            // strobe("Warning: LINTNOI = %e is too large - Leff for noise is negative.Re - setting LINTNOI = 0. ", LINTNOI);
            LINTNOI_i = 0.0;
        } else {
            LINTNOI_i = LINTNOI;
        }
        // Ref: P. Kushwaha et. al. EDL 2019
        if (NOIA > 0.0 || NOIB > 0.0 || NOIC > 0.0) {
            if (NOIA3 != 0 && NOIA > 0.0) {
                T1 = qia / QSREF_i;
                T2 = 1 + pow(T1, MPOWER_i);
                T3 = NOIA3_i / T2;
                T4 = T3 / NOIA;
                T5 = 0.5 * (T4 + 1 + sqrt((T4 - 1) * (T4 - 1) + 0.25 * SPFN * SPFN));
                NOIAeff = NOIA * T5;
            } else {
                NOIAeff = NOIA;
            }
            Leffnoi = Leff - 2.0 * LINTNOI_i;
            Leffnoisq = Leffnoi * Leffnoi;
            T0 = 1.0e10 * Cox * Leffnoisq;
            N0 = 2.0 * nq * Cox * Vt * qs * Mnud1 * Mnud / P_Q;
            T1 = NOIAeff * lln((N0 + Nstar) / (Nl + Nstar));
            T2 = NOIB * (N0 - Nl);
            T3 = 0.5 * NOIC * (N0 * N0 - Nl * Nl);
            T4 = 1.0e10 * Leffnoisq * Weff * NF;
            Ssi = T0a / T0 * (T1 + T2 + T3) + T0b / T4 * DelClm * T0c / T0d;
            T5 = Weff * NF * Leffnoi * 1.0e10 * Nstar * Nstar;
            T0e = NOIAeff * P_Q * Vt;
            Swi = T0e / T5 * ids * ids;
            T6 = Swi + Ssi;
            if (T6 > 0.0) {
                FNPowerAt1Hz = (Ssi * Swi) / T6 / (1 + NOIA1 * pow((qs - qdeff), NOIAX));
            } else {
                FNPowerAt1Hz = 0.0;
            }
        } else {
            FNPowerAt1Hz = 0.0;
        }
        I_di_si_ = flicker_noise(sigvds * MULT_FN * FNPowerAt1Hz, EF, "1overf");
    }

    T0 = qia / Esatnoi / Leff;
    T1 = T0 * T0;
    T3 = RNOIA * (1.0 + TNOIA * Leff * T1);
    T4 = RNOIB * (1.0 + TNOIB * Leff * T1);
    T5 = RNOIK * (1.0 + TNOIK * Leff * T1);
    ctnoi = RNOIC * (1.0 + TNOIC * Leff * T1);
    betanoisq = 3.0 * T3 * T3;
    betanoisq = (betanoisq - 1.0) * exp(-Leff / LP) + 1.0;
    betaLowId = T5 * T5;
    thetanoisq = T4 * T4;
    cm_igid = 0.0;
    switch (TNOIMOD) {
    case 0:
        QSi = -NF * Weff * Leff * Cox * Vt * Qs;
        QDi = -NF * Weff * Leff * Cox * Vt * Qd;
        T0 = ueff * abs(QSi + QDi);
        T1 = T0 * Rdsi + Leff * Leff;
        Gtnoi = (T0 / T1) * NTNOI;
        sidn = Nt * Gtnoi;
        I_di_si_ = white_noise(MULT_I * sidn, "id");
        break;
    case 1:
        Vtn = 2.0 * nq * nVt;
        T0 = ueff * Dptwg * Moc * Cox * Vtn;
        T1 = 0.5 * (qs + qdeff);
        T3 = T1 + 0.5;
        T4 = T3 * T3;
        T5 = T4 * T3;
        T6 = (qs - qdeff);
        T7 = T6 * T6;
        T8 = T7 * T6;
        T9 = (6.0 * T1 + 0.5) * T7;
        Lvsat = Leff * Dptwg;
        T10 = Lvsat / Leff;
        T12 = 1.0 + (betaLowId * (Vdseff / Vdssat) / (TNOIK2 + qia));
        T12 = ((T12 - 1.0) * exp(-Leff / LP)) + 1.0;
        T12 = Smooth(T12, 0.0, 1.0e-1);
        mid = T0 * NF * Weff / Lvsat * (T1 * T12 + T7 * betanoisq / (12.0 * T3));
        mig = Lvsat * T10 * T10 * (T1 / T4 - T9 / (60.0 * T4 * T4) + T7 * T7 / (144.0 * T4 * T5)) * 15.0 / 4.0 * thetanoisq / (NF * Weff * 12.0 * T0);
        migid = T10 * (T6 / (12.0 * T3) - T8 / (144.0 * T5)) * ctnoi / 0.395;
        sqid = sqrt(Nt * mid);
        if (mig > 0.0) {
            sqig = sqrt(Nt / mig);
            if (sqid > 0.0) {
                cm_igid = migid * sqig / sqid;
            } else {
                cm_igid = 0.0;
            }
        } else {
            sqig = 0.0;
            cm_igid = 0.0;
        }
        I_N2_gnd_ = white_noise(cm_igid, "corl");
        I_NI_gnd_ = white_noise(sqig * sqig * (1.0 - cm_igid), "corl");
        I_NI_gnd_ = -sqig * V_N2_;
        // TODO I_NC_gnd_ = ddt(mig * Cox * Weff * NF * Leff * V_NC_);
        I_di_si_ = white_noise(MULT_I * sqid * sqid * (1.0 - cm_igid), "id");
        I_di_si_ = sqid * MULT_I * V_N2_;
        I_gi_si_ = MULT_Q * ddt(0.5 * ((1.0 + sigvds) * mig * Cox * Weff * NF * Leff * V_NC_));
        I_gi_di_ = MULT_Q * ddt(0.5 * ((1.0 - sigvds) * mig * Cox * Weff * NF * Leff * V_NC_));
        break;
    default:
    }

    I_N2_gnd_ = V_N2_;
    I_NR_gnd_ = V_NR_;

    // Gate current shot noise
    if (IGCMOD != 0) {
        I_gi_si_ = white_noise(MULT_I * 2.0 * P_Q * abs(igcs + igs), "igs");
        I_gi_di_ = white_noise(MULT_I * 2.0 * P_Q * abs(igcd + igd), "igd");
    }
    if (IGBMOD != 0) {
        I_gi_bi_ = white_noise(MULT_I * 2.0 * P_Q * abs(igb), "igb");
    }

    // C-V model
    vgfbCV = vgfb;
    invgamg2 = 0.0;
    if (CVMOD == 1) {
        VFBCV_i = VFBCV_i + DELVTO;
        vg = Vg * inv_Vt;
        vs = Vscv * inv_Vt;
        vfb = VFBCV_i * inv_Vt;
        vgfbCV = vg - vfb;
        phibCV = lln(NDEPCV_i / ni);
        // Normalized body factor
        gamCV = sqrt(2.0 * P_Q * epssi * NDEPCV_i * inv_Vt) / Cox;
        inv_gam = 1.0 / gamCV;
        gamg2 = (2.0 * P_Q * epssi * NGATE_i) / (Cox * Cox * Vt);
        invgamg2 = (NGATE_i > 0.0) ? (1.0 / gamg2) : 0.0;
        DPD = (NGATE_i > 0.0) ? (NDEPCV_i / NGATE_i) : 0.0;

        // psip: pinch-off voltage
        psip = PO_psip(vgfbCV, gamCV, DPD, phibCV);

        // Normalized inversion charge at source } of channel
        qs = BSIM_q(psip, phibCV, vs, gamCV, CVSLOPE);
        psipclamp = Smooth(psip, 1.0, 2.0);
        sqrtpsip = sqrt(psipclamp);

        // Source side surface potential
        psiavg = psip - 2.0 * qs;
        T0 = Smooth(psiavg, 1.0, 2.0);
        nq = 1.0 + gamCV / (sqrtpsip + sqrt(T0));

        // Drain saturation voltage
        T0 = Vt * (vgfbCV - psip - 2.0 * qs * (nq - 1.0));
        qbs = Smooth(T0, 0.0, 0.1);

        // Source side qi and qb for Vdsat (normalized to Cox)
        qis = 2.0 * nq * Vt * qs;
        Eeffs = EeffFactor * (qbs + eta_mu * qis);

        // Ref: BSIM4 mobility model
        T3 = (UA_a + UC_a * Vbsxcv) * pow(Eeffs, EU_t);
        T4 = 1.0 + T3;
        Dmobs = Smooth(T4, 1.0, 0.0015);
        LambdaC_by2 = (U0_a / Dmobs) * Vt / (VSATCV_t * Lact);
        qdsat = LambdaC_by2 * (qs * qs + qs) / (1.0 + LambdaC_by2 * (1.0 + qs));
        vdsatcv = psip - 2.0 * phibCV - (2.0 * qdsat + lln((qdsat * 2.0 * nq * inv_gam) * ((qdsat * 2.0 * nq * inv_gam) + (gamCV / (nq - 1.0)))));
        VdsatCV = vdsatcv * Vt;
        VdssatCV = Smooth(VdsatCV - Vscv, 0.0, 1.0e-3);
        if (A0CV == 0.0 && AGSCV == 0.0) {
            AbulkCV = ABULK;
        } else {
            T1 = Leff / (Leff + sqrt(XJ_i * Xdep));
            AbulkCV = 1.0 + (A0CV * T1 - AGSCV * T1 * qs * nVt) / (1.0 + KETACV * Vbsx);
            AbulkCV = Smooth(AbulkCV, 0.1, 0.0005);
        }
        VdssatCV = VdssatCV / AbulkCV;
        T7 = pow((Vds / VdssatCV) + 1e-6, 1.0 / DELTA_t);
        T8 = pow(1.0 + T7, -DELTA_t);
        Vdseff = Vdscv * T8;
        vdeff = (Vdseff + Vscv) * inv_Vt;
        qdeff = BSIM_q(psip, phibCV, vdeff, gamCV, CVSLOPE);

        // Reevaluation of nq to include qdeff needed for gummel symmetry
        psiavg = psip - qs - qdeff - 1.0;
        T0 = Smooth(psiavg, 1.0, 2.0);
        T2 = sqrt(T0);
        T3 = 1.0 + DPD + gamCV / (sqrtpsip + T2);
        T4 = 0.5 + DPD * T2 * inv_gam;
        T5 = sqrt(T4 * T4 + T3 * (qs + qdeff) * invgamg2);
        nq = T3 / (T4 + T5);

        // C-V expressions including velocity saturation and CLM
        // Velocity saturation for C-V
        T0 = Vt * (vgfbCV - psip - 2.0 * qs * (nq - 1.0));
        qbs = Smooth(T0, 0.0, 0.1);
        T1 = Vt * (vgfbCV - psip - 2.0 * qdeff * (nq - 1.0));
        qbd = Smooth(T1, 0.0, 0.1);
        qb = 0.5 * (qbs + qbd);
        qia = nq * Vt * (qs + qdeff);
        Eeffm = EeffFactor * (qb + eta_mu * qia);
        psip = PO_psip((vgfbCV + DELVFBACC * inv_Vt), gamCV, DPD, phibCV);
        T3 = (UA_a + UC_a * Vbsxcv) * pow(Eeffm, EU_t);
        T4 = 1.0 + T3;
        Dmob = Smooth(T4, 1.0, 0.0015);
        LambdaC = 2.0 * (U0_a / Dmob) * Vt / (VSATCV_t * Lact);
        dps = qs - qdeff;
        T1 = 2.0 * (LambdaC * dps) * (LambdaC * dps);
        zsat = sqrt(1.0 + T1);
        Dvsat = 0.5 * (1.0 + zsat);
        // CLM for C-V
        Esat = 2.0 * VSATCV_t / (U0_a / Dmob);
        EsatL = Esat * Lact;
        Vasat = VdssatCV + EsatL;
        diffVds = Vdscv - Vdseff;
    }
    if (PCLMCV_i != 0.0) {
        MdL = 1.0 + PCLMCV_i * lln(1.0 + diffVds / PCLMCV_i / Vasat);
    } else {
        MdL = 1.0;
    }
    MdL_2 = MdL * MdL;
    inv_MdL = 1.0 / MdL;
    inv_MdL_2 = 1.0 / MdL_2;
    MdL_less_1 = MdL - 1.0;
    vgpqm = vgfbCV - psip;
    DQSD = (qs - qdeff);
    DQSD2 = (qs - qdeff) * (qs - qdeff);
    sis = vgpqm + 2.0 * qs;
    sid = vgpqm + 2.0 * qdeff;
    T1 = Smooth(sis, 0.0, 0.5);
    T2 = Smooth(sid, 0.0, 0.5);
    Temps = sqrt(0.25 + T1 * invgamg2);
    Tempd = sqrt(0.25 + T2 * invgamg2);
    T1 = sis / (1.0 + 2.0 * Temps);
    T2 = sid / (1.0 + 2.0 * Tempd);
    T3 = Temps + Tempd;
    T4 = ONE_THIRD * (DQSD2 / (T3 * T3 * T3));
    T5 = (AbulkCV * Dvsat * inv_MdL) / (1.0 + qs + qdeff);
    T6 = 0.8 * (T3 * T3 + Temps * Tempd) * T5;
    T7 = T6 + (2.0 * invgamg2);
    T8 = ONE_THIRD * DQSD2 * T5;
    dqgeff = sid * (2.0 * Tempd - 1.0) / (2.0 * Tempd + 1.0);
    qbeff = vgpqm - 2.0 * (nq - 1.0) * qdeff + dqgeff;
    Qb = inv_MdL * (T1 + T2 + (T4 * T7 - nq * (qs + qdeff + T8))) + MdL_less_1 * qbeff;
    T9 = qs + qdeff;
    T10 = DQSD2 * T5 * T5;
    Qi = nq * inv_MdL * (T9 + ONE_THIRD * DQSD2 * T5) + 2.0 * nq * MdL_less_1 * qdeff;
    Qd1 = nq * inv_MdL_2 * (0.5 * T9 - (DQSD / 6.0) * (1.0 - DQSD * T5 - 0.2 * T10));
    Qd2 = nq * (MdL - inv_MdL) * qdeff;
    Qd = Qd1 + Qd2;
    Qs = Qi - Qd;

    // Quantum mechanical effects
    qbaCV = Smooth(Vt * Qb, 0.0, SPQBACV);
    qiaCV = Vt * (Qs + Qd);
    T0 = (qiaCV + ETAQM * qbaCV) / QM0;
    T1 = 1.0 + pow(T0, 0.7 * BDOS);
    XDCinv = ADOS * 1.9e-9 / T1;
    Coxeffinv = 3.9 * P_EPS0 / (BSIMBULKTOXP * 3.9 / EPSROX + XDCinv / epsratio);
    QBi = -NF * Wact * Lact * (P_EPS0 * EPSROX / BSIMBULKTOXP) * Vt * Qb;
    WLCOXVtinv = NF * Wact * Lact * Coxeffinv * Vt;
    QSi = -WLCOXVtinv * Qs;
    QDi = -WLCOXVtinv * Qd;
    QGi = -(QBi + QSi + QDi);

    // Outer fringing capacitances
    if (!param_given(CF)) {
        CF_i = 2.0 * EPSROX * P_EPS0 / M_PI * lln(CFRCOEFF * (1.0 + 0.4e-6 / TOXE));
    }
    Cgsof = CGSO + CF_i;
    Cgdof = CGDO + CF_i;

    // Overlap capacitances
    if (COVMOD == 0) {
        Qovs = -Wact * NF * Cgsof * Vgs_ov_noswap;
        Qovd = -Wact * NF * Cgdof * Vgd_ov_noswapcv;
    } else {
        T0 = sqrt((Vgs_ov_noswap - Vfbsdr + DELTA_1) * (Vgs_ov_noswap - Vfbsdr + DELTA_1) + 4.0 * DELTA_1);
        Vgsov = 0.5 * (Vgs_ov_noswap - Vfbsdr + DELTA_1 - T0);
        T6 = Vgsov / pow(1.0 + pow((-Vgsov / CKAPPAS1), CKAPPAS2), 1.0 / CKAPPAS2);
        T1 = sqrt(1.0 - 4.0 * T6 / CKAPPAS_i);
        Qovs = -Wact * NF * (Cgsof * Vgs_ov_noswap + CGSL_i * (Vgs_ov_noswap - Vfbsdr - Vgsov - 0.5 * CKAPPAS_i * (-1.0 + T1)));
        T0 = sqrt((Vgd_ov_noswapcv - Vfbsdr + DELTA_1) * (Vgd_ov_noswapcv - Vfbsdr + DELTA_1) + 4.0 * DELTA_1);
        Vgdov = 0.5 * (Vgd_ov_noswapcv - Vfbsdr + DELTA_1 - T0);
        T6 = Vgdov / pow(1.0 + pow((-Vgdov / CKAPPAD1), CKAPPAD2), 1.0 / CKAPPAD2);
        T2 = sqrt(1.0 - 4.0 * T6 / CKAPPAD_i);
        Qovd = -Wact * NF * (Cgdof * Vgd_ov_noswapcv + CGDL_i * (Vgd_ov_noswapcv - Vfbsdr - Vgdov - 0.5 * CKAPPAD_i * (-1.0 + T2)));
    }
    Qovb = -devsign * NF * Lact * CGBO * V_gm_bi_;
    Qovg = -(Qovs + Qovd + Qovb);

    // Edge FET model
    if (EDGEFET == 1) {
        phib_edge = lln(NDEPEDGE_i / ni);
        Phist = fmax(0.4 + Vt * phib_edge + PHIN_i, 0.4);
        T1DEP = sqrt(2.0 * epssi / (P_Q * NDEPEDGE_i));
        NFACTOREDGE_t = NFACTOREDGE_i * hypsmooth((1.0 + TNFACTOREDGE_i * (TRatio - 1.0)), 1e-3);
        ETA0EDGE_t = ETA0EDGE_i * (1.0 + TETA0EDGE_i * (TRatio - 1.0));
        PhistVbs = Smooth(Phist - Vbsx, 0.05, 0.1);
        sqrtPhistVbs = sqrt(PhistVbs);
        Xdep = T1DEP * sqrtPhistVbs;
        Cdep = epssi / Xdep;
        cdsc = CITEDGE_i + NFACTOREDGE_t + CDSCDEDGE_i * Vdsx - CDSCBEDGE_i * Vbsx;
        T1 = 1.0 + cdsc / Cox;
        n = Smooth(T1, 1.0, 0.05);
        nVt = n * Vt;
        inv_nVt = 1.0 / nVt;
        vg = Vg * inv_nVt;
        vs = Vs * inv_nVt;
        vfb = VFB_i * inv_nVt;
        dvth_dibl = -(ETA0EDGE_t + ETABEDGE_i * Vbsx) * Vdsx;
        dvth_temp = (KT1EDGE_i + KT1LEDGE_i / Leff + KT2EDGE_i * Vbsx) * (pow(TRatio, KT1EXPEDGE_i) - 1.0);
        litl_edge = litl * (1.0 + DVT2EDGE * Vbsx);
        if (litl_edge > 0) {
            T0 = DVT1EDGE * Leff / litl_edge;
            if (T0 < 40.0) {
                theta_sce_edge = 0.5 * DVT0EDGE / (cosh(T0) - 1.0);
            } else {
                theta_sce_edge = DVT0EDGE * lexp(-T0);
            }
        } else {
            theta_sce_edge = 0.0;
        }
        dvth_sce = theta_sce_edge * (Vbi_edge - Phist);
        Vth_shift = dvth_dibl - dvth_temp + dvth_sce + DVTEDGE + vth0_stress_EDGE - (K2EDGE_i + k2_well_edge) * Vbsx + vth0_well_edge;
        vgfb = vg - vfb - Vth_shift * inv_nVt;
        // Normalized body factor
        DGAMMAEDGE_i = DGAMMAEDGE * (1.0 + DGAMMAEDGEL * pow(Leff, -DGAMMAEDGELEXP));
        gam_edge = sqrt(2.0 * P_Q * epssi * NDEPEDGE_i * inv_nVt) / Cox;
        gam_edge = gam_edge * (1.0 + DGAMMAEDGE_i);

        // psip: pinch-off voltage
        phib_n_edge = phib_edge / n;
        psip = PO_psip(vgfb, gam_edge, 0.0, phib_n_edge);
        qs_edge = BSIM_q(psip, phib_n_edge, vs, gam_edge, 1.0);

        // Approximate pinch-off voltage
        vdsatedge = 2.0 * nVt * qs_edge + 2.0 * nVt;
        Vdsatedge = vdsatedge;
        Vdsatedge = Vdsatedge + Vs;

        // Vdssat clamped to avoid negative values during transient simulation
        Vdssate = Smooth(Vdsatedge - Vs, 0.0, 1.0e-3);
        T7 = pow(Vds / Vdssate, 1.0 / DELTA_t);
        T8 = pow(1.0 + T7, -DELTA_t);
        Vdseff = Vds * T8;
        vdeff = (Vdseff + Vs) * inv_nVt;
        qdeff_edge = BSIM_q(psip, phib_n_edge, vdeff, gam_edge, 1.0);

        // Nq calculation for Edge FET
        psipclamp = Smooth(psip, 1.0, 2.0);
        sqrtpsip = sqrt(psipclamp);
        psiavg = psip - qs_edge - qdeff_edge - 1.0;
        T0 = Smooth(psiavg, 1.0, 2.0);
        T2 = sqrt(T0);
        nq_edge = 1.0 + gam_edge / (sqrtpsip + T2);
        ids_edge = 2.0 * NF * nq_edge * ueff * WEDGE / Leff * Cox * nVt * nVt * ((qs_edge - qdeff_edge) * (1.0 + qs_edge + qdeff_edge)) * Moc;
        ids = ids_edge + ids;

        // Flickernoise calculation for Edge FET
        noia_edge = NOIA * NEDGE;
        noib_edge = NOIB * NEDGE;
        noic_edge = NOIC * NEDGE;
        Leffnoi_edge = Leff - 2.0 * LINTNOI_i;
        Leffnoisq_edge = Leffnoi_edge * Leffnoi_edge;
        Nstar = Vt / P_Q * (Cox + Cdep + CITEDGE_i);
        Nl = 2.0 * nq_edge * Cox * Vt * qdeff_edge / P_Q;
        T0a = P_Q * P_Q * P_Q * Vt * abs(ids_edge) * ueff;
        T0b = P_Q * Vt * ids_edge * ids_edge;
        T0c = noia_edge + noib_edge * Nl + noic_edge * Nl * Nl;
        T0d = (Nl + Nstar) * (Nl + Nstar);
        T0e = noia_edge * P_Q * Vt;
        N0 = 2.0 * nq_edge * Cox * Vt * qs_edge / P_Q;
        T1 = noia_edge * lln((N0 + Nstar) / (Nl + Nstar));
        T2 = noib_edge * (N0 - Nl);
        T3 = 0.5 * noic_edge * (N0 * N0 - Nl * Nl);
        T4 = 1.0e10 * Leffnoisq_edge * WEDGE * NF;
        Ssi = T0a / T0 * (T1 + T2 + T3) + T0b / T4 * DelClm * T0c / T0d;
        T5 = WEDGE * NF * Leffnoi_edge * 1.0e10 * Nstar * Nstar;
        Swi = T0e / T5 * ids_edge * ids_edge;
        T6 = Swi + Ssi;
        if (T6 > 0.0) {
            T7 = (Ssi * Swi) / T6;
            T8 = 1.0 + NOIA1_EDGE * pow((qs_edge - qdeff_edge), NOIAX_EDGE);
            FNPowerAtedge = T7 / T8;
        } else {
            FNPowerAtedge = 0.0;
        }
        I_di_si_ = flicker_noise(sigvds * MULT_FN * FNPowerAtedge, EF, "1overf_edgefet");
    }
    // End of Edge FET parasitic device drain current model

    // Charge expressions including fringing and overlap capacitances
    QB = devsign * MULT_Q * (QBi + Qovb + Qbsj + Qbdj + Qbdj_ext);
    if (sigvds > 0) {
        QSI = devsign * MULT_Q * QSi;
        QDI = devsign * MULT_Q * QDi;
        QS = devsign * MULT_Q * (QSi + Qovs - Qbsj);
        QD = devsign * MULT_Q * (QDi + Qovd - Qbdj - Qbdj_ext);
    } else {
        QSI = devsign * MULT_Q * QDi;
        QDI = devsign * MULT_Q * QSi;
        QS = devsign * MULT_Q * (QDi + Qovs - Qbsj);
        QD = devsign * MULT_Q * (QSi + Qovd - Qbdj - Qbdj_ext);
    }
    QG = devsign * MULT_Q * (QGi + Qovg);

    if (HVMOD == 1 && HVCAP == 1) {
        Qovb = Qovb + QIOV;
        Qovd = Qovd + QBOV;
        if (HVCAPS == 1) {
            Qovb = Qovb + QIOVS;
            Qovs = Qovs + QBOVS;
        }
    }

    // Output
    // Intrinsic charges
    QBI = devsign * MULT_Q * QBi;
    QGI = devsign * MULT_Q * QGi;

    // QSI and QDI are defined above
    // Intrinsic capacitances
    CGSI = -ddx(QGI, V_si_);
    CGDI = -ddx(QGI, V_di_);
    CGBI = -ddx(QGI, V_bi_);
    CGGI = ddx(QGI, V_gi_);
    CSSI = ddx(QSI, V_si_);
    CSDI = -ddx(QSI, V_di_);
    CSBI = -ddx(QSI, V_bi_);
    CSGI = -ddx(QSI, V_gi_);
    CDSI = -ddx(QDI, V_si_);
    CDDI = ddx(QDI, V_di_);
    CDBI = -ddx(QDI, V_bi_);
    CDGI = -ddx(QDI, V_gi_);
    CBSI = -ddx(QBI, V_si_);
    CBDI = -ddx(QBI, V_di_);
    CBBI = ddx(QBI, V_bi_);
    CBGI = -ddx(QBI, V_gi_);

    // Total capacitances
    CGS = -ddx(QG, V_si_);
    CGD = -ddx(QG, V_di_);
    CGB = -ddx(QG, V_bi_);
    CGG = CGGI + ddx(devsign * MULT_Q * Qovg, V_gm_);
    CSS = ddx(QS, V_si_);
    CSD = -ddx(QS, V_di_);
    CSB = CSBI - ddx((QS - QSI), V_sbulk_);
    CSG = CSGI - ddx((QS - QSI), V_gm_);
    CDS = -ddx(QD, V_si_);
    CDD = ddx(QD, V_di_);
    CDB = CDBI - ddx((QD - QDI), V_dbulk_);
    CDG = CDGI - ddx((QD - QDI), V_gm_);
    CBS = -ddx(QB, V_si_);
    CBD = -ddx(QB, V_di_);
    CBB = CBBI + ddx(QB, V_sbulk_) + ddx(QB, V_dbulk_) + ddx((devsign * MULT_Q * Qovb), V_bi_);
    CBG = -ddx(QB, V_gi_) - ddx((devsign * MULT_Q * Qovb), V_gm_);

    // Total extrinsic capacitance
    CGSEXT = -devsign * ddx(MULT_Q * Qovg, V_si_);
    // Gate-to-source overlap + outer fringing
    CGDEXT = -devsign * ddx(MULT_Q * Qovg, V_di_);
    // Gate-to-drain overlap + outer fringing
    CGBOV = -devsign * ddx(MULT_Q * Qovg, V_bi_); // Gate-to-body overlap

    // Total S/D junction capacitances
    CAPBS = -devsign * ddx(MULT_Q * Qbsj, V_si_);
    CAPBD = -devsign * (ddx(MULT_Q * Qbdj, V_di_) + ddx(MULT_Q * Qbdj_ext, V_ddbulk_));

    // W & L
    WEFF = Weff; // Effective width for I-V
    LEFF = Leff; // Effective length for I-V
    WEFFCV = Wact; // Effective width for C-V
    LEFFCV = Lact; // Effective length for C-V
    IBS = -devsign * MULT_I * Ibs; // Source junction current
    IBD = -devsign * MULT_I * (Ibd + Ibd_ext); // Drain junction current
    // Currents and derivatives
    if (sigvds > 0) {
        IDS = devsign * MULT_I * ids; // Intrinsic drain-to-source current
        IDEFF = IDS - (IGD + IGCD) + ISUB + IGIDL + IBD; // Total drain current
        ISEFF = -IDS - (IGS + IGCS) + IGISL + IBS; // Total source current
    } else {
        IDS = -devsign * MULT_I * ids; // Intrinsic drain-to-source current
        IDEFF = IDS - (IGD + IGCD) + IGIDL + IBD; // Total drain current
        ISEFF = -IDS - (IGS + IGCS) + ISUB + IGISL + IBS; // Total source current
    }
    IGEFF = IGB + IGS + IGCS + IGD + IGCD; // Total gate tunneling current
    VDS = V_di_si_; // Drain-to-source voltage
    VGS = V_gi_si_;
    VBS = -V_si_bi_; // Source-to-body voltage
    VDSAT = Vdssat; // Drain-to-source saturation voltage
    GM = ddx(IDS, V_gi_); // Transconductance
    GMBS = ddx(IDS, V_bi_); // Body transconductance
    if (sigvds > 0) {
        GDS = ddx(IDS, V_di_); // Output conductance
    } else {
        GDS = ddx(-IDS, V_si_);
    }

    // Loading variables
    I_gi_bi_ = ddt(QGI);
    I_si_bi_ = ddt(QSI);
    I_di_bi_ = ddt(QDI);
    I_gm_si_ = MULT_Q * ddt(-devsign * Qovs);
    I_gm_di_ = MULT_Q * ddt(-devsign * Qovd);
    I_gm_bi_ = MULT_Q * ddt(-devsign * Qovb);

    // Drain-to-source current
    I_di_si_ = devsign * MULT_I * sigvds * ids;

    if (IGBMOD != 0) {
        I_gi_bi_ = IGB;
    }
    if (IGCMOD != 0) {
        I_gi_si_ = (IGS + IGCS);
        I_gi_di_ = (IGD + IGCD);
    }
    if (sigvds > 0) {
        I_di_bi_ = ISUB + IGIDL;
        I_di1_bi_ = MULT_I * devsign * IsubDR;
        I_si_bi_ = IGISL;
    } else {
        I_di_bi_ = IGIDL;
        I_si_bi_ = ISUB + IGISL;
    }

    // External S/D resistances
    if (RDSMOD != 2 && RDrainGeo > 0) {
        gdpr = 1.0 / Rdrain; // Note: gdpr considers all fingers
        I_d_di1_ = MULT_I * V_d_di1_ * gdpr;
        I_d_di1_ = white_noise(MULT_I * Nt * gdpr, "rd");
        if (RDSMOD == 1 && HVMOD == 1 && RDLCW > 0) {
            gdrift_d = 1.0 / rdrift_d;
            I_di1_di_ = MULT_I * V_di1_di_ * gdrift_d;
            I_di1_di_ = white_noise(MULT_I * Nt * gdrift_d, "rdrift_d");
            I_di1_di_ = flicker_noise(MULT_FN * KFND * W * pow((ids / W), AFND), BFND, "flicker");
        } else {
            V_di_di1_ = 0.0;
        }
    } else {
        V_d_di1_ = 0.0;
        V_di1_di_ = 0.0;
    }

    if (RDSMOD != 2 && RSourceGeo > 0) {
        gspr = 1.0 / Rsource; // Note: gspr considers all fingers
        I_s_si1_ = MULT_I * V_s_si1_ * gspr;
        I_s_si1_ = white_noise(MULT_I * Nt * gspr, "rs");
        if (RDSMOD == 1 && HVMOD == 1 && RSLCW > 0) {
            gdrift_s = 1.0 / rdrift_s;
            I_si1_si_ = MULT_I * V_si1_si_ * gdrift_s;
            I_si1_si_ = white_noise(MULT_I * Nt * gdrift_s, "rdrift_s");
            I_si1_si_ = flicker_noise(MULT_FN * KFNS * W * pow((ids / W), AFNS), BFNS, "flicker");
        } else {
            V_si_si1_ = 0.0;
        }
    } else {
        V_s_si1_ = 0.0;
        V_si1_si_ = 0.0;
    }

    if (RGATEMOD == 0) {
        V_g_gm_ = 0.0;
    } else {
        // TODO : rgate
        double Ggate, Gnoise;
        if (RGATEMOD == 2) {
            Ggate = Gcrg;
            Gnoise = Gcrg * Gcrg / Grgeltd;
        } else {
            Ggate = Grgeltd;
            Gnoise = Grgeltd;
        }
        I_g_gm_ = MULT_I * V_g_gm_ * Ggate;
        I_g_gm_ = white_noise(MULT_I * Nt * Gnoise, "rg");
    }

    if (RGATEMOD == 3) {
        I_gm_gi_ = V_gm_gi_ * MULT_I * Gcrg;
    } else {
        V_gm_gi_ = 0.0;
    }

    if ((SHMOD != 0) && (RTH0 > 0.0)) {
        Pdiss = devsign * sigvds * ids * V_di_si_;
        if (RDSMOD != 2 && RDrainGeo > 0) {
            if (RDSMOD == 1 && HVMOD == 1 && RDLCW > 0) {
                Pdiss = Pdiss + V_d_di1_ * V_d_di1_ * gdpr + V_di1_di_ * V_di1_di_ * gdrift_d;
            } else {
                Pdiss = Pdiss + V_d_di1_ * V_d_di1_ * gdpr;
            }
        }
        if (RDSMOD != 2 && RSourceGeo > 0) {
            if (RDSMOD == 1 && HVMOD == 1 && RSLCW > 0) {
                Pdiss = Pdiss + V_s_si1_ * V_s_si1_ * gspr + V_si1_si_ * V_si1_si_ * gdrift_s;
            } else {
                Pdiss = Pdiss + V_s_si1_ * V_s_si1_ * gspr;
            }
        }
        // TODO Pwr(t) = delTemp1 * gth + ddt(delTemp1 * cth) - Pdiss;
    } else {
        // TODO Temp(t) = 0.0;
    }

    if (RBODYMOD != 0) {
        I_bi_sbulk_ = MULT_I * V_bi_sbulk_ * Grbps;
        I_b_sbulk_ = MULT_I * V_b_sbulk_ * Grbsb;
        I_b_bi_ = MULT_I * V_b_bi_ * Grbpb;
        I_b_dbulk_ = MULT_I * V_b_dbulk_ * Grbdb;
        I_bi_dbulk_ = MULT_I * V_bi_dbulk_ * Grbpd;
        I_sbulk_bi_ = white_noise(Nt * MULT_I * Grbps, "rbps");
        I_sbulk_b_ = white_noise(Nt * MULT_I * Grbsb, "rbsb");
        I_b_bi_ = white_noise(Nt * MULT_I * Grbpb, "rbpb");
        I_dbulk_bi_ = white_noise(Nt * MULT_I * Grbpd, "rbpd");
        I_dbulk_b_ = white_noise(Nt * MULT_I * Grbdb, "rbdb");
    } else {
        V_b_sbulk_ = 0.0;
        V_b_bi_ = 0.0;
        V_b_dbulk_ = 0.0;
    }

    // Diode currents and capacitances
    if (RBODYMOD != 0) {
        I_sbulk_si_ = devsign * MULT_I * Ibs + V_sbulk_si_ * MULT_I * gmin;
        I_sbulk_si_ = devsign * ddt(MULT_Q * Qbsj);
        if (RBODYHVMOD == 0) {
            I_dbulk_di_ = devsign * MULT_I * Ibd + V_dbulk_di_ * MULT_I * gmin;
            I_dbulk_di_ = devsign * ddt(MULT_Q * Qbdj);
        }
    } else {
        I_bi_si_ = devsign * MULT_I * Ibs + V_bi_si_ * MULT_I * gmin;
        I_bi_di_ = devsign * MULT_I * Ibd + V_bi_di_ * MULT_I * gmin;
        I_bi_si_ = devsign * ddt(MULT_Q * Qbsj);
        I_bi_di_ = devsign * ddt(MULT_Q * Qbdj);
    }
    if (RBODYMOD != 0 && RBODYHVMOD == 1) {
        I_ddbulk_d_ = V_ddbulk_d_ * MULT_I * Grdb;
        I_ddbulk_d_ = white_noise(Nt * MULT_I * Grdb, "rdb");
    } else {
        V_d_ddbulk_ = 0.0;
    }

    // Diode currents and capacitances HV
    if (RBODYMOD != 0 && RBODYHVMOD == 1) {
        I_dbulk_di_ = devsign * MULT_I * Ibd + (1.0 - XPART) * MULT_I * V_dbulk_di_ * gmin;
        I_dbulk_ddbulk_ = devsign * MULT_I * Ibd_ext + XPART * MULT_I * V_dbulk_ddbulk_ * gmin;
        I_dbulk_di_ = devsign * ddt(MULT_Q * Qbdj);
        I_dbulk_ddbulk_ = devsign * ddt(MULT_Q * Qbdj_ext);
    }

    // Variable initialization to prevent hidden states
    CDSCDR_i = 0.0;
    L_WLN1 = 0.0;
    PTWGR_i = 0.0;
    UAR_i = 0.0;
    UCSR_i = 0.0;
    UD_a = 0.0;
    W_WWN1 = 0.0;
    Inv_sa = 0.0;
    eta_stress = 0.0;
    local_sca = 0.0;
    M0_i = 0.0;
    M0_t = 0.0;
    ETA0EDGE_i = 0.0;
    KT2EDGE_i = 0.0;
    K2EDGE_i = 0.0;
    Mnud1 = 0.0;
    C0SI_i = 0.0;
    C0SISAT1_i = 0.0;
    IsubDR = 0.0;
    gmin = simparam("gmin", 0);
    ETA0R_i = 0.0;
    PCLMR_i = 0.0;
    PTWGR_t = 0.0;
    UAR_t = 0.0;
    UCSR_t = 0.0;
    VSATR_i = 0.0;
    Inv_sb = 0.0;
    FNPowerAtedge = 0.0;
    local_scb = 0.0;
    K01_i = 0.0;
    CITEDGE_i = 0.0;
    ETABEDGE_i = 0.0;
    KT1EXPEDGE_i = 0.0;
    KVTH0EDGE_i = 0.0;
    C0_i = 0.0;
    C0SI1_i = 0.0;
    C0SISAT_t = 0.0;
    rdstemphv = 1.0;
    ETA0R_t = 0.0;
    PDIBLCR_i = 0.0;
    U0R_i = 0.0;
    UCR_i = 0.0;
    UDR_i = 0.0;
    VSATR_t = 0.0;
    vth0_stress_EDGE = 0.0;
    eta_stress_EDGE = 0.0;
    local_scc = 0.0;
    M01_i = 0.0;
    CDSCDEDGE_i = 0.0;
    KT1EDGE_i = 0.0;
    TNFACTOREDGE_i = 0.0;
    STK2EDGE_i = 0.0;
    C01_i = 0.0;
    C0SI_t = 0.0;
    rdrift_d = 0.0;
    VDRIFT_t = 1.0;
    L_LLN1 = 0.0;
    PSATR_i = 0.0;
    U0R_t = 0.0;
    UCR_t = 0.0;
    UDR_t = 0.0;
    W_LWN1 = 0.0;
    k2_stress_EDGE = 0.0;
    K0_i = 0.0;
    K0_t = 0.0;
    CDSCBEDGE_i = 0.0;
    KT1LEDGE_i = 0.0;
    TETA0EDGE_i = 0.0;
    STETA0EDGE_i = 0.0;
    C0_t = 0.0;
    C0SISAT_i = 0.0;
    rdrift_s = 0.0;
    K2EDGEWE_i = 0.0;
    KVTH0EDGEWE_i = 0.0;
    temp_ADeff = 0.0;
    temp_ASeff = 0.0;
    temp_PDeff = 0.0;
    temp_PSeff = 0.0;
    AbulkIV = 1.0;
    AbulkCV = 1.0;
    gdpr = 0.0;
    gspr = 0.0;
    gdrift_d = 0.0;
    gdrift_s = 0.0;
    Vd1 = 0.0;
    Vs1 = 0.0;
    idrift_sat_d = 0.0;
    ln_T1_T2 = 0.0;
    Iii = 0.0;
    Vdseffii = 0.0;
    BETA0R_t = 0.0;
    ALPHA0R_i = 0.0;
    BETA0R_i = 0.0;
    Vb_cm = 0.0;

    // Bias-independent calculations
    if (TYPE == NTYPE) {
        devsign = 1;
    } else {
        devsign = -1;
    }

    // Constants
    epssi = EPSRSUB * P_EPS0;
    epsox = EPSROX * P_EPS0;
    Cox = EPSROX * P_EPS0 / TOXE;
    epsratio = EPSRSUB / EPSROX;

    // Physical oxide thickness
    if (!param_given(TOXP)) {
        BSIMBULKTOXP = (TOXE * EPSROX / 3.9) - DTOX;
    } else {
        BSIMBULKTOXP = TOXP;
    }
    L_mult = L * LMLT;
    W_mult = W * WMLT;
    Lnew = L_mult + XL;
    if (Lnew <= 0.0) {
        // error("Fatal: Ldrawn * LMLT + XL = %e for %M is non - positive ", Lnew);
    }
    W_by_NF = W_mult / NF;
    Wnew = W_by_NF + XW;
    if (Wnew <= 0.0) {
        // error("Fatal: W / NF * WMLT + XW = %e for %M is non - positive ", Wnew);
    }

    // Leff and Weff for I-V
    L_LLN = pow(Lnew, -LLN);
    W_LWN = pow(Wnew, -LWN);
    LW_LLN_LWN = L_LLN * W_LWN;
    dLIV = LINT + LL * L_LLN + LW * W_LWN + LWL * LW_LLN_LWN;
    L_WLN = pow(Lnew, -WLN);
    W_WWN = pow(Wnew, -WWN);
    LW_WLN_WWN = L_WLN * W_WWN;
    dWIV = WINT + WL * L_WLN + WW * W_WWN + WWL * LW_WLN_WWN;
    Leff = Lnew - 2.0 * dLIV;
    if (Leff <= 0.0) {
        // error("Fatal: Effective channel length = %e for  %M is non - positive ", Leff);
    } else if (Leff <= 1.0e-9) {
        // strobe("Warning: Effective channel length = %e for %M is <= 1.0e-9. Recommended Leff >= 1e-8 ", Leff);
    }
    Weff = Wnew - 2.0 * dWIV;
    if (Weff <= 0.0) {
        // error("Fatal: Effective channel Width = %e for %M is non - positive ", Weff);
    } else if (Weff <= 1.0e-9) {
        // strobe("Warning: Effective channel width = %e for %M is <= 1.0e-9. Recommended Weff >= 1e-8 ", Weff);
    }

    // Leff and Weff for C-V
    dLCV = DLC + LLC * L_LLN + LWC * W_LWN + LWLC * LW_LLN_LWN;
    dWCV = DWC + WLC * L_WLN + WWC * W_WWN + WWLC * LW_WLN_WWN;
    Lact = Lnew - 2.0 * dLCV;
    if (Lact <= 0.0) {
        // error("Fatal: Effective channel length for C-V = %e for %M is non - positive ", Lact);
    } else if (Lact <= 1.0e-9) {
        // strobe("Warning: Effective channel length for C-V = %e for %M is <= 1.0e-9. Recommended Lact >= 1e-8 ", Lact);
    }
    Wact = Wnew - 2.0 * dWCV;
    if (Wact <= 0.0) {
        // error("Fatal: Effective channel width for C-V = %e for %M is non - positive ", Wact);
    } else if (Wact <= 1.0e-9) {
        // strobe("Warning: Effective channel width for C-V = %e for %M is <= 1.0e-9. Recommended Wact >= 1e-8 ", Wact);
    }

    // Weffcj for diode, GIDL etc.
    dWJ = DWJ + WLC / pow(Lnew, WLN) + WWC / pow(Wnew, WWN) + WWLC / pow(Lnew, WLN) / pow(Wnew, WWN);
    Weffcj = Wnew - 2.0 * dWJ;
    if (Weffcj <= 0.0) {
        // error("Fatal: Effective channel width for S/D junctions = %e for % M is non - positive ", Weffcj);
    }
    Inv_L = 1.0e-6 / Leff;
    Inv_W = 1.0e-6 / Weff;
    Inv_Lact = 1.0e-6 / Lact;
    Inv_Wact = 1.0e-6 / Wact;
    Inv_Llong = 1.0e-6 / LLONG;
    Inv_Wwide = 1.0e-6 / WWIDE;
    Inv_WL = Inv_L * Inv_W;

    // Effective length and width for binning
    L_LLN1 = L_LLN;
    L_WLN1 = L_WLN;
    if (DLBIN != 0.0) {
        if (DLBIN <= -Lnew) {
            // error("Fatal: DLBIN for %M = %e is <= -Ldrawn * LMLT", DLBIN);
        } else {
            L_LLN1 = pow(Lnew + DLBIN, -LLN);
            L_WLN1 = pow(Lnew + DLBIN, -WLN);
        }
    }
    W_LWN1 = W_LWN;
    W_WWN1 = W_WWN;
    if (DWBIN != 0.0) {
        if (DWBIN <= -Wnew) {
            // error("Fatal: DWBIN for %M = %e is <= -Wdrawn * WMLT", DWBIN);
        } else {
            W_LWN1 = pow(Wnew + DWBIN, -LWN);
            W_WWN1 = pow(Wnew + DWBIN, -WWN);
        }
    }
    LW_LLN_LWN1 = L_LLN1 * W_LWN1;
    dLB = LINT + LL * L_LLN1 + LW * W_LWN1 + LWL * LW_LLN_LWN1;
    LW_WLN_WWN1 = L_WLN1 * W_WWN1;
    dWB = WINT + WL * L_WLN1 + WW * W_WWN1 + WWL * LW_WLN_WWN1;
    Leff1 = Lnew - 2.0 * dLB + DLBIN;
    if (Leff1 <= 0.0) {
        // error("Fatal: Effective channel length for binning = %e for % M is non - positive ", Leff1);
    }
    Weff1 = Wnew - 2.0 * dWB + DWBIN;
    if (Weff1 <= 0.0) {
        // error("Fatal: Effective channel width for binning = %e for % M is non - positive ", Weff1);
    }
    if (BINUNIT == 1) {
        BIN_L = 1.0e-6 / Leff1;
        BIN_W = 1.0e-6 / Weff1;
    } else {
        BIN_L = 1.0 / Leff1;
        BIN_W = 1.0 / Weff1;
    }
    BIN_WL = BIN_L * BIN_W;
    VFB_i = VFB + BIN_L * LVFB + BIN_W * WVFB + BIN_WL * PVFB;
    VFBCV_i = VFBCV + BIN_L * LVFBCV + BIN_W * WVFBCV + BIN_WL * PVFBCV;
    NSD_i = NSD + BIN_L * LNSD + BIN_W * WNSD + BIN_WL * PNSD;
    NDEP_i = NDEP + BIN_L * LNDEP + BIN_W * WNDEP + BIN_WL * PNDEP;
    NDEPCV_i = NDEPCV + BIN_L * LNDEPCV + BIN_W * WNDEPCV + BIN_WL * PNDEPCV;
    NGATE_i = NGATE + BIN_L * LNGATE + BIN_W * WNGATE + BIN_WL * PNGATE;
    CIT_i = CIT + BIN_L * LCIT + BIN_W * WCIT + BIN_WL * PCIT;
    NFACTOR_i = NFACTOR + BIN_L * LNFACTOR + BIN_W * WNFACTOR + BIN_WL * PNFACTOR;
    CDSCD_i = CDSCD + BIN_L * LCDSCD + BIN_W * WCDSCD + BIN_WL * PCDSCD;
    CDSCB_i = CDSCB + BIN_L * LCDSCB + BIN_W * WCDSCB + BIN_WL * PCDSCB;
    DVTP0_i = DVTP0 + BIN_L * LDVTP0 + BIN_W * WDVTP0 + BIN_WL * PDVTP0;
    DVTP1_i = DVTP1 + BIN_L * LDVTP1 + BIN_W * WDVTP1 + BIN_WL * PDVTP1;
    DVTP2_i = DVTP2 + BIN_L * LDVTP2 + BIN_W * WDVTP2 + BIN_WL * PDVTP2;
    DVTP3_i = DVTP3 + BIN_L * LDVTP3 + BIN_W * WDVTP3 + BIN_WL * PDVTP3;
    DVTP4_i = DVTP4 + BIN_L * LDVTP4 + BIN_W * WDVTP4 + BIN_WL * PDVTP4;
    DVTP5_i = DVTP5 + BIN_L * LDVTP5 + BIN_W * WDVTP5 + BIN_WL * PDVTP5;
    K2_i = K2 + BIN_L * LK2 + BIN_W * WK2 + BIN_WL * PK2;
    K1_i = K1 + BIN_L * LK1 + BIN_W * WK1 + BIN_WL * PK1;
    XJ_i = XJ + BIN_L * LXJ + BIN_W * WXJ + BIN_WL * PXJ;
    PHIN_i = PHIN + BIN_L * LPHIN + BIN_W * WPHIN + BIN_WL * PPHIN;
    ETA0_i = ETA0 + BIN_L * LETA0 + BIN_W * WETA0 + BIN_WL * PETA0;
    ETAB_i = ETAB + BIN_L * LETAB + BIN_W * WETAB + BIN_WL * PETAB;
    DELTA_i = DELTA + BIN_L * LDELTA + BIN_W * WDELTA + BIN_WL * PDELTA;
    U0_i = U0 + BIN_L * LU0 + BIN_W * WU0 + BIN_WL * PU0;
    UA_i = UA + BIN_L * LUA + BIN_W * WUA + BIN_WL * PUA;
    UD_i = UD + BIN_L * LUD + BIN_W * WUD + BIN_WL * PUD;
    EU_i = EU + BIN_L * LEU + BIN_W * WEU + BIN_WL * PEU;
    UCS_i = UCS + BIN_L * LUCS + BIN_W * WUCS + BIN_WL * PUCS;
    UC_i = UC + BIN_L * LUC + BIN_W * WUC + BIN_WL * PUC;
    PCLM_i = PCLM + BIN_L * LPCLM + BIN_W * WPCLM + BIN_WL * PPCLM;
    PCLMCV_i = PCLMCV + BIN_L * LPCLMCV + BIN_W * WPCLMCV + BIN_WL * PPCLMCV;
    RSW_i = RSW + BIN_L * LRSW + BIN_W * WRSW + BIN_WL * PRSW;
    RDW_i = RDW + BIN_L * LRDW + BIN_W * WRDW + BIN_WL * PRDW;
    PRWG_i = PRWG + BIN_L * LPRWG + BIN_W * WPRWG + BIN_WL * PPRWG;
    PRWB_i = PRWB + BIN_L * LPRWB + BIN_W * WPRWB + BIN_WL * PPRWB;
    WR_i = WR + BIN_L * LWR + BIN_W * WWR + BIN_WL * PWR;
    RSWMIN_i = RSWMIN + BIN_L * LRSWMIN + BIN_W * WRSWMIN + BIN_WL * PRSWMIN;
    RDWMIN_i = RDWMIN + BIN_L * LRDWMIN + BIN_W * WRDWMIN + BIN_WL * PRDWMIN;
    RDSW_i = RDSW + BIN_L * LRDSW + BIN_W * WRDSW + BIN_WL * PRDSW;
    RDSWMIN_i = RDSWMIN + BIN_L * LRDSWMIN + BIN_W * WRDSWMIN + BIN_WL * PRDSWMIN;
    PTWG_i = PTWG + BIN_L * LPTWG + BIN_W * WPTWG + BIN_WL * PPTWG;
    PDIBLC_i = PDIBLC + BIN_L * LPDIBLC + BIN_W * WPDIBLC + BIN_WL * PPDIBLC;
    PDIBLCB_i = PDIBLCB + BIN_L * LPDIBLCB + BIN_W * WPDIBLCB + BIN_WL * PPDIBLCB;
    PSCBE1_i = PSCBE1 + BIN_L * LPSCBE1 + BIN_W * WPSCBE1 + BIN_WL * PPSCBE1;
    PSCBE2_i = PSCBE2 + BIN_L * LPSCBE2 + BIN_W * WPSCBE2 + BIN_WL * PPSCBE2;
    PDITS_i = PDITS + BIN_L * LPDITS + BIN_W * WPDITS + BIN_WL * PPDITS;
    PDITSD_i = PDITSD + BIN_L * LPDITSD + BIN_W * WPDITSD + BIN_WL * PPDITSD;
    FPROUT_i = FPROUT + BIN_L * LFPROUT + BIN_W * WFPROUT + BIN_WL * PFPROUT;
    PVAG_i = PVAG + BIN_L * LPVAG + BIN_W * WPVAG + BIN_WL * PPVAG;
    VSAT_i = VSAT + BIN_L * LVSAT + BIN_W * WVSAT + BIN_WL * PVSAT;
    PSAT_i = PSAT + BIN_L * LPSAT + BIN_W * WPSAT + BIN_WL * PPSAT;
    VSATCV_i = VSATCV + BIN_L * LVSATCV + BIN_W * WVSATCV + BIN_WL * PVSATCV;
    CF_i = CF + BIN_L * LCF + BIN_W * WCF + BIN_WL * PCF;
    CGSL_i = CGSL + BIN_L * LCGSL + BIN_W * WCGSL + BIN_WL * PCGSL;
    CGDL_i = CGDL + BIN_L * LCGDL + BIN_W * WCGDL + BIN_WL * PCGDL;
    CKAPPAS_i = CKAPPAS + BIN_L * LCKAPPAS + BIN_W * WCKAPPAS + BIN_WL * PCKAPPAS;
    CKAPPAD_i = CKAPPAD + BIN_L * LCKAPPAD + BIN_W * WCKAPPAD + BIN_WL * PCKAPPAD;
    ALPHA0_i = ALPHA0 + BIN_L * LALPHA0 + BIN_W * WALPHA0 + BIN_WL * PALPHA0;
    BETA0_i = BETA0 + BIN_L * LBETA0 + BIN_W * WBETA0 + BIN_WL * PBETA0;
    KVTH0WE_i = KVTH0WE + BIN_L * LKVTH0WE + BIN_W * WKVTH0WE + BIN_WL * PKVTH0WE;
    K2WE_i = K2WE + BIN_L * LK2WE + BIN_W * WK2WE + BIN_WL * PK2WE;
    KU0WE_i = KU0WE + BIN_L * LKU0WE + BIN_W * WKU0WE + BIN_WL * PKU0WE;
    AGIDL_i = AGIDL + BIN_L * LAGIDL + BIN_W * WAGIDL + BIN_WL * PAGIDL;
    BGIDL_i = BGIDL + BIN_L * LBGIDL + BIN_W * WBGIDL + BIN_WL * PBGIDL;
    CGIDL_i = CGIDL + BIN_L * LCGIDL + BIN_W * WCGIDL + BIN_WL * PCGIDL;
    EGIDL_i = EGIDL + BIN_L * LEGIDL + BIN_W * WEGIDL + BIN_WL * PEGIDL;
    AGISL_i = AGISL + BIN_L * LAGISL + BIN_W * WAGISL + BIN_WL * PAGISL;
    BGISL_i = BGISL + BIN_L * LBGISL + BIN_W * WBGISL + BIN_WL * PBGISL;
    CGISL_i = CGISL + BIN_L * LCGISL + BIN_W * WCGISL + BIN_WL * PCGISL;
    EGISL_i = EGISL + BIN_L * LEGISL + BIN_W * WEGISL + BIN_WL * PEGISL;
    UTE_i = UTE + BIN_L * LUTE + BIN_W * WUTE + BIN_WL * PUTE;
    UA1_i = UA1 + BIN_L * LUA1 + BIN_W * WUA1 + BIN_WL * PUA1;
    UC1_i = UC1 + BIN_L * LUC1 + BIN_W * WUC1 + BIN_WL * PUC1;
    UD1_i = UD1 + BIN_L * LUD1 + BIN_W * WUD1 + BIN_WL * PUD1;
    EU1_i = EU1 + BIN_L * LEU1 + BIN_W * WEU1 + BIN_WL * PEU1;
    UCSTE_i = UCSTE + BIN_L * LUCSTE + BIN_W * WUCSTE + BIN_WL * PUCSTE;
    PRT_i = PRT + BIN_L * LPRT + BIN_W * WPRT + BIN_WL * PPRT;
    AT_i = AT + BIN_L * LAT + BIN_W * WAT + BIN_WL * PAT;
    PTWGT_i = PTWGT + BIN_L * LPTWGT + BIN_W * WPTWGT + BIN_WL * PPTWGT;
    IIT_i = IIT + BIN_L * LIIT + BIN_W * WIIT + BIN_WL * PIIT;
    TGIDL_i = TGIDL + BIN_L * LTGIDL + BIN_W * WTGIDL + BIN_WL * PTGIDL;
    IGT_i = IGT + BIN_L * LIGT + BIN_W * WIGT + BIN_WL * PIGT;
    AIGBINV_i = AIGBINV + BIN_L * LAIGBINV + BIN_W * WAIGBINV + BIN_WL * PAIGBINV;
    BIGBINV_i = BIGBINV + BIN_L * LBIGBINV + BIN_W * WBIGBINV + BIN_WL * PBIGBINV;
    CIGBINV_i = CIGBINV + BIN_L * LCIGBINV + BIN_W * WCIGBINV + BIN_WL * PCIGBINV;
    EIGBINV_i = EIGBINV + BIN_L * LEIGBINV + BIN_W * WEIGBINV + BIN_WL * PEIGBINV;
    NIGBINV_i = NIGBINV + BIN_L * LNIGBINV + BIN_W * WNIGBINV + BIN_WL * PNIGBINV;
    AIGBACC_i = AIGBACC + BIN_L * LAIGBACC + BIN_W * WAIGBACC + BIN_WL * PAIGBACC;
    BIGBACC_i = BIGBACC + BIN_L * LBIGBACC + BIN_W * WBIGBACC + BIN_WL * PBIGBACC;
    CIGBACC_i = CIGBACC + BIN_L * LCIGBACC + BIN_W * WCIGBACC + BIN_WL * PCIGBACC;
    NIGBACC_i = NIGBACC + BIN_L * LNIGBACC + BIN_W * WNIGBACC + BIN_WL * PNIGBACC;
    AIGC_i = AIGC + BIN_L * LAIGC + BIN_W * WAIGC + BIN_WL * PAIGC;
    BIGC_i = BIGC + BIN_L * LBIGC + BIN_W * WBIGC + BIN_WL * PBIGC;
    CIGC_i = CIGC + BIN_L * LCIGC + BIN_W * WCIGC + BIN_WL * PCIGC;
    AIGS_i = AIGS + BIN_L * LAIGS + BIN_W * WAIGS + BIN_WL * PAIGS;
    BIGS_i = BIGS + BIN_L * LBIGS + BIN_W * WBIGS + BIN_WL * PBIGS;
    CIGS_i = CIGS + BIN_L * LCIGS + BIN_W * WCIGS + BIN_WL * PCIGS;
    AIGD_i = AIGD + BIN_L * LAIGD + BIN_W * WAIGD + BIN_WL * PAIGD;
    BIGD_i = BIGD + BIN_L * LBIGD + BIN_W * WBIGD + BIN_WL * PBIGD;
    CIGD_i = CIGD + BIN_L * LCIGD + BIN_W * WCIGD + BIN_WL * PCIGD;
    POXEDGE_i = POXEDGE + BIN_L * LPOXEDGE + BIN_W * WPOXEDGE + BIN_WL * PPOXEDGE;
    DLCIG_i = DLCIG + BIN_L * LDLCIG + BIN_W * WDLCIG + BIN_WL * PDLCIG;
    DLCIGD_i = DLCIGD + BIN_L * LDLCIGD + BIN_W * WDLCIGD + BIN_WL * PDLCIGD;
    NTOX_i = NTOX + BIN_L * LNTOX + BIN_W * WNTOX + BIN_WL * PNTOX;
    KT1_i = KT1 + BIN_L * LKT1 + BIN_W * WKT1 + BIN_WL * PKT1;
    KT2_i = KT2 + BIN_L * LKT2 + BIN_W * WKT2 + BIN_WL * PKT2;
    PSATB_i = PSATB + BIN_L * LPSATB + BIN_W * WPSATB + BIN_WL * PPSATB;
    A1_i = A1 + BIN_L * LA1 + BIN_W * WA1 + BIN_WL * PA1;
    A11_i = A11 + BIN_L * LA11 + BIN_W * WA11 + BIN_WL * PA11;
    A2_i = A2 + BIN_L * LA2 + BIN_W * WA2 + BIN_WL * PA2;
    A21_i = A21 + BIN_L * LA21 + BIN_W * WA21 + BIN_WL * PA21;
    K0_i = K0 + BIN_L * LK0 + BIN_W * WK0 + BIN_WL * PK0;
    M0_i = M0 + BIN_L * LM0 + BIN_W * WM0 + BIN_WL * PM0;
    K01_i = K01 + BIN_L * LK01 + BIN_W * WK01 + BIN_WL * PK01;
    M01_i = M01 + BIN_L * LM01 + BIN_W * WM01 + BIN_WL * PM01;
    NFACTOREDGE_i = NFACTOREDGE + BIN_L * LNFACTOREDGE + BIN_W * WNFACTOREDGE + BIN_WL * PNFACTOREDGE;
    NDEPEDGE_i = NDEPEDGE + BIN_L * LNDEPEDGE + BIN_W * WNDEPEDGE + BIN_WL * PNDEPEDGE;
    CITEDGE_i = CITEDGE + BIN_L * LCITEDGE + BIN_W * WCITEDGE + BIN_WL * PCITEDGE;
    CDSCDEDGE_i = CDSCDEDGE + BIN_L * LCDSCDEDGE + BIN_W * WCDSCDEDGE + BIN_WL * PCDSCDEDGE;
    CDSCBEDGE_i = CDSCBEDGE + BIN_L * LCDSCBEDGE + BIN_W * WCDSCBEDGE + BIN_WL * PCDSCBEDGE;
    ETA0EDGE_i = ETA0EDGE + BIN_L * LETA0EDGE + BIN_W * WETA0EDGE + BIN_WL * PETA0EDGE;
    ETABEDGE_i = ETABEDGE + BIN_L * LETABEDGE + BIN_W * WETABEDGE + BIN_WL * PETABEDGE;
    KT1EDGE_i = KT1EDGE + BIN_L * LKT1EDGE + BIN_W * WKT1EDGE + BIN_WL * PKT1EDGE;
    KT1LEDGE_i = KT1LEDGE + BIN_L * LKT1LEDGE + BIN_W * WKT1LEDGE + BIN_WL * PKT1LEDGE;
    KT2EDGE_i = KT2EDGE + BIN_L * LKT2EDGE + BIN_W * WKT2EDGE + BIN_WL * PKT2EDGE;
    KT1EXPEDGE_i = KT1EXPEDGE + BIN_L * LKT1EXPEDGE + BIN_W * WKT1EXPEDGE + BIN_WL * PKT1EXPEDGE;
    TNFACTOREDGE_i = TNFACTOREDGE + BIN_L * LTNFACTOREDGE + BIN_W * WTNFACTOREDGE + BIN_WL * PTNFACTOREDGE;
    TETA0EDGE_i = TETA0EDGE + BIN_L * LTETA0EDGE + BIN_W * WTETA0EDGE + BIN_WL * PTETA0EDGE;
    K2EDGE_i = K2EDGE + BIN_L * LK2EDGE + BIN_W * WK2EDGE + BIN_WL * PK2EDGE;
    KVTH0EDGE_i = KVTH0EDGE + BIN_L * LKVTH0EDGE + BIN_W * WKVTH0EDGE + BIN_WL * PKVTH0EDGE;
    K2EDGEWE_i = K2EDGEWE + BIN_L * LK2EDGEWE + BIN_W * WK2EDGEWE + BIN_WL * PK2EDGEWE;
    KVTH0EDGEWE_i = KVTH0EDGEWE + BIN_L * LKVTH0EDGEWE + BIN_W * WKVTH0EDGEWE + BIN_WL * PKVTH0EDGEWE;
    STK2EDGE_i = STK2EDGE + BIN_L * LSTK2EDGE + BIN_W * WSTK2EDGE + BIN_WL * PSTK2EDGE;
    STETA0EDGE_i = STETA0EDGE + BIN_L * LSTETA0EDGE + BIN_W * WSTETA0EDGE + BIN_WL * PSTETA0EDGE;
    C0_i = C0 + BIN_L * LC0 + BIN_W * WC0 + BIN_WL * PC0;
    C01_i = C01 + BIN_L * LC01 + BIN_W * WC01 + BIN_WL * PC01;
    C0SI_i = C0SI + BIN_L * LC0SI + BIN_W * WC0SI + BIN_WL * PC0SI;
    C0SI1_i = C0SI1 + BIN_L * LC0SI1 + BIN_W * WC0SI1 + BIN_WL * PC0SI1;
    C0SISAT_i = C0SISAT + BIN_L * LC0SISAT + BIN_W * WC0SISAT + BIN_WL * PC0SISAT;
    C0SISAT1_i = C0SISAT1 + BIN_L * LC0SISAT1 + BIN_W * WC0SISAT1 + BIN_WL * PC0SISAT1;
    NOIA3_i = NOIA3 + BIN_L * LNOIA3 + BIN_W * WNOIA3 + BIN_WL * PNOIA3;
    QSREF_i = QSREF + BIN_L * LQSREF + BIN_W * WQSREF + BIN_WL * PQSREF;
    MPOWER_i = MPOWER + BIN_L * LMPOWER + BIN_W * WMPOWER + BIN_WL * PMPOWER;

    if (ASYMMOD != 0) {
        CDSCDR_i = CDSCDR + BIN_L * LCDSCDR + BIN_W * WCDSCDR + BIN_WL * PCDSCDR;
        ETA0R_i = ETA0R + BIN_L * LETA0R + BIN_W * WETA0R + BIN_WL * PETA0R;
        U0R_i = U0R + BIN_L * LU0R + BIN_W * WU0R + BIN_WL * PU0R;
        UAR_i = UAR + BIN_L * LUAR + BIN_W * WUAR + BIN_WL * PUAR;
        UDR_i = UDR + BIN_L * LUDR + BIN_W * WUDR + BIN_WL * PUDR;
        UCSR_i = UCSR + BIN_L * LUCSR + BIN_W * WUCSR + BIN_WL * PUCSR;
        UCR_i = UCR + BIN_L * LUCR + BIN_W * WUCR + BIN_WL * PUCR;
        PCLMR_i = PCLMR + BIN_L * LPCLMR + BIN_W * WPCLMR + BIN_WL * PPCLMR;
        PDIBLCR_i = PDIBLCR + BIN_L * LPDIBLCR + BIN_W * WPDIBLCR + BIN_WL * PPDIBLCR;
        VSATR_i = VSATR + BIN_L * LVSATR + BIN_W * WVSATR + BIN_WL * PVSATR;
        PSATR_i = PSATR + BIN_L * LPSATR + BIN_W * WPSATR + BIN_WL * PPSATR;
        PTWGR_i = PTWGR + BIN_L * LPTWGR + BIN_W * WPTWGR + BIN_WL * PPTWGR;
        ALPHA0R_i = ALPHA0R + BIN_L * LALPHA0R + BIN_W * WALPHA0R + BIN_WL * PALPHA0R;
        BETA0R_i = BETA0R + BIN_L * LBETA0R + BIN_W * WBETA0R + BIN_WL * PBETA0R;
    }

    // Geometrical scaling
    T0 = NDEPL1 * fmax(pow(Inv_L, NDEPLEXP1) - pow(Inv_Llong, NDEPLEXP1), 0.0) + NDEPL2 * fmax(pow(Inv_L, NDEPLEXP2) - pow(Inv_Llong, NDEPLEXP2), 0.0);
    T1 = NDEPW * fmax(pow(Inv_W, NDEPWEXP) - pow(Inv_Wwide, NDEPWEXP), 0.0) + NDEPWL * pow(Inv_W * Inv_L, NDEPWLEXP);
    NDEP_i = NDEP_i * (1.0 + T0 + T1);
    T0 = NFACTORL * fmax(pow(Inv_L, NFACTORLEXP) - pow(Inv_Llong, NFACTORLEXP), 0.0);
    T1 = NFACTORW * fmax(pow(Inv_W, NFACTORWEXP) - pow(Inv_Wwide, NFACTORWEXP), 0.0) + NFACTORWL * pow(Inv_WL, NFACTORWLEXP);
    NFACTOR_i = NFACTOR_i * (1.0 + T0 + T1);
    T0 = (1.0 + CDSCDL * fmax(pow(Inv_L, CDSCDLEXP) - pow(Inv_Llong, CDSCDLEXP), 0.0));
    CDSCD_i = CDSCD_i * T0;
    if (ASYMMOD != 0) {
        CDSCDR_i = CDSCDR_i * T0;
    }
    CDSCB_i = CDSCB_i * (1.0 + CDSCBL * fmax(pow(Inv_L, CDSCBLEXP) - pow(Inv_Llong, CDSCBLEXP), 0.0));
    U0_i = MULU0 * U0_i;
    if (MOBSCALE != 1) {
        if (U0LEXP > 0.0) {
            U0_i = U0_i * (1.0 - U0L * fmax(pow(Inv_L, U0LEXP) - pow(Inv_Llong, U0LEXP), 0.0));
            if (ASYMMOD != 0) {
                U0R_i = U0R_i * (1.0 - U0L * fmax(pow(Inv_L, U0LEXP) - pow(Inv_Llong, U0LEXP), 0.0));
            }
        } else {
            U0_i = U0_i * (1.0 - U0L);
            if (ASYMMOD != 0) {
                U0R_i = U0R_i * (1.0 - U0L);
            }
        }
    } else {
        U0_i = U0_i * (1.0 - (UP1 * lexp(-Leff / LP1)) - (UP2 * lexp(-Leff / LP2)));
        if (ASYMMOD != 0) {
            U0R_i = U0R_i * (1.0 - (UP1 * lexp(-Leff / LP1)) - (UP2 * lexp(-Leff / LP2)));
        }
    }
    T0 = UAL * fmax(pow(Inv_L, UALEXP) - pow(Inv_Llong, UALEXP), 0.0);
    T1 = UAW * fmax(pow(Inv_W, UAWEXP) - pow(Inv_Wwide, UAWEXP), 0.0) + UAWL * pow(Inv_WL, UAWLEXP);
    UA_i = UA_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        UAR_i = UAR_i * (1.0 + T0 + T1);
    }
    T0 = EUL * fmax(pow(Inv_L, EULEXP) - pow(Inv_Llong, EULEXP), 0.0);
    T1 = EUW * fmax(pow(Inv_W, EUWEXP) - pow(Inv_Wwide, EUWEXP), 0.0) + EUWL * pow(Inv_WL, EUWLEXP);
    EU_i = EU_i * (1.0 + T0 + T1);
    T0 = 1.0 + UDL * fmax(pow(Inv_L, UDLEXP) - pow(Inv_Llong, UDLEXP), 0.0);
    UD_i = UD_i * T0;
    if (ASYMMOD != 0) {
        UDR_i = UDR_i * T0;
    }
    T0 = UCL * fmax(pow(Inv_L, UCLEXP) - pow(Inv_Llong, UCLEXP), 0.0);
    T1 = UCW * fmax(pow(Inv_W, UCWEXP) - pow(Inv_Wwide, UCWEXP), 0.0) + UCWL * pow(Inv_WL, UCWLEXP);
    UC_i = UC_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        UCR_i = UCR_i * (1.0 + T0 + T1);
    }
    T0 = fmax(pow(Inv_L, DSUB) - pow(Inv_Llong, DSUB), 0.0);
    ETA0_i = ETA0_i * T0;
    if (ASYMMOD != 0) {
        ETA0R_i = ETA0R_i * T0;
    }
    ETAB_i = ETAB_i * fmax(pow(Inv_L, ETABEXP) - pow(Inv_Llong, ETABEXP), 0.0);
    T0 = 1.0 + PDIBLCL * fmax(pow(Inv_L, PDIBLCLEXP) - pow(Inv_Llong, PDIBLCLEXP), 0.0);
    PDIBLC_i = PDIBLC_i * T0;
    if (ASYMMOD != 0) {
        PDIBLCR_i = PDIBLCR_i * T0;
    }
    T0 = DELTA_i * (1.0 + DELTAL * fmax(pow(Inv_L, DELTALEXP) - pow(Inv_Llong, DELTALEXP), 0.0));
    DELTA_i = fmin(T0, 0.5);
    FPROUT_i = FPROUT_i * (1.0 + FPROUTL * fmax(pow(Inv_L, FPROUTLEXP) - pow(Inv_Llong, FPROUTLEXP), 0.0));
    T0 = (1.0 + PCLML * fmax(pow(Inv_L, PCLMLEXP) - pow(Inv_Llong, PCLMLEXP), 0.0));
    PCLM_i = PCLM_i * T0;
    PCLM_i = fmax(PCLM_i, 0.0);
    if (ASYMMOD != 0) {
        PCLMR_i = PCLMR_i * T0;
        PCLMR_i = fmax(PCLMR_i, 0.0);
    }
    T0 = VSATL * fmax(pow(Inv_L, VSATLEXP) - pow(Inv_Llong, VSATLEXP), 0.0);
    T1 = VSATW * fmax(pow(Inv_W, VSATWEXP) - pow(Inv_Wwide, VSATWEXP), 0.0) + VSATWL * pow(Inv_WL, VSATWLEXP);
    VSAT_i = VSAT_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        VSATR_i = VSATR_i * (1.0 + T0 + T1);
    }
    PSAT_i = fmax(PSAT_i * (1.0 + PSATL * fmax(pow(Inv_L, PSATLEXP) - pow(Inv_Llong, PSATLEXP), 0.0)),
        0.25);
    if (ASYMMOD != 0) {
        PSATR_i = fmax(PSATR_i * (1.0 + PSATL * fmax(pow(Inv_L, PSATLEXP) - pow(Inv_Llong, PSATLEXP), 0.0)),
            0.25);
    }
    T0 = (1.0 + PTWGL * fmax(pow(Inv_L, PTWGLEXP) - pow(Inv_Llong, PTWGLEXP), 0.0));
    PTWG_i = PTWG_i * T0;
    if (ASYMMOD != 0) {
        PTWGR_i = PTWGR_i * T0;
    }
    // Geometrical scaling for Impact Ionization parameters
    T0 = ALPHA0L * fmax(pow(Inv_L, ALPHA0LEXP) - pow(Inv_Llong, ALPHA0LEXP), 0.0);
    T1 = ALPHA0W * fmax(pow(Inv_W, ALPHA0WEXP) - pow(Inv_Wwide, ALPHA0WEXP), 0.0);
    ALPHA0_i = ALPHA0_i * (1.0 + T0 + T1);
    if (ASYMMOD != 0) {
        ALPHA0R_i = ALPHA0R_i * (1.0 + T0 + T1);
    }
    T1 = BETA0W * fmax(pow(Inv_W, BETA0WEXP) - pow(Inv_Wwide, BETA0WEXP), 0.0);
    BETA0_i = BETA0_i * (1.0 + T1);
    T1 = BETA1W * fmax(pow(Inv_W, BETA1WEXP) - pow(Inv_Wwide, BETA1WEXP), 0.0);
    BETA1_i = BETA1;
    BETA1_i = BETA1_i * (1.0 + T1);
    T1 = BETA2W * fmax(pow(Inv_W, BETA2WEXP) - pow(Inv_Wwide, BETA2WEXP), 0.0);
    BETA2_i = BETA2;
    BETA2_i = BETA2_i * (1.0 + T1);
    // End of Geometrical scaling for Impact Ionization parameters
    AGIDL_i = AGIDL_i * (1.0 + AGIDLL * Inv_L + AGIDLW * Inv_W);
    AGISL_i = AGISL_i * (1.0 + AGISLL * Inv_L + AGISLW * Inv_W);
    AIGC_i = AIGC_i * (1.0 + AIGCL * Inv_L + AIGCW * Inv_W);
    AIGS_i = AIGS_i * (1.0 + AIGSL * Inv_L + AIGSW * Inv_W);
    AIGD_i = AIGD_i * (1.0 + AIGDL * Inv_L + AIGDW * Inv_W);
    PIGCD_i = PIGCD * (1.0 + PIGCDL * Inv_L);
    T0 = NDEPCVL1 * fmax(pow(Inv_Lact, NDEPCVLEXP1) - pow(Inv_Llong, NDEPCVLEXP1), 0.0) + NDEPCVL2 * fmax(pow(Inv_Lact, NDEPCVLEXP2) - pow(Inv_Llong, NDEPCVLEXP2), 0.0);
    T1 = NDEPCVW * fmax(pow(Inv_Wact, NDEPCVWEXP) - pow(Inv_Wwide, NDEPCVWEXP), 0.0) + NDEPCVWL * pow(Inv_Wact * Inv_Lact, NDEPCVWLEXP);
    NDEPCV_i = NDEPCV_i * (1.0 + T0 + T1);
    T0 = VFBL * fmax(pow(Inv_Lact, VFBLEXP) - pow(Inv_Llong, VFBLEXP), 0.0);
    T1 = VFBW * fmax(pow(Inv_Wact, VFBWEXP) - pow(Inv_Wwide, VFBWEXP), 0.0) + VFBWL * pow(Inv_WL, VFBWLEXP);
    VFB_i = VFB_i * (1.0 + T0 + T1);
    T0 = VFBCVL * fmax(pow(Inv_Lact, VFBCVLEXP) - pow(Inv_Llong, VFBCVLEXP), 0.0);
    T1 = VFBCVW * fmax(pow(Inv_Wact, VFBCVWEXP) - pow(Inv_Wwide, VFBCVWEXP), 0.0) + VFBCVWL * pow(Inv_WL, VFBCVWLEXP);
    VFBCV_i = VFBCV_i * (1.0 + T0 + T1);
    T0 = VSATCVL * fmax(pow(Inv_Lact, VSATCVLEXP) - pow(Inv_Llong, VSATCVLEXP), 0.0);
    T1 = VSATCVW * fmax(pow(Inv_W, VSATCVWEXP) - pow(Inv_Wwide, VSATCVWEXP), 0.0) + VSATCVWL * pow(Inv_WL, VSATCVWLEXP);
    VSATCV_i = VSATCV_i * (1.0 + T0 + T1);
    PCLMCV_i = PCLMCV_i * (1.0 + PCLMCVL * fmax(pow(Inv_Lact, PCLMCVLEXP) - pow(Inv_Llong, PCLMCVLEXP), 0.0));
    PCLMCV_i = fmax(PCLMCV_i, 0.0);
    T0 = K1L * fmax(pow(Inv_L, K1LEXP) - pow(Inv_Llong, K1LEXP), 0.0);
    T1 = K1W * fmax(pow(Inv_W, K1WEXP) - pow(Inv_Wwide, K1WEXP), 0.0) + K1WL * pow(Inv_WL, K1WLEXP);
    K1_i = K1_i * (1.0 + T0 + T1);
    T0 = K2L * fmax(pow(Inv_L, K2LEXP) - pow(Inv_Llong, K2LEXP), 0.0);
    T1 = K2W * fmax(pow(Inv_W, K2WEXP) - pow(Inv_Wwide, K2WEXP), 0.0) + K2WL * pow(Inv_WL, K2WLEXP);
    K2_i = K2_i * (1.0 + T0 + T1);
    PRWB_i = PRWB_i * (1.0 + PRWBL * fmax(pow(Inv_L, PRWBLEXP) - pow(Inv_Llong, PRWBLEXP), 0));

    // Global scaling parameters for temperature
    UTE_i = UTE_i * (1.0 + Inv_L * UTEL);
    UA1_i = UA1_i * (1.0 + Inv_L * UA1L);
    UD1_i = UD1_i * (1.0 + Inv_L * UD1L);
    AT_i = AT_i * (1.0 + Inv_L * ATL);
    PTWGT_i = PTWGT_i * (1.0 + Inv_L * PTWGTL);
    // TODO if ($port_connected(t) == 0) {
    if (port_connected(t) == 0) {
        if (SHMOD == 0 || RTH0 == 0.0) {
            // TODO Temp(t) = 0.0;
        } else {
            // strobe("5 terminal Module, while 't' node is not connected, SH is activated.");
        }
    }
    if (RDSMOD == 1) {
        RSW_i = RSW_i * (1.0 + RSWL * fmax(pow(Inv_L, RSWLEXP) - pow(Inv_Llong, RSWLEXP), 0.0));
        RDW_i = RDW_i * (1.0 + RDWL * fmax(pow(Inv_L, RDWLEXP) - pow(Inv_Llong, RDWLEXP), 0.0));
    } else {
        RDSW_i = RDSW_i * (1.0 + RDSWL * fmax(pow(Inv_L, RDSWLEXP) - pow(Inv_Llong, RDSWLEXP), 0.0));
    }

    // Parameter checking
    if (UCS_i < 1.0) {
        UCS_i = 1.0;
    } else if (UCS_i > 2.0) {
        UCS_i = 2.0;
    }
    if (ASYMMOD != 0) {
        if (UCSR_i < 1.0) {
            UCSR_i = 1.0;
        } else if (UCSR_i > 2.0) {
            UCSR_i = 2.0;
        }
    }
    if (CGIDL_i < 0.0) {
        // error("Fatal: CGIDL_i = %e is negative.", CGIDL_i);
    }
    if (CGISL_i < 0.0) {
        // error("Fatal: CGISL_i = %e is negative.", CGISL_i);
    }
    if (CKAPPAD_i <= 0.0) {
        // error("Fatal: CKAPPAD_i = %e is non-positive.", CKAPPAD_i);
    }
    if (CKAPPAS_i <= 0.0) {
        // error("Fatal: CKAPPAS_i = %e is non-positive.", CKAPPAS_i);
    }
    if (PDITS_i < 0.0) {
        // error("Fatal: PDITS_i = %e is negative.", PDITS_i);
    }
    if (CIT_i < 0.0) {
        // error("Fatal: CIT_i = %e is negative.", CIT_i);
    }
    if (NFACTOR_i < 0.0) {
        // error("Fatal: NFACTOR_i = %e is negative.", NFACTOR_i);
    }
    if (K1_i < 0.0) {
        // error("Fatal: K1_i = %e is negative.", K1_i);
    }

    if (NSD_i <= 0.0) {
        // error("Fatal: NSD_i = %e is non-positive.", NSD_i);
    }
    if (NDEP_i <= 0.0) {
        // error("Fatal: NDEP_i = %e is non-positive.", NDEP_i);
    }
    if (NDEPCV_i <= 0.0) {
        // error("Fatal: NDEPCV_i = %e is non-positive.", NDEPCV_i);
    }
    if (IGBMOD != 0) {
        if (NIGBINV_i <= 0.0) {
            // error("Fatal: NIGBINV_i = %e is non-positive.", NIGBINV_i);
        }
        if (NIGBACC_i <= 0.0) {
            // error("Fatal: NIGBACC_i = %e is non-positive.", NIGBACC_i);
        }
    }
    if (IGCMOD != 0) {
        if (POXEDGE_i <= 0.0) {
            // error("Fatal: POXEDGE_i = %e is non-positive.", POXEDGE_i);
        }
    }
    if (CDSCD_i < 0.0) {
        // error("Fatal: CDSCD_i = %e is negative.", CDSCD_i);
    }
    if (ASYMMOD != 0) {
        if (CDSCDR_i < 0.0) {
            // error("Fatal: CDSCDR_i = %e is negative.", CDSCDR_i);
        }
    }
    if (DLCIG_i < 0.0) {
        // strobe("Warning: DLCIG = %e is negative, setting it to 0.", DLCIG_i);
        DLCIG_i = 0.0;
    }
    if (DLCIGD_i < 0.0) {
        // strobe("Warning: DLCIGD = %e is negative, setting it to 0.", DLCIGD_i);
        DLCIGD_i = 0.0;
    }
    if (M0_i < 0.0) {
        // strobe("Warning: M0_i = %e is negative, setting it to 0.", M0_i);
        M0_i = 0.0;
    }
    if (U0_i <= 0.0) {
        // strobe("Warning: U0_i = %e is non-positive, setting it to the default value.", U0_i);
        U0_i
            = 0.067;
    }
    if (UA_i < 0.0) {
        // strobe("Warning: UA_i = %e is negative, setting it to 0.", UA_i);
        UA_i = 0.0;
    }
    if (EU_i < 0.0) {
        // strobe("Warning: EU_i = %e is negative, setting it to 0.", EU_i);
        EU_i = 0.0;
    }
    if (UD_i < 0.0) {
        // strobe("Warning: UD_i = %e is negative, setting it to 0.", UD_i);
        UD_i = 0.0;
    }
    if (UCS_i < 0.0) {
        // strobe("Warning: UCS_i = %e is negative, setting it to 0.", UCS_i);
        UCS_i = 0.0;
    }
    if (BETA1_i < 0.0) {
        // strobe("Warning: BETA1_i = %e is negative, setting it to 0.", BETA1_i);
        BETA1_i = 0.0;
    }
    if (FNOIMOD == 1) {
        LH1 = LH;
        if (Leff > LH1) {
            T0 = (Leff - LH1);
        } else {
            LH1 = Leff;
            T0 = LH1;
        }
        if (LINTNOI >= T0 / 2.0) {
            // strobe("Warning: LINTNOI = %e is too large - Leff for noise is negative.Re - setting LINTNOI = 0. ", LINTNOI);
            LINTNOI_i = 0.0;
        } else {
            LINTNOI_i = LINTNOI;
        }
    }

    // Initialize variables used in geometry macros
    nuEndD = 0.0;
    nuEndS = 0.0;
    nuIntD = 0.0;
    nuIntS = 0.0;
    Rend = 0.0;
    Rint = 0.0;

    // Process drain series resistance
    DMCGeff = DMCG - DMCGT;
    DMCIeff = DMCI;
    DMDGeff = DMDG - DMCGT;

    // Processing S/D resistances and conductances
    if (param_given(NRS)) {
        RSourceGeo = RSH * NRS;
    } else if (RGEOMOD > 0 && RSH > 0.0) {
        RSourceGeo = BSIMBULKRdseffGeo(NF, GEOMOD, RGEOMOD, MINZ, Weff, RSH, DMCGeff, DMCIeff, DMDGeff, 1);
    } else {
        RSourceGeo = 0.0;
    }

    if (param_given(NRD)) {
        RDrainGeo = RSH * NRD;
    } else if (RGEOMOD > 0 && RSH > 0.0) {
        RDrainGeo = BSIMBULKRdseffGeo(NF, GEOMOD, RGEOMOD, MINZ, Weff, RSH, DMCGeff, DMCIeff, DMDGeff, 0);
    } else {
        RDrainGeo = 0.0;
    }
    // Clamping of S/D resistances

    if (RDSMOD == 0) {
        if (RSourceGeo < minr) {
            RSourceGeo = 0;
        }
        if (RDrainGeo < minr) {
            RDrainGeo = 0;
        }
    } else {
        if (RSourceGeo <= minr) {
            RSourceGeo = minr;
        }
        if (RDrainGeo <= minr) {
            RDrainGeo = minr;
        }
    }

    if (RDSMOD == 1) {
        if (RSWMIN_i <= 0.0) {
            RSWMIN_i = 0.0;
        }
        if (RDWMIN_i <= 0.0) {
            RDWMIN_i = 0.0;
        }
        if (RSW_i <= 0.0) {
            RSW_i = 0.0;
        }
        if (RDW_i <= 0.0) {
            RDW_i = 0.0;
        }
    } else {
        if (RDSWMIN_i <= 0.0) {
            RDSWMIN_i = 0.0;
        }
        if (RDSW_i <= 0.0) {
            RDSW_i = 0.0;
        }
    }

    // Body resistance network
    Grbsb = 0.0;
    Grbdb = 0.0;
    Grbpb = 0.0;
    Grbps = 0.0;
    Grbpd = 0.0;
    Grdb = 0.0;

    if (RBODYMOD != 0) {
        Lnl = lln(Leff * 1.0e6);
        Lnw = lln(Weff * 1.0e6);
        Lnnf = lln(NF);
        Bodymode = 5;
        Rbpb = RBPB;
        Rbpd = RBPD;
        Rbps = RBPS;
        Rbdb = RBDB;
        Rbsb = RBSB;
        if (!param_given(RBPS0) || !param_given(RBPD0)) {
            Bodymode = 1;
        } else if (!param_given(RBSBX0) && !param_given(RBSBY0) || !param_given(RBDBX0) && !param_given(RBDBY0)) {
            Bodymode = 3;
        }
        if (RBODYMOD == 2) {
            if (Bodymode == 5) {
                Rbsbx = RBSBX0 * lexp(RBSDBXL * Lnl + RBSDBXW * Lnw + RBSDBXNF * Lnnf);
                Rbsby = RBSBY0 * lexp(RBSDBYL * Lnl + RBSDBYW * Lnw + RBSDBYNF * Lnnf);
                Rbsb = Rbsbx * Rbsby / (Rbsbx + Rbsby);
                Rbdbx = RBDBX0 * lexp(RBSDBXL * Lnl + RBSDBXW * Lnw + RBSDBXNF * Lnnf);
                Rbdby = RBDBY0 * lexp(RBSDBYL * Lnl + RBSDBYW * Lnw + RBSDBYNF * Lnnf);
                Rbdb = Rbdbx * Rbdby / (Rbdbx + Rbdby);
            }
            if (Bodymode == 3 || Bodymode == 5) {
                Rbps = RBPS0 * lexp(RBPSL * Lnl + RBPSW * Lnw + RBPSNF * Lnnf);
                Rbpd = RBPD0 * lexp(RBPDL * Lnl + RBPDW * Lnw + RBPDNF * Lnnf);
            }
            Rbpbx = RBPBX0 * lexp(RBPBXL * Lnl + RBPBXW * Lnw + RBPBXNF * Lnnf);
            Rbpby = RBPBY0 * lexp(RBPBYL * Lnl + RBPBYW * Lnw + RBPBYNF * Lnnf);
            Rbpb = Rbpbx * Rbpby / (Rbpbx + Rbpby);
        }
        if (RBODYMOD == 1 || (RBODYMOD == 2 && Bodymode == 5)) {
            if (Rbdb < 1.0e-3) {
                Grbdb = 1.0e3; // in mho
            } else {
                Grbdb = GBMIN + 1.0 / Rbdb;
            }
            if (Rbpb < 1.0e-3) {
                Grbpb = 1.0e3;
            } else {
                Grbpb = GBMIN + 1.0 / Rbpb;
            }
            if (Rbps < 1.0e-3) {
                Grbps = 1.0e3;
            } else {
                Grbps = GBMIN + 1.0 / Rbps;
            }
            if (Rbsb < 1.0e-3) {
                Grbsb = 1.0e3;
            } else {
                Grbsb = GBMIN + 1.0 / Rbsb;
            }
            if (Rbpd < 1.0e-3) {
                Grbpd = 1.0e3;
            } else {
                Grbpd = GBMIN + 1.0 / Rbpd;
            }
        } else if (RBODYMOD == 2 && Bodymode == 3) {
            Grbdb = GBMIN;
            Grbsb = GBMIN;
            if (Rbpb < 1.0e-3) {
                Grbpb = 1.0e3;
            } else {
                Grbpb = GBMIN + 1.0 / Rbpb;
            }
            if (Rbps < 1.0e-3) {
                Grbps = 1.0e3;
            } else {
                Grbps = GBMIN + 1.0 / Rbps;
            }
            if (Rbpd < 1.0e-3) {
                Grbpd = 1.0e3;
            } else {
                Grbpd = GBMIN + 1.0 / Rbpd;
            }
        } else if (RBODYMOD == 2 && Bodymode == 1) {
            Grbdb = GBMIN;
            Grbsb = GBMIN;
            Grbps = 1.0e3;
            Grbpd = 1.0e3;
            if (Rbpb < 1.0e-3) {
                Grbpb = 1.0e3;
            } else {
                Grbpb = GBMIN + 1.0 / Rbpb;
            }
        }
    }
    if (RBODYHVMOD == 1) {
        if (RDB < 1.0e-3) {
            Grdb = 1.0e3;
        } else {
            Grdb = GBMIN + 1.0 / RDB;
        }
        OneMinusXpart = 1.0 - XPART;
    } else {
        OneMinusXpart = 1.0;
    }
    // Gate process resistance
    Grgeltd = RSHG * (XGW + Weffcj / 3.0 / NGCON) / (NGCON * NF * (Lnew - XGL));
    if (Grgeltd > 0.0) {
        Grgeltd = 1.0 / Grgeltd;
    } else {
        Grgeltd = 1.0e3;
        if (RGATEMOD != 0) {
            // STROBE("Warning: (instance %M) The gate conductance reset to 1.0e3 mho.");
        }
    }
    T0 = TOXE * TOXE;
    T1 = TOXE * POXEDGE_i;
    T2 = T1 * T1;
    ToxRatio = lexp(NTOX_i * lln(TOXREF / TOXE)) / T0;
    ToxRatioEdge = lexp(NTOX_i * lln(TOXREF / T1)) / T2;
    Aechvb = (TYPE == NTYPE) ? 4.97232e-7 : 3.42537e-7;
    Bechvb = (TYPE == NTYPE) ? 7.45669e11 : 1.16645e12;
    AechvbEdge = Aechvb * Weff * ToxRatioEdge;
    BechvbEdge = -Bechvb * TOXE * POXEDGE_i;
    Aechvb = Aechvb * (Weff * Leff * ToxRatio);
    Bechvb = -Bechvb * TOXE;
    Weff_SH = WTH0 + Weff;

    // Parameters for self-heating effects
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        gth = Weff_SH * NF / RTH0;
        cth = CTH0 * Weff_SH * NF;
    } else {
        // Set gth to some value to prevent a singular G matrix
        gth = 1.0;
        cth = 0.0;
    }

    // Temperature-dependent calculations
    if (TNOM <= -P_CELSIUS0) {
        T0 = REFTEMP - P_CELSIUS0;
        // strobe("Warning: TNOM = %e C <= %e C. Setting TNOM to %e C.", TNOM, -P_CELSIUS0, T0);
        Tnom = REFTEMP;
    } else {
        Tnom = TNOM + P_CELSIUS0;
    }
    // TODO DevTemp = $temperature + DTEMP;

    // Calculate temperature dependent values for self-heating effects
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        // TODO delTemp1 = Temp(t);
    } else {
        delTemp1 = 0.0;
    }
    DevTemp = delTemp1 + DevTemp;
    // TODO T_DELTA_SH = Temp(t);
    T_TOTAL_K = DevTemp;
    T_TOTAL_C = DevTemp - P_CELSIUS0;
    Vt = P_KBOQ * DevTemp;
    inv_Vt = 1.0 / Vt;
    TRatio = DevTemp / Tnom;
    delTemp = DevTemp - Tnom;
    Vtm = P_KBOQ * DevTemp;
    Vtm0 = P_KBOQ * Tnom;
    Eg = BG0SUB - TBGASUB * DevTemp * DevTemp / (DevTemp + TBGBSUB);
    Eg0 = BG0SUB - TBGASUB * Tnom * Tnom / (Tnom + TBGBSUB);
    T1 = (DevTemp / Tnom) * sqrt(DevTemp / Tnom);
    ni = NI0SUB * T1 * lexp(Eg / (2.0 * Vtm0) - Eg / (2.0 * Vtm));
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        T0 = lln(NDEP_i / ni);
        phib = sqrt(T0 * T0 + 1.0e-6);
    } else {
        phib = lln(NDEP_i / ni);
    }
    if ((SHMOD != 0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
        T0 = lln(NDEPEDGE_i * NSD_i / (ni * ni));
        Vbi_edge = sqrt(T0 * T0 + 1.0e-6);
    } else {
        Vbi_edge = lln(NDEPEDGE_i * NSD_i / (ni * ni));
    }
    if (NGATE_i > 0.0) {
        Vfbsdr = -devsign * Vt * lln(NGATE_i / NSD_i) + VFBSDOFF;
    } else {
        Vfbsdr = 0.0;
    }

    // Short channel effects
    Phist = fmax(0.4 + Vt * phib + PHIN_i, 0.4);
    sqrtPhist = sqrt(Phist);
    T1DEP = sqrt(2.0 * epssi / (P_Q * NDEP_i));
    litl = sqrt((epssi / epsox) * TOXE * XJ_i);
    NFACTOR_t = NFACTOR_i * hypsmooth((1.0 + TNFACTOR * (TRatio - 1.0)), 1e-3);
    ETA0_t = ETA0_i * (1.0 + TETA0 * (TRatio - 1.0));
    if (ASYMMOD != 0) {
        ETA0R_t = ETA0R_i * (1.0 + TETA0 * (TRatio - 1.0));
    }

    // Mobility degradation
    eta_mu = (TYPE != NTYPE) ? (ONE_THIRD * ETAMOB) : (0.5 * ETAMOB);
    U0_t = U0_i * pow(TRatio, UTE_i);
    UA_t = UA_i * hypsmooth(1.0 + UA1_i * delTemp - 1.0e-6, 1.0e-3);
    UC_t = UC_i * hypsmooth(1.0 + UC1_i * delTemp - 1.0e-6, 1.0e-3);
    UD_t = UD_i * pow(TRatio, UD1_i);
    UCS_t = UCS_i * pow(TRatio, UCSTE_i);
    EU_t = EU_i * hypsmooth((1.0 + EU1_i * (TRatio - 1.0)), 1e-3);
    if (ASYMMOD != 0) {
        U0R_t = U0R_i * pow(TRatio, UTE_i);
        UAR_t = UAR_i * hypsmooth(1.0 + UA1_i * delTemp - 1.0e-6, 1.0e-3);
        UCR_t = UCR_i * hypsmooth(1.0 + UC1_i * delTemp - 1.0e-6, 1.0e-3);
        UDR_t = UDR_i * pow(TRatio, UD1_i);
        UCSR_t = UCSR_i * pow(TRatio, UCSTE_i);
    }
    rdstemp = pow(TRatio, PRT_i);
    VSAT_t = VSAT_i * pow(TRatio, -AT_i);
    if (VSAT_t < 100.0) {
        VSAT_t = 100.0;
    }
    if (HVMOD == 1) {
        rdstemphv = pow(TRatio, PRTHV);
        VDRIFT_t = VDRIFT * pow(TRatio, -ATHV);
    }
    if (ASYMMOD != 0) {
        VSATR_t = VSATR_i * pow(TRatio, -AT_i);
        if (VSATR_t < 100.0) {
            VSATR_t = 100.0;
        }
    }
    VSATCV_t = VSATCV_i * pow(TRatio, -AT_i);
    if (VSATCV_t < 100.0) {
        VSATCV_t = 100.0;
    }
    DELTA_t = 1.0 / (hypsmooth((1.0 / DELTA_i) * (1.0 + TDELTA * delTemp) - 2.0, 1.0e-3) + 2.0);
    PTWG_t = PTWG_i * hypsmooth(1.0 - PTWGT_i * delTemp - 1.0e-6, 1.0e-3);
    if (ASYMMOD != 0) {
        PTWGR_t = PTWGR_i * hypsmooth(1.0 - PTWGT_i * delTemp - 1.0e-6, 1.0e-3);
    }
    A1_t = A1_i * hypsmooth(1.0 + A11_i * delTemp - 1.0e-6, 1.0e-3);
    A2_t = A2_i * hypsmooth(1.0 + A21_i * delTemp - 1.0e-6, 1.0e-3);
    BETA0_t = BETA0_i * pow(TRatio, IIT_i);
    if (ASYMMOD != 0) {
        BETA0R_t = BETA0R_i * pow(TRatio, IIT_i);
    }
    BGIDL_t = BGIDL_i * hypsmooth(1.0 + TGIDL_i * delTemp - 1.0e-6, 1.0e-3);
    BGISL_t = BGISL_i * hypsmooth(1.0 + TGIDL_i * delTemp - 1.0e-6, 1.0e-3);
    igtemp = lexp(IGT_i * lln(TRatio));
    K0_t = K0_i * hypsmooth(1.0 + K01_i * delTemp - 1.0e-6, 1.0e-3);
    M0_t = M0_i * hypsmooth(1.0 + M01_i * delTemp - 1.0e-6, 1.0e-3);
    C0_t = C0_i * hypsmooth(1.0 + C01_i * delTemp - 1.0e-6, 1.0e-3);
    C0SI_t = C0SI_i * hypsmooth(1.0 + C0SI1_i * delTemp - 1.0e-6, 1.0e-3);
    C0SISAT_t = C0SISAT_i * hypsmooth(1.0 + C0SISAT1_i * delTemp - 1.0e-6, 1.0e-3);

    // Diode model temperature effects
    CJS_t = CJS * hypsmooth(1.0 + TCJ * delTemp - 1.0e-6, 1.0e-3);
    CJD_t = CJD * hypsmooth(1.0 + TCJ * delTemp - 1.0e-6, 1.0e-3);
    CJSWS_t = CJSWS * hypsmooth(1.0 + TCJSW * delTemp - 1.0e-6, 1.0e-3);
    CJSWD_t = CJSWD * hypsmooth(1.0 + TCJSW * delTemp - 1.0e-6, 1.0e-3);
    CJSWGS_t = CJSWGS * hypsmooth(1.0 + TCJSWG * delTemp - 1.0e-6, 1.0e-3);
    CJSWGD_t = CJSWGD * hypsmooth(1.0 + TCJSWG * delTemp - 1.0e-6, 1.0e-3);
    PBS_t = hypsmooth(PBS - TPB * delTemp - 0.01, 1.0e-3) + 0.01;
    PBD_t = hypsmooth(PBD - TPB * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWS_t = hypsmooth(PBSWS - TPBSW * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWD_t = hypsmooth(PBSWD - TPBSW * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWGS_t = hypsmooth(PBSWGS - TPBSWG * delTemp - 0.01, 1.0e-3) + 0.01;
    PBSWGD_t = hypsmooth(PBSWGD - TPBSWG * delTemp - 0.01, 1.0e-3) + 0.01;
    T0 = Eg0 / Vtm0 - Eg / Vtm;
    T1 = lln(TRatio);
    T3 = lexp((T0 + XTIS * T1) / NJS);
    JSS_t = JSS * T3;
    JSWS_t = JSWS * T3;
    JSWGS_t = JSWGS * T3;
    T3 = lexp((T0 + XTID * T1) / NJD);
    JSD_t = JSD * T3;
    JSWD_t = JSWD * T3;
    JSWGD_t = JSWGD * T3;
    JTSS_t = JTSS * lexp(Eg0 * XTSS * (TRatio - 1.0) / Vtm);
    JTSSWS_t = JTSSWS * lexp(Eg0 * XTSSWS * (TRatio - 1.0) / Vtm);
    JTSSWGS_t = JTSSWGS * (sqrt(JTWEFF / Weffcj) + 1.0) * lexp(Eg0 * XTSSWGS * (TRatio - 1) / Vtm);
    JTSD_t = JTSD * lexp(Eg0 * XTSD * (TRatio - 1.0) / Vtm);
    JTSSWD_t = JTSSWD * lexp(Eg0 * XTSSWD * (TRatio - 1.0) / Vtm);
    JTSSWGD_t = JTSSWGD * (sqrt(JTWEFF / Weffcj) + 1.0) * lexp(Eg0 * XTSSWGD * (TRatio - 1) / Vtm);

    // All NJT*'s smoothed to 0.01 to prevent divide by zero/negative values
    NJTS_t = hypsmooth(NJTS * (1.0 + TNJTS * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSW_t = hypsmooth(NJTSSW * (1.0 + TNJTSSW * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSWG_t = hypsmooth(NJTSSWG * (1.0 + TNJTSSWG * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSD_t = hypsmooth(NJTSD * (1.0 + TNJTSD * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSWD_t = hypsmooth(NJTSSWD * (1.0 + TNJTSSWD * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;
    NJTSSWGD_t = hypsmooth(NJTSSWGD * (1.0 + TNJTSSWGD * (TRatio - 1.0)) - 0.01, 1.0e-3) + 0.01;

    // Effective S/D junction area and perimeters
    BSIMBULKPAeffGeo(NF, GEOMOD, MINZ, Weffcj, DMCGeff, DMCIeff, DMDGeff, &temp_PSeff, &temp_PDeff, &temp_ASeff, &temp_ADeff);
    if (param_given(AS)) {
        ASeff = AS * WMLT * LMLT;
    } else {
        ASeff = temp_ASeff;
    }
    if (ASeff < 0.0) {
        // strobe("Warning: (instance %M) ASeff = %e is negative. Set to 0.0. ", ASeff);
        ASeff
            = 0.0;
    }
    if (param_given(AD)) {
        ADeff = AD * WMLT * LMLT;
    } else {
        ADeff = temp_ADeff;
    }
    if (ADeff < 0.0) {
        // strobe("Warning: (instance %M) ADeff = %e is negative. Set to 0.0. ", ADeff);
        ADeff
            = 0.0;
    }
    if (param_given(PS)) {
        if (PERMOD == 0) {
            // PS does not include gate-edge perimeters
            PSeff = PS * WMLT;
        } else {
            // PS includes gate-edge perimeters
            PSeff = fmax(PS * WMLT - Weffcj * NF, 0.0);
        }
    } else {
        PSeff = temp_PSeff;
        if (PSeff < 0.0) {
            // strobe("Warning: (instance %M) PSeff = %e is negative. Set to 0.0. ", PSeff);
            PSeff = 0.0;
        }
    }
    if (param_given(PD)) {
        if (PERMOD == 0) {
            // PD does not include gate-edge perimeters
            PDeff = PD * WMLT;
        } else {
            // PD includes gate-edge perimeters
            PDeff = fmax(PD * WMLT - Weffcj * NF, 0.0);
        }
    } else {
        PDeff = temp_PDeff;
        if (PDeff < 0.0) {
            // strobe("Warning: (instance %M) PDeff = %e is negative. Set to 0.0. ", PDeff);
            PDeff = 0.0;
        }
    }
    Isbs = ASeff * JSS_t + PSeff * JSWS_t + Weffcj * NF * JSWGS_t;
    if (Isbs > 0.0) {
        Nvtms = Vtm * NJS;
        XExpBVS = lexp(-BVS / Nvtms) * XJBVS;
        T2 = fmax(IJTHSFWD / Isbs, 10.0);
        Tb = 1.0 + T2 - XExpBVS;
        VjsmFwd = Nvtms * lln(0.5 * (Tb + sqrt(Tb * Tb + 4.0 * XExpBVS)));
        T0 = lexp(VjsmFwd / Nvtms);
        IVjsmFwd = Isbs * (T0 - XExpBVS / T0 + XExpBVS - 1.0);
        SslpFwd = Isbs * (T0 + XExpBVS / T0) / Nvtms;
        T2 = hypsmooth(IJTHSREV / Isbs - 10.0, 1.0e-3) + 10.0;
        VjsmRev = -BVS - Nvtms * lln((T2 - 1.0) / XJBVS);
        T1 = XJBVS * lexp(-(BVS + VjsmRev) / Nvtms);
        IVjsmRev = Isbs * (1.0 + T1);
        SslpRev = -Isbs * T1 / Nvtms;
    } else {
        Nvtms = 0.0;
        XExpBVS = 0.0;
        VjsmFwd = 0.0;
        IVjsmFwd = 0.0;
        SslpFwd = 0.0;
        VjsmRev = 0.0;
        IVjsmRev = 0.0;
        SslpRev = 0.0;
    }

    // Drain-side junction currents
    Isbd = ADeff * JSD_t + PDeff * JSWD_t + Weffcj * NF * JSWGD_t;
    if (Isbd > 0.0) {
        Nvtmd = Vtm * NJD;
        XExpBVD = lexp(-BVD / Nvtmd) * XJBVD;
        T2 = fmax(IJTHDFWD / Isbd, 10.0);
        Tb = 1.0 + T2 - XExpBVD;
        VjdmFwd = Nvtmd * lln(0.5 * (Tb + sqrt(Tb * Tb + 4.0 * XExpBVD)));
        T0 = lexp(VjdmFwd / Nvtmd);
        IVjdmFwd = Isbd * (T0 - XExpBVD / T0 + XExpBVD - 1.0);
        DslpFwd = Isbd * (T0 + XExpBVD / T0) / Nvtmd;
        T2 = hypsmooth(IJTHDREV / Isbd - 10.0, 1.0e-3) + 10.0;
        VjdmRev = -BVD - Nvtmd * lln((T2 - 1.0) / XJBVD);
        T1 = XJBVD * lexp(-(BVD + VjdmRev) / Nvtmd);
        IVjdmRev = Isbd * (1.0 + T1);
        DslpRev = -Isbd * T1 / Nvtmd;
    } else {
        Nvtmd = 0.0;
        XExpBVD = 0.0;
        VjdmFwd = 0.0;
        IVjdmFwd = 0.0;
        DslpFwd = 0.0;
        VjdmRev = 0.0;
        IVjdmRev = 0.0;
        DslpRev = 0.0;
    }

    // STI stress equations
    if ((SA > 0.0) && (SB > 0.0) && ((NF == 1.0) || ((NF > 1.0) && (SD > 0.0)))) {
        T0 = pow(Lnew, LLODKU0);
        W_tmp_stress = Wnew + WLOD;
        T1 = pow(W_tmp_stress, WLODKU0);
        tmp1_stress = LKU0 / T0 + WKU0 / T1 + PKU0 / (T0 * T1);
        kstress_u0 = 1.0 + tmp1_stress;
        T0 = pow(Lnew, LLODVTH);
        T1 = pow(W_tmp_stress, WLODVTH);
        tmp1_stress_vth = LKVTH0 / T0 + WKVTH0 / T1 + PKVTH0 / (T0 * T1);
        kstress_vth0 = 1.0 + tmp1_stress_vth;
        T0 = TRatio - 1.0;
        ku0_temp = kstress_u0 * (1.0 + TKU0 * T0) + 1.0e-9;
        for (i = 0; i < NF; i++) {
            T0 = 1.0 / NF / (SA + 0.5 * L_mult + i * (SD + L_mult));
            T1 = 1.0 / NF / (SB + 0.5 * L_mult + i * (SD + L_mult));
            Inv_sa = Inv_sa + T0;
            Inv_sb = Inv_sb + T1;
        }
        Inv_saref = 1.0 / (SAREF + 0.5 * L_mult);
        Inv_sbref = 1.0 / (SBREF + 0.5 * L_mult);
        Inv_odref = Inv_saref + Inv_sbref;
        rho_ref = (KU0 / ku0_temp) * Inv_odref;
        Inv_od = Inv_sa + Inv_sb;
        rho = (KU0 / ku0_temp) * Inv_od;
        mu0_mult = (1.0 + rho) / (1.0 + rho_ref);
        vsat_mult = (1.0 + rho * KVSAT) / (1.0 + rho_ref * KVSAT);
        vth0_stress = (KVTH0 / kstress_vth0) * (Inv_od - Inv_odref);
        k2_stress = (STK2 / pow(kstress_vth0, LODK2)) * (Inv_od - Inv_odref);
        eta_stress = (STETA0 / pow(kstress_vth0, LODETA0)) * (Inv_od - Inv_odref);
        U0_t = U0_t * mu0_mult;
        VSAT_t = VSAT_t * vsat_mult;
        K2_i = K2_i + k2_stress;
        ETA0_t = ETA0_t + eta_stress;
        if (EDGEFET == 1) {
            vth0_stress_EDGE = (KVTH0EDGE_i / kstress_vth0) * (Inv_od - Inv_odref);
            k2_stress_EDGE = (STK2EDGE_i / pow(kstress_vth0, LODK2)) * (Inv_od - Inv_odref);
            eta_stress_EDGE = (STETA0EDGE_i / pow(kstress_vth0, LODETA0)) * (Inv_od - Inv_odref);
        }
        K2EDGE_i = K2EDGE_i + k2_stress_EDGE;
        ETA0EDGE_i = ETA0EDGE_i + eta_stress_EDGE;
    } else {
        vth0_stress = 0.0;
        vth0_stress_EDGE = 0.0;
    }

    // Well proximity effect
    if (WPEMOD == 1) {
        Wdrn = W / NF;
        local_sca = SCA;
        local_scb = SCB;
        local_scc = SCC;
        if (!param_given(SCA) && !param_given(SCB) && !param_given(SCC)) {
            if (param_given(SC) && SC > 0.0) {
                T1 = SC + Wdrn;
                T2 = 1.0 / SCREF;
                local_sca = SCREF * SCREF / (SC * T1);
                local_scb = ((0.1 * SC + 0.01 * SCREF) * lexp(-10.0 * SC * T2) - (0.1 * T1 + 0.01 * SCREF) * lexp(-10.0 * T1 * T2)) / Wdrn;
                local_scc = ((0.05 * SC + 0.0025 * SCREF) * lexp(-20.0 * SC * T2) - (0.05 * T1 + 0.0025 * SCREF) * lexp(-20.0 * T1 * T2)) / Wdrn;
            } else {
                // STROBE("Warning: (Instance %M) No WPE as none of SCA, SCB, SCC, SC is given and/or SC not positive.");
            }
        }
    }
    vth0_well = KVTH0WE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    k2_well = K2WE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    vth0_well_edge = KVTH0EDGEWE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    k2_well_edge = K2EDGEWE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    mu_well = 1.0 + KU0WE_i * (local_sca + WEB * local_scb + WEC * local_scc);
    U0_t = U0_t * mu_well;
    K2_i = K2_i + k2_well;

    // Load terminal voltages
    Vg = devsign * V_gi_bi_;
    Vd = devsign * V_di_bi_;
    Vs = devsign * V_si_bi_;
    Vds = Vd - Vs;
    Vdcv = Vd;
    Vds_noswap = Vds;
    Vsb_noswap = Vs;
    Vdb_noswap = Vd;
    Vbs_jct = devsign * V_sbulk_si_;
    Vbd_jct = devsign * V_dbulk_di_;
    Vbd_jctcv = devsign * V_dbulk_di_;
    Vbd_ext = devsign * V_dbulk_ddbulk_;
    Vgd_noswap = Vg - Vd;
    Vgs_noswap = Vg - Vs;
    Vgd_ov_noswap = devsign * V_gm_di_;
    Vgs_ov_noswap = devsign * V_gm_si_;
    Vgd_ov_noswapcv = Vgd_ov_noswap;

    if (RDLCW != 0 && RDSMOD == 1 && HVCAP == 1 && HVMOD == 1) {
        Vdcv = Vd + devsign * (1.0 - RDLCWCV / RDLCW) * (V_di1_di_);
        Vbd_jctcv = Vbd_jct + Vd - Vdcv;
        Vgd_ov_noswapcv = Vgd_ov_noswap + Vd - Vdcv;
    }
    Vdcv_noswap = Vdcv;
    Vscv = devsign * V_si_bi_;

    // Terminal voltage conditioning
    // Source-drain interchange
    sigvds = 1.0;
    if (Vds < 0.0) {
        sigvds = -1.0;
        Vd = devsign * V_si_bi_;
        Vs = devsign * V_di_bi_;
        Vscv = Vdcv_noswap;
        Vdcv = devsign * V_si_bi_;
    }
    Vds = Vd - Vs;
    Vdscv = Vdcv - Vscv;

    T0 = AVDSX * Vdscv;
    T1 = ln_one_plus_exp(T0);
    Vdsx = ((2.0 / AVDSX) * T1) - Vdscv - ((2.0 / AVDSX) * log(2.0));
    Vbsxcv = -(Vscv + 0.5 * (Vdscv - Vdsx));

    T0 = AVDSX * Vds;
    T1 = ln_one_plus_exp(T0);
    Vdsx = ((2.0 / AVDSX) * T1) - Vds - ((2.0 / AVDSX) * log(2.0));
    Vbsx = -(Vs + 0.5 * (Vds - Vdsx));

    // Asymmetry model
    T0 = tanh(ASYMP * Vds_noswap / Vtm);
    wf = 0.5 + 0.5 * T0;
    wr = 1.0 - wf;
    if (ASYMMOD != 0) {
        CDSCD_a = CDSCDR_i * wr + CDSCD_i * wf;
        ETA0_a = ETA0R_t * wr + ETA0_t * wf;
        PDIBLC_a = PDIBLCR_i * wr + PDIBLC_i * wf;
        PCLM_a = PCLMR_i * wr + PCLM_i * wf;
        PSAT_a = PSATR_i * wr + PSAT_i * wf;
        VSAT_a = VSATR_t * wr + VSAT_t * wf;
        PTWG_a = PTWGR_t * wr + PTWG_t * wf;
        U0_a = U0R_t * wr + U0_t * wf;
        UA_a = UAR_t * wr + UA_t * wf;
        UC_a = UCR_t * wr + UC_t * wf;
        UD_a = UDR_t * wr + UD_t * wf;
        UCS_a = UCSR_t * wr + UCS_t * wf;
        ALPHA0_a = ALPHA0R_i * wr + ALPHA0_i * wf;
        BETA0_a = BETA0R_t * wr + BETA0_t * wf;
    } else {
        CDSCD_a = CDSCD_i;
        ETA0_a = ETA0_t;
        PDIBLC_a = PDIBLC_i;
        PCLM_a = PCLM_i;
        PSAT_a = PSAT_i;
        VSAT_a = VSAT_t;
        PTWG_a = PTWG_t;
        U0_a = U0_t;
        UA_a = UA_t;
        UC_a = UC_t;
        UD_a = UD_t;
        UCS_a = UCS_t;
        ALPHA0_a = ALPHA0_i;
        BETA0_a = BETA0_t;
    }

    // SCE, DIBL, SS degradation effects, Ref: BSIM4
    PhistVbs = Smooth(Phist - Vbsx, 0.05, 0.1);
    sqrtPhistVbs = sqrt(PhistVbs);
    Xdep = T1DEP * sqrtPhistVbs;
    Cdep = epssi / Xdep;
    cdsc = CIT_i + NFACTOR_t + CDSCD_a * Vdsx - CDSCB_i * Vbsx;
    T1 = 1.0 + cdsc / Cox;
    n = Smooth(T1, 1.0, 0.05);
    nVt = n * Vt;
    inv_nVt = 1.0 / nVt;

    // Vth shift for DIBL
    dVth_dibl = -(ETA0_a + ETAB_i * Vbsx) * Vdsx;
    dVth_dibl = Smooth2(dVth_dibl, 0.0, 5.0e-3);

    // Vth shift with temperature
    dvth_temp = (KT1_i + KT1L / Leff + KT2_i * Vbsx) * (pow(TRatio, KT1EXP) - 1.0);

    // Vth correction for pocket implants
    if (DVTP0_i > 0.0) {
        T0 = -DVTP1_i * Vdsx;
        if (T0 < -EXPL_THRESHOLD) {
            T2 = MIN_EXPL;
        } else {
            T2 = lexp(T0);
        }
        T3 = Leff + DVTP0_i * (1.0 + T2);
        dVth_ldop = -nVt * lln(Leff / T3);
    } else {
        dVth_ldop = 0.0;
    }
    T4 = DVTP5_i + DVTP2_i / pow(Leff, DVTP3_i);
    dVth_ldop = dVth_ldop - T4 * tanh(DVTP4_i * Vdsx);

    // Normalization of terminal and flatband voltage by nVt
    VFB_i = VFB_i + DELVTO;
    vg = Vg * inv_nVt;
    vs = Vs * inv_nVt;
    vfb = VFB_i * inv_nVt;

    // Compute dVth_VNUD with "first-order" and "second-order" body-bias effect
    dVth_VNUD = K1_i * (sqrtPhistVbs - sqrtPhist) - K2_i * Vbsx;
    Vth_shift = dVth_dibl + dVth_ldop + dVth_VNUD - dvth_temp + vth0_stress + vth0_well;
    vgfb = vg - vfb - Vth_shift * inv_nVt;

    // Threshold voltage for operating point information
    gam = sqrt(2.0 * P_Q * epssi * NDEP_i * inv_Vt) / Cox;
    q_vth = 0.5;
    T0 = hypsmooth((2.0 * phib + Vs * inv_Vt), 1.0e-3);
    nq = 1.0 + gam / (2.0 * sqrt(T0));
    psip_th = hypsmooth(
        (Vs * inv_Vt + 2.0 * phib + lln(q_vth) + 2.0 * q_vth + lln(2.0 * nq / gam * (2.0 * q_vth * nq / gam + 2.0 * sqrt(T0)))),
        1.0e-3);
    VTH = devsign * (VFB_i + (psip_th - Vs * inv_Vt) * Vt + Vt * gam * sqrt(psip_th) + Vth_shift);

    // Normalized body factor
    gam = sqrt(2.0 * P_Q * epssi * NDEP_i * inv_nVt) / Cox;
    inv_gam = 1.0 / gam;

    // psip: pinch-off voltage
    phib_n = phib / n;
    psip = PO_psip(vgfb, gam, 0.0, phib_n);

    // Normalized inversion charge at source } of channel
    qs = BSIM_q(psip, phib_n, vs, gam, 1.0);

    // Average charge-surface potential slope, Ref: Charge-based MOS
    // Transistor Modeling by C.Enz & E.Vittoz
    psipclamp = Smooth(psip, 1.0, 2.0);
    sqrtpsip = sqrt(psipclamp);

    // Source side surface potential
    psiavg = psip - 2.0 * qs;
    T0 = Smooth(psiavg, 1.0, 2.0);
    nq = 1.0 + gam / (sqrtpsip + sqrt(T0));

    // Drain saturation voltage
    EeffFactor = 1.0e-8 / (epsratio * TOXE);
    T0 = nVt * (vgfb - psip - 2.0 * qs * (nq - 1.0));
    qbs = Smooth(T0, 0.0, 0.1);

    // Source side qi and qb for Vdsat- normalized to Cox
    qis = 2.0 * nq * nVt * qs;
    Eeffs = EeffFactor * (qbs + eta_mu * qis);

    // Ref: BSIM4 mobility model
    T2 = pow(0.5 * (1.0 + (qis / qbs)), UCS_a);
    T3 = (UA_a + UC_a * Vbsx) * pow(Eeffs, EU_t) + UD_a / T2;
    T4 = 1.0 + T3;
    Dmobs = Smooth(T4, 1.0, 0.0015);
    WeffWRFactor = 1.0 / (pow(Weff * 1.0e6, WR_i) * NF);

    if (RDSMOD == 1) {
        Rdss = 0.0;
    } else {
        T0 = 1.0 + PRWG_i * qis;
        T1 = PRWB_i * (sqrtPhistVbs - sqrtPhist);
        T2 = 1.0 / T0 + T1;
        T3 = T2 + sqrt(T2 * T2 + 0.01);
        if (RDSMOD == 0) {
            Rdss = (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF * rdstemp;
        } else {
            Rdss = (RSourceGeo + (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF + RDrainGeo) * rdstemp;
        }
    }
    T0 = pow(Dmobs, 1.0 / PSAT_a);
    T11 = PSATB_i * Vbsx;
    T12 = sqrt(0.1 + T11 * T11);
    T1 = 0.5 * (1 - T11 + sqrt((1 - T11) * (1 - T11) + T12));
    T2 = 10.0 * PSATX * qs * T1 / (10.0 * PSATX + qs * T1);
    if (PTWG_a < 0.0) {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 / (1.0 - PTWG_a * T2));
    } else {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 + PTWG_a * T2);
    }

    // qdsat for external Rds
    if (Rdss > 0.0) {
        // Accurate qdsat derived from consistent I-V
        T11 = Weff * 2.0 * nq * Cox * nVt * VSAT_a;
        T12 = T11 * LambdaC * Rdss / (2.0 * nVt);
        T0 = 0.5 * LambdaC * (qs * qs + qs) / (1.0 + 0.5 * LambdaC * (1.0 + qs));
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 + T12 * T0 * (qs + T0 + 1.0) - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + T12 * (qs + 2.0 * T0 + 1.0) + LambdaC * (2.0 * T0 + 1.0);
        T0 = T0 - T4 / T6;
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 + T12 * T0 * (qs + T0 + 1.0) - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + T12 * (qs + 2.0 * T0 + 1.0) + LambdaC * (2.0 * T0 + 1.0);
        qdsat = T0 - T4 / T6;
    } else {
        // Accurate qdsat derived from consistent I-V
        T0 = 0.5 * LambdaC * (qs * qs + qs) / (1.0 + 0.5 * LambdaC * (1.0 + qs));
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + LambdaC * (2.0 * T0 + 1.0);
        T0 = T0 - (T4 / T6);
        T1 = 2.0 * LambdaC * (qs - T0);
        T2 = sqrt(1.0 + T1 * T1);
        if (T1 != 0.0) {
            ln_T1_T2 = asinh(T1);
            T3 = T2 + (1.0 / T1) * ln_T1_T2;
        } else {
            T3 = T2 + (1.0 / T2);
        }
        T4 = T0 * T3 - LambdaC * ((qs * qs + qs) - (T0 * T0 + T0));
        if (T1 != 0.0) {
            T5 = -2.0 * LambdaC * (T1 * T2 - ln_T1_T2) / (T1 * T1);
        } else {
            T5 = -2.0 * LambdaC * (T1 / T2);
        }
        T6 = T0 * T5 + T3 + LambdaC * (2.0 * T0 + 1.0);
        qdsat = T0 - (T4 / T6);
        // qdsat for internal Rds, Ref: BSIM4
    }
    vdsat = psip - 2.0 * phib_n - (2.0 * qdsat + lln((qdsat * 2.0 * nq * inv_gam) * ((qdsat * 2.0 * nq * inv_gam) + (gam / (nq - 1.0)))));
    Vdsat = vdsat * nVt;

    // Normalized charge qdeff at drain } of channel
    // Vdssat clamped to avoid negative values during transient simulation

    if (A0 == 0.0 && AGS == 0.0) {
        AbulkIV = 1.0;
    } else {
        T1 = Leff / (Leff + sqrt(XJ_i * Xdep));
        AbulkIV = 1.0 + (A0 * T1 - AGS * T1 * pow(qs, AGS1) * nVt) / (1.0 + KETA * Vbsx);
        AbulkIV = Smooth(AbulkIV, 0.1, 0.0005);
    }
    Vdssat = Smooth(Vdsat - Vs, 0.0, 1.0e-3);
    Vdssat = Vdssat / AbulkIV;
    T7 = pow((Vds / Vdssat) + 1e-6, 1.0 / DELTA_t);
    T8 = pow(1.0 + T7, -DELTA_t);
    Vdseff = Vds * T8;
    vdeff = (Vdseff + Vs) * inv_nVt;
    qdeff = BSIM_q(psip, phib_n, vdeff, gam, 1.0);

    // Reevaluation of nq to include qdeff
    psiavg = psip - qs - qdeff - 1.0;
    T0 = Smooth(psiavg, 1.0, 2.0);
    T2 = sqrt(T0);
    nq = 1.0 + gam / (sqrtpsip + T2);

    // Inversion and bulk charge
    DQSD2 = (qs - qdeff) * (qs - qdeff);
    T0 = 1.0 / (1.0 + qs + qdeff);
    T1 = DQSD2 * T0;
    Qb = vgfb - psip - (nq - 1.0) * (qs + qdeff + ONE_THIRD * T1);
    T2 = ONE_THIRD * nq;
    T3 = T1 * T0;
    Qs = T2 * (2.0 * qs + qdeff + 0.5 * (1.0 + 0.8 * qs + 1.2 * qdeff) * T3);
    Qd = T2 * (qs + 2.0 * qdeff + 0.5 * (1.0 + 1.2 * qs + 0.8 * qdeff) * T3);

    // Mobility degradation, Ref: BSIM4
    // Average charges (qba and qia) - normalized to Cox
    qba = Smooth(nVt * Qb, 0.0, 0.1);
    qia = nVt * (Qs + Qd);

    Eeffm = EeffFactor * (qba + eta_mu * qia);
    T2 = pow(0.5 * (1.0 + (qia / qba)), UCS_a);
    T3 = (UA_a + UC_a * Vbsx) * pow(Eeffm, EU_t) + UD_a / T2;
    T4 = 1.0 + T3;
    Dmob = Smooth(T4, 1.0, 0.0015);

    // Output conductance
    Esat = 2.0 * VSAT_a / (U0_a / Dmob);
    EsatL = Esat * Leff;
    if (PVAG_i > 0.0) {
        PVAGfactor = 1.0 + PVAG_i * qia / EsatL;
    } else {
        PVAGfactor = 1.0 / (1.0 - PVAG_i * qia / EsatL);
    }

    // Output conductance due to DIBL, Ref: BSIM4
    DIBLfactor = PDIBLC_a;
    diffVds = Vds - Vdseff;
    Vgst2Vtm = qia + 2.0 * nVt;
    if (DIBLfactor > 0.0) {
        T3 = Vgst2Vtm / (Vdssat + Vgst2Vtm);
        T4 = hypsmooth((1.0 + PDIBLCB_i * Vbsx), 1.0e-3);
        T5 = 1.0 / T4;
        VaDIBL = Vgst2Vtm / DIBLfactor * T3 * PVAGfactor * T5;
        Moc = 1.0 + diffVds / VaDIBL;
    } else {
        Moc = 1.0;
    }

    // Degradation factor due to pocket implants, Ref: BSIM4
    if (FPROUT_i <= 0.0) {
        Fp = 1.0;
    } else {
        T9 = FPROUT_i * sqrt(Leff) / Vgst2Vtm;
        Fp = 1.0 / (1.0 + T9);
    }

    // Channel length modulation, Ref: BSIM4
    Vasat = Vdssat + EsatL;
    if (PCLM_a > 0.0) {
        if (PCLMG < 0.0) {
            T1 = PCLM_a / (1.0 - PCLMG * qia / EsatL) / Fp;
        } else {
            T1 = PCLM_a * (1.0 + PCLMG * qia / EsatL) / Fp;
        }
        MdL = 1.0 + T1 * lln(1.0 + diffVds / T1 / Vasat);
    } else {
        if (PCLMG < 0.0) {
            T1 = PCLM_a / (1.0 - PCLMG * qia / EsatL) / Fp;
        } else {
            T1 = PCLM_a * (1.0 + PCLMG * qia / EsatL) / Fp;
        }
        MdL = 1.0 + T1;
    }
    Moc = Moc * MdL;

    // Calculate Va_DITS, Ref: BSIM4
    T1 = lexp(PDITSD_i * Vds);
    if (PDITS_i > 0.0) {
        T2 = 1.0 + PDITSL * Leff;
        VaDITS = (1.0 + T2 * T1) / PDITS_i;
        VaDITS = VaDITS * Fp;
    } else {
        VaDITS = MAX_EXPL;
    }
    T4 = diffVds / VaDITS;
    T0 = 1.0 + T4;
    Moc = Moc * T0;

    // Calculate Va_SCBE, Ref: BSIM4
    if (PSCBE2_i > 0.0) {
        if (diffVds > PSCBE1_i * litl / EXPL_THRESHOLD) {
            T0 = PSCBE1_i * litl / diffVds;
            VaSCBE = Leff * lexp(T0) / PSCBE2_i;
        } else {
            VaSCBE = MAX_EXPL * Leff / PSCBE2_i;
        }
    } else {
        VaSCBE = MAX_EXPL;
    }
    Mscbe = 1.0 + (diffVds / VaSCBE);
    Moc = Moc * Mscbe;

    // Velocity saturation
    T0 = pow(Dmob, 1.0 / PSAT_a);
    T11 = PSATB_i * Vbsx;
    T12 = sqrt(0.1 + T11 * T11);
    T1 = 0.5 * (1 - T11 + sqrt((1 - T11) * (1 - T11) + T12));
    T2 = 10.0 * PSATX * qia * T1 / (10.0 * PSATX + qia * T1);
    if (PTWG_a < 0.0) {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 / (1.0 - PTWG_a * T2));
    } else {
        LambdaC = 2.0 * ((U0_a / T0) * nVt / (VSAT_a * Leff)) * (1.0 + PTWG_a * T2);
    }
    T1 = 2.0 * LambdaC * (qs - qdeff);
    T2 = sqrt(1.0 + T1 * T1);
    if (T1 != 0.0) {
        Dvsat = 0.5 * (T2 + (1.0 / T1) * asinh(T1));
    } else {
        Dvsat = 0.5 * (T2 + (1.0 / T2));
    }
    Dptwg = Dvsat;

    // S/D series resistances, Ref: BSIM4
    Rsource = 0.0;
    Rdrain = 0.0;
    if (RDSMOD == 1) {
        Rdsi = 0.0;
        Dr = 1.0;
        // Rs (Source side resistance for all fingers)
        Vs1 = devsign * V_si1_bi_;
        Vgs1_noswap = Vg - Vs1;
        T2 = Vgs1_noswap - Vfbsdr;
        T3 = sqrt(T2 * T2 + 0.01);
        Vgs_eff = 0.5 * (T2 + T3);
        T5 = 1.0 + PRWG_i * Vgs_eff;
        Vsb1_noswap = Vs1;
        T6 = (1.0 / T5) + PRWB_i * Vsb1_noswap;
        T4 = 0.5 * (T6 + sqrt(T6 * T6 + 0.01));
        Rsource = rdstemp * (RSourceGeo + (RSWMIN_i + RSW_i * T4) * WeffWRFactor);
        // Rd (Drain side resistance for all fingers)
        Vd1 = devsign * V_di1_bi_;
        Vgd1_noswap = Vg - Vd1;
        T2 = Vgd1_noswap - Vfbsdr;
        T3 = sqrt(T2 * T2 + 0.01);
        Vgd_eff = 0.5 * (T2 + T3);
        T5 = 1.0 + PRWG_i * Vgd_eff;
        Vdb1_noswap = Vd1;
        T6 = (1.0 / T5) + PRWB_i * Vdb1_noswap;
        T4 = 0.5 * (T6 + sqrt(T6 * T6 + 0.01));
        Rdrain = rdstemp * (RDrainGeo + (RDWMIN_i + RDW_i * T4) * WeffWRFactor);
    } else {
        // Ref: (1) BSIM4 (2) "Operation and Modeling of the MOS
        // Transistor " by Yannis Tsividis
        T0 = 1.0 + PRWG_i * qia;
        T1 = PRWB_i * (sqrtPhistVbs - sqrtPhist);
        T2 = 1.0 / T0 + T1;
        T3 = 0.5 * (T2 + sqrt(T2 * T2 + 0.01));
        Rdsi = rdstemp * (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF;
        Rdrain = RDrainGeo;
        Rsource = RSourceGeo;
        Dr = 1.0 + U0_a / (Dvsat * Dmob) * Cox * Weff / Leff * qia * Rdsi;
        if (RDSMOD == 2) {
            Rdsi = rdstemp * (RSourceGeo + (RDSWMIN_i + RDSW_i * T3) * WeffWRFactor * NF + RDrainGeo);
            Rdrain = 0.0;
            Rsource = 0.0;
            Dr = 1.0 + U0_a / (Dvsat * Dmob) * Cox * Weff / Leff * qia * Rdsi;
        }
    }

    // Non-saturation effect
    T0 = A1_t + A2_t / (qia + 2.0 * n * Vtm);
    DQSD = qs - qdeff;
    T1 = T0 * DQSD * DQSD;
    T2 = T1 + 1.0 - 0.001;
    T3 = -1.0 + 0.5 * (T2 + sqrt(T2 * T2 + 0.004));
    Nsat = 0.5 * (1.0 + sqrt(1.0 + T3));
    Nsat = Smooth2(Nsat, 1.0, 0.01);

    // MNUD model to enhance Id-Vd fitting flexibility
    T0 = (qs + qdeff);
    T1 = (qs - qdeff);
    T2 = T1 / (T0 + M0_t);
    T3 = K0_t * T2 * T2;
    Mnud = 1.0 + T3;

    // MNUD1 to enhance the fitting flexibility for the gm/Id - similar approach used in BSIM - CMG
    T9 = C0_t / (fmax(0, C0SI_t + C0SISAT_t * T1 * T1) * T0 + 2.0 * n * Vtm);
    Mnud1 = lexp(-T9);
    Dtot = Dmob * Dvsat * Dr;

    // Effective mobility including mobility degradation
    ueff = U0_a / Dtot;

    // I-V
    ids = 2.0 * NF * nq * ueff * Weff / Leff * Cox * nVt * nVt * ((qs - qdeff) * (1.0 + qs + qdeff)) * Moc / Nsat * Mnud * Mnud1;
    ids = ids * IDS0MULT;

    // High-voltage model begins: Ref. - Harshit Agarwal et.al., IEEE TED vol.66, issue 10, pp.4258, 2019

    if (RDSMOD == 1 && HVMOD == 1) {
        vbi_drift = Vt * log(NDEP_i * NDR / pow(ni, 2.0));
        if ((SHMOD != 0.0) && (RTH0 > 0.0) && (Weff_SH > 0.0)) {
            vbi_drift = Vt * sqrt(vbi_drift * vbi_drift + 1.0e-6);
        }
        T4 = 1.0 - PDRWB * Vsb_noswap;
        T4 = Smooth(T4, 0.0, 1.0e-3);
        T1 = qs - PTWGHV1;
        T1 = Smooth(T1, 0.1, 2.0);
        T2 = 10.0 * PSATXHV * T1 / (10.0 * PSATXHV + T1);
        vdrift_eff = VDRIFT_t * (1.0 + PTWGHV * T2);
        T11 = NF * Weff * P_Q * vdrift_eff;
        if (RDLCW != 0) {
            Vdi1_abs = abs(V_di1_di_);
            if (GADRIFT == 0) {
                T9 = 1.0;
            } else {
                T10 = Smooth(Vdi1_abs - RDVDS, 0, 0.5);
                T9 = 1.0 + T10 * GADRIFT;
            }
            if (CMD1 != 0 && RBODYMOD != 2) {
                // strobe("Warning: Enable RBODYMOD=2");
            }
            if ((IIMOD != 0) && (CMD1 > 0)) {
                Vb_cm = sqrt(V_bi_b_ * V_bi_b_ + pow(10, 2 * (-3 - log(CMD1)) / CMD2));
                idrift_sat_d = T11 * NDRIFTD * T9 * (1 + CMD1 * pow(Vb_cm, CMD2));
            } else {
                idrift_sat_d = T11 * NDRIFTD * T9;
            }
            T2 = 1.0 + Vsb_noswap / vbi_drift;
            T2 = Smooth(T2, 0.0, 0.05);
            T6 = (1.0 - DRB1 * (sqrt(T2) - 1.0) - DRB2 * Vsb_noswap);
            T6 = Smooth(T6, 0.0, 0.05);
            idrift_sat_d = T6 * idrift_sat_d;
            T7 = rdstemphv * RDLCW * WeffWRFactor * T4;
            Vdrift_sat_d = idrift_sat_d * T7;
            delta_hv = pow(Vdi1_abs, 4 - MDRIFT) / (pow(Vdi1_abs, 4 - MDRIFT) + HVFACTOR * pow(Vdrift_sat_d, 4 - MDRIFT));
            T5 = pow(delta_hv, 1.0 / MDRIFT);
            T8 = T5 * Vdi1_abs / Vdrift_sat_d;
            T8 = Smooth(T8, 0.0, 1.0e-3);
            rdrift_d = T7 * pow(1.0 + pow(T8, MDRIFT), 1.0 / MDRIFT);
        }
        if (RSLCW != 0) {
            Vsi1_abs = abs(V_si_si1_);
            if (CMS1 != 0 && RBODYMOD != 2) {
                // strobe("Warning: Enable RBODYMOD=2");
            }
            if ((IIMOD != 0) && (CMS1 > 0)) {
                Vb_cm = sqrt(V_bi_b_ * V_bi_b_ + pow(10, 2 * (-3 - log(CMS1)) / CMS2));
                idrift_sat_s = T11 * NDRIFTS * (1 + CMS1 * pow(Vb_cm, CMS2));
            } else {
                idrift_sat_s = T11 * NDRIFTS;
            }
            T2 = 1.0 + Vsb_noswap / vbi_drift;
            T2 = Smooth(T2, 0.0, 0.05);
            T6 = (1.0 - DRB1 * (sqrt(T2) - 1.0) - DRB2 * Vsb_noswap);
            T6 = Smooth(T6, 0.0, 0.05);
            idrift_sat_s = T6 * idrift_sat_s;
            T7 = rdstemphv * RSLCW * WeffWRFactor * T4;
            Vdrift_sat_s = idrift_sat_s * T7;
            delta_hv = pow(Vsi1_abs, 4 - MDRIFT) / (pow(Vsi1_abs, 4 - MDRIFT) + HVFACTOR * pow(Vdrift_sat_s, 4 - MDRIFT));
            T5 = pow(delta_hv, 1.0 / MDRIFT);
            T8 = T5 * Vsi1_abs / Vdrift_sat_s;
            T8 = Smooth(T8, 0.0, 1.0e-3);
            rdrift_s = T7 * pow(1.0 + pow(T8, MDRIFT), 1.0 / MDRIFT);
        }
        if (RDLCW != 0 && RSLCW != 0) {
            T5 = sigvds * ids / fmin(idrift_sat_d, idrift_sat_s);
            T5 = Smooth2(T5, 1.0, DSMOOTH);
            T5 = T5 + 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) - 0.5 - 0.25 * DSMOOTH;
            T5 = Smooth(T5, -1.0, DSMOOTH);
            T5 = T5 - 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) + 0.5;
            ids = sigvds * fmin(idrift_sat_d, idrift_sat_s) * T5;
        } else {
            if (RDLCW != 0) {
                T5 = sigvds * ids / idrift_sat_d;
                T5 = Smooth2(T5, 1.0, DSMOOTH);
                T5 = T5 + 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) - 0.5 - 0.25 * DSMOOTH;
                T5 = Smooth(T5, -1.0, DSMOOTH);
                T5 = T5 - 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) + 0.5;
                ids = sigvds * idrift_sat_d * T5;
            }
            if (RSLCW != 0) {
                T5 = sigvds * ids / idrift_sat_s;
                T5 = Smooth2(T5, 1.0, DSMOOTH);
                T5 = T5 + 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) - 0.5 - 0.25 * DSMOOTH;
                T5 = Smooth(T5, -1.0, DSMOOTH);
                T5 = T5 - 0.5 * sqrt(1.0 * 1.0 + 0.25 * DSMOOTH * DSMOOTH) + 0.5;
                ids = sigvds * idrift_sat_s * T5;
            }
        }
    }
    IDRIFTSATD = MULT_I * idrift_sat_d;

    QIOV = 0;
    QBOV = 0;
    QIOVS = 0;
    QBOVS = 0;

    // CV calculations for HVMOD
    if (RDSMOD == 1 && HVCAP == 1 && HVMOD == 1) {
        vgfbdrift = -Vgd_ov_noswapcv - VFBOV;
        vgfbdrift = vgfbdrift / Vt;
        gamhv = sqrt(2.0 * P_Q * epssi * NDR * inv_Vt) / Cox;
        phibHV = lln(NDR / ni);
        psip_k = PO_psip(vgfbdrift, gamhv, 0, phibHV);
        q_k = BSIM_q(psip_k, phibHV, Vdcv_noswap / Vt, gamhv, 1.0);

        // calculate nq for the drift region
        psipclamp_hv = Smooth(psip_k, 1.0, 2.0);
        sqrtpsip_k = sqrt(psipclamp_hv);
        psiavg_hv = psip_k - 2.0 * q_k;
        T0 = Smooth(psiavg_hv, 1.0, 2.0);
        nq_hv = 1.0 + gamhv / (sqrtpsip_k + sqrt(T0));
        psi_k = psip_k - 2 * q_k;

        // contribution due to accumulation of the overlap region
        QBOV = NF * Wact * LOVER * P_EPS0 * EPSROX / BSIMBULKTOXP * Vt * (vgfbdrift - psi_k - 2 * nq_hv * q_k);

        // contribution due to inversion of the overlap region
        if (SLHV > 0) {
            T1 = 1 + q_k / SLHV1;
            T2 = SLHV * 1.9e-9 / T1;
            T0 = 3.9 * P_EPS0 / (BSIMBULKTOXP * 3.9 / EPSROX + T2 / epsratio);
        } else {
            T0 = P_EPS0 * EPSROX / BSIMBULKTOXP;
        }
        QIOV = NF * Wact * LOVERACC * 2 * nq_hv * Vt * T0 * q_k;

        // For symmetric device, adding contribution of the source side drift region

        if (HVCAPS == 1) {
            vgfbdrift = -devsign * V_gm_si_ - VFBOV;
            vgfbdrift = vgfbdrift / Vt;
            psip_k = PO_psip(vgfbdrift, gamhv, 0, phibHV);
            q_k = BSIM_q(psip_k, phibHV, devsign * V_si_bi_ / Vt, gamhv, 1.0);

            psipclamp_hv = Smooth(psip_k, 1.0, 2.0);
            sqrtpsip_k = sqrt(psipclamp_hv);
            psiavg_hv = psip_k - 2.0 * q_k;
            T0 = Smooth(psiavg_hv, 1.0, 2.0);
            nq_hv = 1.0 + gamhv / (sqrtpsip_k + sqrt(T0));
            psi_k = psip_k - 2 * q_k;

            QBOVS = NF * Wact * LOVER * P_EPS0 * EPSROX / BSIMBULKTOXP * Vt * (vgfbdrift - psi_k - 2 * nq_hv * q_k);

            if (SLHV > 0) {
                T1 = 1 + q_k / SLHV1;
                T2 = SLHV * 1.9e-9 / T1;
                T0 = 3.9 * P_EPS0 / (BSIMBULKTOXP * 3.9 / EPSROX + T2 / epsratio);
            } else {
                T0 = P_EPS0 * EPSROX / BSIMBULKTOXP;
            }
            QIOVS = NF * Wact * LOVERACC * 2 * nq_hv * Vt * T0 * q_k;
        }
    }

    Gcrg = 0.0;
    if (RGATEMOD > 1) {
        idsovvds = ueff * Weff / Leff * Cox * qia;
        T9 = XRCRG2 * Vt;
        T0 = T9 * ueff * Weff / Leff * Cox;
        Gcrg = XRCRG1 * NF * (T0 + idsovvds);
        if (RGATEMOD == 2) {
            Rgeltd = 1.0 / Grgeltd;
            if (Rgeltd < minr) {
                Rgeltd = minr;
                Grgeltd = 1.0 / Rgeltd;
            }
            T11 = Grgeltd + Gcrg;
            Gcrg = Grgeltd * Gcrg / T11;
        }
    }

    // Impact ionization currents, Ref: BSIM4
    if (HVMOD == 0) {
        if ((ALPHA0_a <= 0.0) || (BETA0_a <= 0.0)) {
            Iii = 0.0;
        } else if (diffVds > BETA0_a / EXPL_THRESHOLD) {
            T1 = -BETA0_a / diffVds;
            Iii = ALPHA0_a * diffVds * ids * lexp(T1) / Mscbe;
        } else {
            Iii = ALPHA0_a * diffVds * ids * MIN_EXPL / Mscbe;
        }
    } else if (HVMOD == 1) {
        Vdssatii = (1.0 + BETA1_i * Vds) * Vdssat;
        T7 = pow((Vds / Vdssatii) + 1.0e-6, 1.0 / DELTA_t);
        T8 = pow(1.0 + T7, -DELTA_t);
        Vdseffii = Vds * T8;
        diffVdsii = Vds - Vdseffii;
        diffVdsii = Smooth(diffVdsii, 0.0, 1.0e-3);
        BETA0_eff = 0.5 * BETA0_a * (1.0 + pow(Vdseffii, BETA2_i));
        T1 = 1.0 + ALPHA4 * lexp(ALPHA3 * Vdsx);
        ALPHA0_eff = ALPHA0_a / T1;
        T2 = ALPHA0_eff * (1.0 + ALPHA1 * Vbsx + ALPHA2 * Vbsx * Vbsx);
        ALPHA0_eff = Smooth(T2, 0.0, 1.0e-12);
        if ((ALPHA0_a <= 0.0) || (BETA0_a <= 0.0)) {
            Iii = 0.0;
        } else if (diffVdsii > BETA0_eff / EXPL_THRESHOLD) {
            T1 = -BETA0_eff / pow(diffVdsii, BETA3);
            Iii = ALPHA0_eff * diffVdsii * ids * lexp(T1) / Mscbe;
        } else {
            Iii = ALPHA0_eff * diffVdsii * ids * MIN_EXPL / Mscbe;
        }
    }
    // Secondary impact ionization in the drift region
    if (HVMOD == 1 && IIMOD == 1) {
        T1 = qs - PTWGHV1II;
        T1 = Smooth(T1, 0.1, 2.0);
        T2 = 10.0 * PSATXHVII * T1 / (10.0 * PSATXHVII + T1);
        vdrift_eff = VDRIFT_t * (1.0 + PTWGHVII * T2);
        Ntot = DRII1 * ids / (NF * Weff * P_Q * vdrift_eff);
        Nextra = Ntot / NDRIFTD - 1.0;
        Nextra = Smooth(Nextra, 0.0, DELTAII);
        Nextra = NDRIFTD * Nextra;
        if (CMD1 > 0) {
            T2 = Smooth(devsign * V_d_s_ - DRII3 * Vdseffii - DRII2 - CMD1 * pow(Vb_cm, DRII4), 0.0, 0.05);
        } else {
            T2 = Smooth(devsign * V_d_s_ - DRII3 * Vdseffii - DRII2, 0.0, 0.05);
        }
        T3 = 2.0 * P_Q / (EPSRSUB * P_EPS0) * Nextra;
        T3 = pow(T3 * T2, 0.5);
        T4 = ALPHADR1 * Vbsx + ALPHADR2 * Vbsx * Vbsx;
        T5 = ALPHADR3 * T2 + ALPHADR4 * pow(T2, DREXP);
        T6 = ALPHADR * (1.0 + T4 + T5);
        ALPHADR_eff = Smooth(T6, 0.0, 1.0e-12);
        if (T3 > BETADR / EXPL_THRESHOLD) {
            T1 = -BETADR / T3;
            IsubDR = ALPHADR_eff * T3 * ids * lexp(T1);
        } else {
            IsubDR = ALPHADR_eff * T3 * ids * MIN_EXPL;
        }
    }

    ISUB = Iii * MULT_I * devsign;

    // Gate currents, Ref: BSIM4
    igbinv = 0.0;
    igbacc = 0.0;
    igb = 0.0;
    igcs = 0.0;
    igcd = 0.0;
    igs = 0.0;
    igd = 0.0;

    if ((IGCMOD != 0) || (IGBMOD != 0)) {
        Voxm = nVt * (vgfb - psip + qs + qdeff);
        T1 = sqrt(Voxm * Voxm + 1.0e-4);
        Voxmacc = 0.5 * (-Voxm + T1);
        Voxminv = 0.5 * (Voxm + T1);
        // Igbinv
        if (IGBMOD != 0) {
            T1 = Voxm / NIGBACC_i / Vt;
            Vaux_Igbacc = NIGBACC_i * Vt * ln_one_plus_exp(-T1);
            T2 = AIGBACC_i - BIGBACC_i * Voxmacc;
            T3 = 1.0 + CIGBACC_i * Voxmacc;
            T4 = -7.45669e11 * TOXE * T2 * T3;
            T5 = lexp(T4);
            T6 = 4.97232e-7;
            igbacc = NF * Weff * Leff * T6 * ToxRatio * Vg * Vaux_Igbacc * T5;
            igbacc = igbacc * igtemp;
            T1 = (Voxm - EIGBINV_i) / NIGBINV_i / Vt;
            Vaux_Igbinv = NIGBINV_i * Vt * ln_one_plus_exp(T1);
            T2 = AIGBINV_i - BIGBINV_i * Voxminv;
            T3 = 1.0 + CIGBINV_i * Voxminv;
            T4 = -9.82222e11 * TOXE * T2 * T3;
            T5 = lexp(T4);
            T6 = 3.75956e-7;
            igbinv = NF * Weff * Leff * T6 * ToxRatio * Vg * Vaux_Igbinv * T5;
            igbinv = igbinv * igtemp;
            igb = igbacc + igbinv;
        }
        if (IGCMOD != 0) {
            // Igcinv
            T1 = AIGC_i - BIGC_i * Voxminv;
            T2 = 1.0 + CIGC_i * Voxminv;
            T3 = Bechvb * T1 * T2;
            T4 = nq * nVt * (qs + qdeff) * lexp(T3);
            igc0 = NF * Aechvb * T4 * (Vg + 0.5 * Vdsx - 0.5 * (Vs + Vd)) * igtemp;
            // Gate-current partitioning
            Vdseffx = sqrt(Vdseff * Vdseff + 0.01) - 0.1;
            T1 = PIGCD_i * Vdseffx;
            T1_exp = lexp(-T1);
            T3 = T1 + T1_exp - 1.0 + 1.0e-4;
            T4 = 1.0 - (T1 + 1.0) * T1_exp + 1.0e-4;
            T5 = T1 * T1 + 2.0e-4;
            if (sigvds > 0) {
                igcd = igc0 * T4 / T5;
                igcs = igc0 * T3 / T5;
            } else {
                igcs = igc0 * T4 / T5;
                igcd = igc0 * T3 / T5;
            }
            // Igs
            T2 = Vgs_noswap - Vfbsdr;
            Vgs_eff = sqrt(T2 * T2 + 1.0e-4);
            if (IGCLAMP == 1) {
                T1 = hypsmooth((AIGS_i - BIGS_i * Vgs_eff), 1.0e-6);
                if (CIGS_i < 0.01) {
                    CIGS_i = 0.01;
                }
            } else {
                T1 = AIGS_i - BIGS_i * Vgs_eff;
            }
            T2 = 1.0 + CIGS_i * Vgs_eff;
            T3 = BechvbEdge * T1 * T2;
            T4 = lexp(T3);
            igs_mult = igtemp * NF * AechvbEdge * DLCIG_i;
            igs = igs_mult * Vgs_noswap * Vgs_eff * T4;
            // Igd
            T2 = Vgd_noswap - Vfbsdr;
            Vgd_eff = sqrt(T2 * T2 + 1.0e-4);
            if (IGCLAMP == 1) {
                T1 = hypsmooth((AIGD_i - BIGD_i * Vgd_eff), 1.0e-6);
                if (CIGD_i < 0.01) {
                    CIGD_i = 0.01;
                }
            } else {
                T1 = AIGD_i - BIGD_i * Vgd_eff;
            }
            T2 = 1.0 + CIGD_i * Vgd_eff;
            T3 = BechvbEdge * T1 * T2;
            T4 = lexp(T3);
            igd_mult = igtemp * NF * AechvbEdge * DLCIGD_i;
            igd = igd_mult * Vgd_noswap * Vgd_eff * T4;
        }
    }
    IGS = devsign * MULT_I * igs;
    IGD = devsign * MULT_I * igd;
    IGB = devsign * MULT_I * igb;
    IGCS = devsign * MULT_I * igcs;
    IGCD = devsign * MULT_I * igcd;

    // GIDL and GISL currents, Ref: BSIM4
    igisl = 0.0;
    igidl = 0.0;
    if (GIDLMOD != 0) {
        T0 = epsratio * TOXE;
        // GIDL
        if ((AGIDL_i <= 0.0) || (BGIDL_t <= 0.0) || (CGIDL_i < 0.0)) {
            T6 = 0.0;
        } else {
            T1 = (-Vgd_noswap - EGIDL_i + Vfbsdr) / T0;
            T1 = hypsmooth(T1, 1.0e-2);
            T2 = BGIDL_t / (T1 + 1.0e-3);
            if (CGIDL_i != 0.0) {
                T3 = Vdb_noswap * Vdb_noswap * Vdb_noswap;
                T4 = CGIDL_i + abs(T3) + 1.0e-4;
                T5 = hypsmooth(T3 / T4, 1.0e-6) - 1.0e-6;
            } else {
                T5 = 1.0;
            }
            T6 = AGIDL_i * Weff * T1 * lexp(-T2) * T5;
        }
        igidl = T6;
        // GISL
        if ((AGISL_i <= 0.0) || (BGISL_t <= 0.0) || (CGISL_i < 0.0)) {
            T6 = 0.0;
        } else {
            T1 = (-Vgs_noswap - EGISL_i + Vfbsdr) / T0;
            T1 = hypsmooth(T1, 1.0e-2);
            T2 = BGISL_t / (T1 + 1.0e-3);
            if (CGISL_i != 0.0) {
                T3 = Vsb_noswap * Vsb_noswap * Vsb_noswap;
                T4 = CGISL_i + abs(T3) + 1.0e-4;
                T5 = hypsmooth(T3 / T4, 1.0e-6) - 1.0e-6;
            } else {
                T5 = 1.0;
            }
            T6 = AGISL_i * Weff * T1 * lexp(-T2) * T5;
        }
        igisl = T6;
    }
    IGIDL = devsign * MULT_I * NF * igidl;
    IGISL = devsign * MULT_I * NF * igisl;

    // Junction currents and capacitances
    // Source-side junction currents
    T0 = Vbs_jct / Nvtms;
    T1 = lexp(T0) - 1.0;
    T2 = IVjsmRev + SslpRev * (Vbs_jct - VjsmRev);
    T3 = T1 * T2;
    T1 = (BVS + Vbs_jct) / Nvtms;
    T2 = lexp(-T1);
    T4 = Isbs * (lexp(T0) + XExpBVS - 1.0 - XJBVS * T2);
    T5 = IVjsmFwd + SslpFwd * (Vbs_jct - VjsmFwd);

    if (Isbs > 0.0) {
        T6 = T3 / 2.0 * (1.0 - tanh((Vbs_jct - VjsmRev) / Nvtms)) + T4 / 2.0 * (1.0 + tanh((Vbs_jct - VjsmRev) / Nvtms));
        Ibs = T6 / 2.0 * (1.0 - tanh((Vbs_jct - VjsmFwd) / Nvtms)) + T5 / 2.0 * (1.0 + tanh((Vbs_jct - VjsmFwd) / Nvtms));
    } else {
        Ibs = 0.0;
    }

    // Source-side junction tunneling currents
    if (JTSS_t > 0.0) {
        if ((VTSS - Vbs_jct) < (VTSS * 1.0e-3)) {
            T0 = -Vbs_jct / Vtm0 / NJTS_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibs = Ibs - ASeff * JTSS_t * T1;
        } else {
            T0 = -Vbs_jct / Vtm0 / NJTS_t;
            T1 = lexp(T0 * VTSS / (VTSS - Vbs_jct)) - 1.0;
            Ibs = Ibs - ASeff * JTSS_t * T1;
        }
    }
    if (JTSSWS_t > 0.0) {
        if ((VTSSWS - Vbs_jct) < (VTSSWS * 1.0e-3)) {
            T0 = -Vbs_jct / Vtm0 / NJTSSW_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibs = Ibs - PSeff * JTSSWS_t * T1;
        } else {
            T0 = -Vbs_jct / Vtm0 / NJTSSW_t;
            T1 = lexp(T0 * VTSSWS / (VTSSWS - Vbs_jct)) - 1.0;
            Ibs = Ibs - PSeff * JTSSWS_t * T1;
        }
    }
    if (JTSSWGS_t > 0.0) {
        if ((VTSSWGS - Vbs_jct) < (VTSSWGS * 1.0e-3)) {
            T0 = -Vbs_jct / Vtm0 / NJTSSWG_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibs = Ibs - Weffcj * NF * JTSSWGS_t * T1;
        } else {
            T0 = -Vbs_jct / Vtm0 / NJTSSWG_t;
            T1 = lexp(T0 * VTSSWGS / (VTSSWGS - Vbs_jct)) - 1.0;
            Ibs = Ibs - Weffcj * NF * JTSSWGS_t * T1;
        }
    }

    // Drain-side junction currents
    T0 = Vbd_jct / Nvtmd;
    T1 = lexp(T0) - 1.0;
    T2 = IVjdmRev + DslpRev * (Vbd_jct - VjdmRev);
    T3 = OneMinusXpart * T1 * T2;
    T1 = (BVD + Vbd_jct) / Nvtmd;
    T2 = lexp(-T1);
    T4 = OneMinusXpart * Isbd * (lexp(T0) + XExpBVD - 1.0 - XJBVD * T2);
    T5 = OneMinusXpart * (IVjdmFwd + DslpFwd * (Vbd_jct - VjdmFwd));

    if (Isbd > 0.0) {
        if (OneMinusXpart > 0.0) {
            T6 = T3 / 2.0 * (1.0 - tanh((Vbd_jct - VjdmRev) / Nvtmd)) + T4 / 2.0 * (1.0 + tanh((Vbd_jct - VjdmRev) / Nvtmd));
            Ibd = T6 / 2.0 * (1.0 - tanh((Vbd_jct - VjdmFwd) / Nvtmd)) + T5 / 2.0 * (1.0 + tanh((Vbd_jct - VjdmFwd) / Nvtmd));
        } else {
            Ibd = 0.0;
        }
        if (XPART > 0.0 && RBODYHVMOD == 1) {
            T0 = Vbd_ext / Nvtmd;
            T1 = lexp(T0) - 1.0;
            T2 = IVjdmRev + DslpRev * (Vbd_ext - VjdmRev);
            T3 = XPART * T1 * T2;
            T1 = (BVD + Vbd_ext) / Nvtmd;
            T2 = lexp(-T1);
            T4 = XPART * Isbd * (lexp(T0) + XExpBVD - 1.0 - XJBVD * T2);
            T5 = XPART * (IVjdmFwd + DslpFwd * (Vbd_ext - VjdmFwd));

            T6 = T3 / 2.0 * (1.0 - tanh((Vbd_ext - VjdmRev) / Nvtmd)) + T4 / 2.0 * (1.0 + tanh((Vbd_ext - VjdmRev) / Nvtmd));
            Ibd_ext = T6 / 2.0 * (1.0 - tanh((Vbd_ext - VjdmFwd) / Nvtmd)) + T5 / 2.0 * (1.0 + tanh((Vbd_ext - VjdmFwd) / Nvtmd));
        } else {
            Ibd_ext = 0.0;
        }
    } else {
        Ibd = 0.0;
        Ibd_ext = 0.0;
    }

    // Drain-side junction tunneling currents
    if (JTSD_t > 0.0) {
        if ((VTSD - Vbd_jct) < (VTSD * 1.0e-3)) {
            T0 = -Vbd_jct / Vtm0 / NJTSD_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibd = Ibd - OneMinusXpart * ADeff * JTSD_t * T1;
        } else {
            T0 = -Vbd_jct / Vtm0 / NJTSD_t;
            T1 = lexp(T0 * VTSD / (VTSD - Vbd_jct)) - 1.0;
            Ibd = Ibd - OneMinusXpart * ADeff * JTSD_t * T1;
        }
    }
    if (JTSSWD_t > 0.0) {
        if (XPART > 0.0 && RBODYHVMOD == 1) {
            if (PDeff > Weffcj * NF) {
                T2 = OneMinusXpart * (PDeff - Weffcj * NF) * JTSSWD_t;
            } else {
                T2 = OneMinusXpart * PDeff * JTSSWD_t;
            }
        } else {
            T2 = OneMinusXpart * PDeff * JTSSWD_t;
        }
        if ((VTSSWD - Vbd_jct) < (VTSSWD * 1.0e-3)) {
            T0 = -Vbd_jct / Vtm0 / NJTSSWD_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibd = Ibd - T2 * T1;
        } else {
            T0 = -Vbd_jct / Vtm0 / NJTSSWD_t;
            T1 = lexp(T0 * VTSSWD / (VTSSWD - Vbd_jct)) - 1.0;
            Ibd = Ibd - T2 * T1;
        }
    }
    if (JTSSWGD_t > 0.0) {
        if ((VTSSWGD - Vbd_jct) < (VTSSWGD * 1.0e-3)) {
            T0 = -Vbd_jct / Vtm0 / NJTSSWGD_t;
            T1 = lexp(T0 * 1.0e3) - 1.0;
            Ibd = Ibd - Weffcj * NF * JTSSWGD_t * T1;
        } else {
            T0 = -Vbd_jct / Vtm0 / NJTSSWGD_t;
            T1 = lexp(T0 * VTSSWGD / (VTSSWGD - Vbd_jct)) - 1.0;
            Ibd = Ibd - Weffcj * NF * JTSSWGD_t * T1;
        }
    }
    if (XPART > 0.0) {
        if (JTSD_t > 0.0) {
            if ((VTSD - Vbd_ext) < (VTSD * 1.0e-3)) {
                T0 = -Vbd_ext / Vtm0 / NJTSD_t;
                T1 = lexp(T0 * 1.0e3) - 1.0;
                Ibd_ext = Ibd_ext - XPART * ADeff * JTSD_t * T1;
            } else {
                T0 = -Vbd_ext / Vtm0 / NJTSD_t;
                T1 = lexp(T0 * VTSD / (VTSD - Vbd_ext)) - 1.0;
                Ibd_ext = Ibd_ext - XPART * ADeff * JTSD_t * T1;
            }
        }
        if (JTSSWD_t > 0.0) {
            if (PDeff > Weffcj * NF) {
                T2 = (XPART * (PDeff - Weffcj * NF) + Weffcj * NF) * JTSSWD_t;
            } else {
                T2 = XPART * PDeff * JTSSWD_t;
            }
            if ((VTSSWD - Vbd_ext) < (VTSSWD * 1.0e-3)) {
                T0 = -Vbd_ext / Vtm0 / NJTSSWD_t;
                T1 = lexp(T0 * 1.0e3) - 1.0;
                Ibd_ext = Ibd_ext - T2 * T1;
            } else {
                T0 = -Vbd_ext / Vtm0 / NJTSSWD_t;
                T1 = lexp(T0 * VTSSWD / (VTSSWD - Vbd_ext)) - 1.0;
                Ibd_ext = Ibd_ext - T2 * T1;
            }
        }
    }

    // Junction capacitances (no swapping)
    // Source-to-bulk junction
    Czbs = CJS_t * ASeff;
    Czbssw = CJSWS_t * PSeff;
    Czbsswg = CJSWGS_t * Weffcj * NF;
    czbs_p1 = pow(0.1, -MJS);
    if (MJS == 1) {
        czbs_p2 = 1.5 - log(0.1);
    } else {
        czbs_p2 = 1.0 / (1.0 - MJS) * (1.0 - 0.05 * MJS * (1.0 + MJS) * czbs_p1);
    }
    czbssw_p1 = pow(0.1, -MJSWS);
    if (MJSWS == 1) {
        czbssw_p2 = 1.5 - log(0.1);
    } else {
        czbssw_p2 = 1.0 / (1.0 - MJSWS) * (1.0 - 0.05 * MJSWS * (1.0 + MJSWS) * czbssw_p1);
    }
    czbsswg_p1 = pow(0.1, -MJSWGS);
    if (MJSWGS == 1) {
        czbsswg_p2 = 1.5 - log(0.1);
    } else {
        czbsswg_p2 = 1.0 / (1.0 - MJSWGS) * (1.0 - 0.05 * MJSWGS * (1.0 + MJSWGS) * czbsswg_p1);
    }
    Qbsj1 = JunCap(Czbs, Vbs_jct, PBS_t, MJS, czbs_p1, czbs_p2);
    Qbsj2 = JunCap(Czbssw, Vbs_jct, PBSWS_t, MJSWS, czbssw_p1, czbssw_p2);
    Qbsj3 = JunCap(Czbsswg, Vbs_jct, PBSWGS_t, MJSWGS, czbsswg_p1, czbsswg_p2);
    Qbsj = Qbsj1 + Qbsj2 + Qbsj3;

    // Drain-to-bulk junction
    Czbd = OneMinusXpart * CJD_t * ADeff;
    if (PDeff > Weffcj * NF) {
        if (XPART > 0.0 && RBODYHVMOD == 1) {
            Czbdsw = OneMinusXpart * CJSWD_t * (PDeff - Weffcj * NF);
        } else {
            Czbdsw = OneMinusXpart * CJSWD_t * PDeff;
        }
    } else {
        Czbdsw = OneMinusXpart * CJSWD_t * PDeff;
    }
    Czbdswg = CJSWGD_t * Weffcj * NF;
    czbd_p1 = pow(0.1, -MJD);
    if (MJD == 1) {
        czbd_p2 = 1.5 - log(0.1);
    } else {
        czbd_p2 = 1.0 / (1.0 - MJD) * (1.0 - 0.05 * MJD * (1.0 + MJD) * czbd_p1);
    }
    czbdsw_p1 = pow(0.1, -MJSWD);
    if (MJSWD == 1) {
        czbdsw_p2 = 1.5 - log(0.1);
    } else {
        czbdsw_p2 = 1.0 / (1.0 - MJSWD) * (1.0 - 0.05 * MJSWD * (1.0 + MJSWD) * czbdsw_p1);
    }
    czbdswg_p1 = pow(0.1, -MJSWGD);
    if (MJSWGD == 1) {
        czbdswg_p2 = 1.5 - log(0.1);
    } else {
        czbdswg_p2 = 1.0 / (1.0 - MJSWGD) * (1.0 - 0.05 * MJSWGD * (1.0 + MJSWGD) * czbdswg_p1);
    }
    Qbdj1 = JunCap(Czbd, Vbd_jctcv, PBD_t, MJD, czbd_p1, czbd_p2);
    Qbdj2 = JunCap(Czbdsw, Vbd_jctcv, PBSWD_t, MJSWD, czbdsw_p1, czbdsw_p2);
    Qbdj3 = JunCap(Czbdswg, Vbd_jctcv, PBSWGD_t, MJSWGD, czbdswg_p1, czbdswg_p2);
    Qbdj = Qbdj1 + Qbdj2 + Qbdj3;
    if (XPART > 0.0 && RBODYHVMOD == 1) {
        Czbd = XPART * CJD_t * ADeff;
        if (PDeff > Weffcj * NF) {
            Czbdsw = CJSWD_t * (XPART * (PDeff - Weffcj * NF) + Weffcj * NF);
        } else {
            Czbdsw = XPART * CJSWD_t * PDeff;
        }
        // Czbdswg    = 0.0 >> (no gate-edge contribution to Qbdj_ext)
        Qbdj1_ext = JunCap(Czbd, Vbd_ext, PBD_t, MJD, czbd_p1, czbd_p2);
        Qbdj2_ext = JunCap(Czbdsw, Vbd_ext, PBSWD_t, MJSWD, czbdsw_p1, czbdsw_p2);
        Qbdj_ext = Qbdj1_ext + Qbdj2_ext;
    } else {
        Qbdj_ext = 0.0;
    }

    // Sub-surface leakage drain current
    if (SSLMOD != 0) {
        T1 = pow(NDEP_i / 1.0e23, SSLEXP1);
        T2 = pow(300.0 / DevTemp, SSLEXP2);
        T3 = (devsign * SSL5 * V_bi_si_) / Vt;
        SSL0_NT = SSL0 * lexp(-T1 * T2);
        SSL1_NT = SSL1 * T2 * T1;
        PHIB_SSL = SSL3 * tanh(lexp(devsign * SSL4 * (V_gi_bi_ - VTH - V_si_bi_)));
        Issl = sigvds * NF * Weff * SSL0_NT * lexp(T3) * lexp(-SSL1_NT * Leff) * lexp(PHIB_SSL / Vt) * (lexp(SSL2 * Vdsx / Vt) - 1.0);
        I_di_si_ = devsign * MULT_I * Issl;
    }

    // Harshit's new flicker noise model. Ref: H. Agarwal et. al., IEEE J - EDS, vol.3, no.4, April 2015.
    Nt = 4.0 * Vt * P_Q;
    Esatnoi = 2.0 * VSAT_a / ueff;
    if (EM <= 0.0) {
        DelClm = 0.0;
    } else {
        T0 = (diffVds / litl + EM) / Esatnoi;
        DelClm = litl * lln(T0);
        if (DelClm < 0.0) {
            DelClm = 0.0;
        }
    }
    Nstar = Vt / P_Q * (Cox + Cdep + CIT_i);
    Nl = 2.0 * nq * Cox * Vt * qdeff * Mnud1 * Mnud / P_Q;
    T0a = P_Q * P_Q * P_Q * Vt * abs(ids) * ueff;
    T0b = P_Q * Vt * ids * ids;
    T0c = NOIA + NOIB * Nl + NOIC * Nl * Nl;
    T0d = (Nl + Nstar) * (Nl + Nstar);
    T0e = NOIA * P_Q * Vt;
    if (FNOIMOD == 1) {
        LeffnoiH = Leff;
        vgfbh = (Vg - VFB_i) / Vt;
        gam_h = sqrt(2.0 * P_Q * epssi * HNDEP / Vt) / Cox;
        phib_h = log(HNDEP / ni);

        // Pinch-Off potential for halo region
        psiph = PO_psip(vgfbh, gam_h, 0.0, phib_h);

        // Normalized inversion charge at source } of halo MOSFET
        qsh = BSIM_q(psiph, phib_h, vs, gam_h, 1.0);
        psiphclamp = Smooth(psiph, 1.0, 2.0);
        nq_h = 1.0 + gam_h / (2.0 * sqrt(psiphclamp));

        // Setting mobility of halo region equal to the mobility of the channel. In general, U0H < ueff
        U0_i_h = ueff;
        beta_h = U0_i_h * Cox * Weff;
        beta_ch = ueff * Cox * Weff;

        // Normalized drain current for halo transistor. Eq. (14) of the paper
        i1 = ids * LH1 / (2.0 * nq_h * beta_h * Vt * Vt);

        // Normalized drain current for channel transistor. Eq. (15) of the paper
        i2 = ids * (LeffnoiH - LH1) / (2.0 * nq * beta_ch * nVt * nVt);
        T0 = (1.0 + 4.0 * (qsh * qsh + qsh - i1));
        if (T0 < 1.0) {
            qdh = 0.0;
        } else {
            // Drain charge of halo transistor. Eq. (16) of the paper
            qdh = -0.5 + 0.5 * sqrt(T0);
        }

        // Source charge of channel transistor. Eq. (17) of the paper
        qsch = -0.5 + 0.5 * sqrt(1.0 + 4.0 * (qdeff * qdeff + qdeff + i2));
        gds_h = 2.0 * nq_h * beta_h * Vt * qdh;
        gds_ch = 2.0 * nq * beta_ch * Vt * qdeff;
        gm_ch = 2.0 * beta_ch * Vt * (qsch - qdeff);
        R_ch = gds_h * (LeffnoiH - LH1);
        R_h = gm_ch * LH1 + gds_ch * LH1;
        t_tot = 1.0 / (R_ch + R_h) / (R_ch + R_h);
        CF_ch = R_ch * R_ch * t_tot;
        CF_h = R_h * R_h * t_tot;

        // Local noise source
        if (Leff != LH1) {
            Np2 = 2.0 * nq * Cox * Vt * qsch / P_Q;
            Leffnoi = LeffnoiH - 2.0 * LINTNOI_i - LH1;
            Leffnoisq = Leffnoi * Leffnoi;
            // Channel transistor LNS
            T1 = 1.0e10 * Cox * Leffnoisq;
            T2 = NOIA * lln((Np2 + Nstar) / (Nl + Nstar));
            T3 = NOIB * (Np2 - Nl);
            T4 = 0.5 * NOIC * (Np2 * Np2 - Nl * Nl);
            T5 = 1.0e10 * Leffnoisq * Weff * NF;
            Ssi_ch = T0a / T1 * (T2 + T3 + T4) + T0b / T5 * DelClm * T0c / T0d;
            T6 = Weff * NF * Leffnoi * 1.0e10 * Nstar * Nstar;
            Swi_ch = T0e / T6 * ids * ids;
            T7 = Swi_ch + Ssi_ch;
            if (T7 > 0.0) {
                FNPowerAt1Hz_ch = (Ssi_ch * Swi_ch) / T7;
            } else {
                FNPowerAt1Hz_ch = 0.0;
            }
        } else {
            FNPowerAt1Hz_ch = 0.0;
        }

        // Halo transistor LNS
        T8 = NOIA2 * P_Q * Vt;
        T9 = Weff * NF * LH1 * 1.0e10 * Nstar * Nstar;
        Swi_h = T8 / T9 * ids * ids;
        T10 = Swi_h;
        if (T10 > 0.0) {
            FNPowerAt1Hz_h = Swi_h;
        } else {
            FNPowerAt1Hz_h = 0.0;
        }
        // Overall noise
        FNPowerAt1Hz = FNPowerAt1Hz_ch * CF_ch + FNPowerAt1Hz_h * CF_h;
        I_di_si_ = flicker_noise(sigvds * MULT_FN * FNPowerAt1Hz, EF, "1overf");
    } else {
        // Parameter checking
        if (LINTNOI >= Leff / 2.0) {
            // strobe("Warning: LINTNOI = %e is too large - Leff for noise is negative.Re - setting LINTNOI = 0. ", LINTNOI);
            LINTNOI_i
                = 0.0;
        } else {
            LINTNOI_i = LINTNOI;
        }
        // Ref: P. Kushwaha et. al. EDL 2019
        if (NOIA > 0.0 || NOIB > 0.0 || NOIC > 0.0) {
            if (NOIA3 != 0 && NOIA > 0.0) {
                T1 = qia / QSREF_i;
                T2 = 1 + pow(T1, MPOWER_i);
                T3 = NOIA3_i / T2;
                T4 = T3 / NOIA;
                T5 = 0.5 * (T4 + 1 + sqrt((T4 - 1) * (T4 - 1) + 0.25 * SPFN * SPFN));
                NOIAeff = NOIA * T5;
            } else {
                NOIAeff = NOIA;
            }
            Leffnoi = Leff - 2.0 * LINTNOI_i;
            Leffnoisq = Leffnoi * Leffnoi;
            T0 = 1.0e10 * Cox * Leffnoisq;
            N0 = 2.0 * nq * Cox * Vt * qs * Mnud1 * Mnud / P_Q;
            T1 = NOIAeff * lln((N0 + Nstar) / (Nl + Nstar));
            T2 = NOIB * (N0 - Nl);
            T3 = 0.5 * NOIC * (N0 * N0 - Nl * Nl);
            T4 = 1.0e10 * Leffnoisq * Weff * NF;
            Ssi = T0a / T0 * (T1 + T2 + T3) + T0b / T4 * DelClm * T0c / T0d;
            T5 = Weff * NF * Leffnoi * 1.0e10 * Nstar * Nstar;
            T0e = NOIAeff * P_Q * Vt;
            Swi = T0e / T5 * ids * ids;
            T6 = Swi + Ssi;
            if (T6 > 0.0) {
                FNPowerAt1Hz = (Ssi * Swi) / T6 / (1 + NOIA1 * pow((qs - qdeff), NOIAX));
            } else {
                FNPowerAt1Hz = 0.0;
            }
        } else {
            FNPowerAt1Hz = 0.0;
        }
        I_di_si_ = flicker_noise(sigvds * MULT_FN * FNPowerAt1Hz, EF, "1overf");
    }

    T0 = qia / Esatnoi / Leff;
    T1 = T0 * T0;
    T3 = RNOIA * (1.0 + TNOIA * Leff * T1);
    T4 = RNOIB * (1.0 + TNOIB * Leff * T1);
    T5 = RNOIK * (1.0 + TNOIK * Leff * T1);
    ctnoi = RNOIC * (1.0 + TNOIC * Leff * T1);
    betanoisq = 3.0 * T3 * T3;
    betanoisq = (betanoisq - 1.0) * exp(-Leff / LP) + 1.0;
    betaLowId = T5 * T5;
    thetanoisq = T4 * T4;
    cm_igid = 0.0;
    switch (TNOIMOD) {
    case 0:
        QSi = -NF * Weff * Leff * Cox * Vt * Qs;
        QDi = -NF * Weff * Leff * Cox * Vt * Qd;
        T0 = ueff * abs(QSi + QDi);
        T1 = T0 * Rdsi + Leff * Leff;
        Gtnoi = (T0 / T1) * NTNOI;
        sidn = Nt * Gtnoi;
        I_di_si_ = white_noise(MULT_I * sidn, "id");
        break;
    case 1:
        Vtn = 2.0 * nq * nVt;
        T0 = ueff * Dptwg * Moc * Cox * Vtn;
        T1 = 0.5 * (qs + qdeff);
        T3 = T1 + 0.5;
        T4 = T3 * T3;
        T5 = T4 * T3;
        T6 = (qs - qdeff);
        T7 = T6 * T6;
        T8 = T7 * T6;
        T9 = (6.0 * T1 + 0.5) * T7;
        Lvsat = Leff * Dptwg;
        T10 = Lvsat / Leff;
        T12 = 1.0 + (betaLowId * (Vdseff / Vdssat) / (TNOIK2 + qia));
        T12 = ((T12 - 1.0) * exp(-Leff / LP)) + 1.0;
        T12 = Smooth(T12, 0.0, 1.0e-1);
        mid = T0 * NF * Weff / Lvsat * (T1 * T12 + T7 * betanoisq / (12.0 * T3));
        mig = Lvsat * T10 * T10 * (T1 / T4 - T9 / (60.0 * T4 * T4) + T7 * T7 / (144.0 * T4 * T5)) * 15.0 / 4.0 * thetanoisq / (NF * Weff * 12.0 * T0);
        migid = T10 * (T6 / (12.0 * T3) - T8 / (144.0 * T5)) * ctnoi / 0.395;
        sqid = sqrt(Nt * mid);
        if (mig > 0.0) {
            sqig = sqrt(Nt / mig);
            if (sqid > 0.0) {
                cm_igid = migid * sqig / sqid;
            } else {
                cm_igid = 0.0;
            }
        } else {
            sqig = 0.0;
            cm_igid = 0.0;
        }
        I_N2_gnd_ = white_noise(cm_igid, "corl");
        I_NI_gnd_ = white_noise(sqig * sqig * (1.0 - cm_igid), "corl");
        I_NI_gnd_ = -sqig * V_N2_;
        I_NC_gnd_ = ddt(mig * Cox * Weff * NF * Leff * V_NC_);
        I_di_si_ = white_noise(MULT_I * sqid * sqid * (1.0 - cm_igid), "id");
        I_di_si_ = sqid * MULT_I * V_N2_;
        I_gi_si_ = MULT_Q * ddt(0.5 * ((1.0 + sigvds) * mig * Cox * Weff * NF * Leff * V_NC_));
        I_gi_di_ = MULT_Q * ddt(0.5 * ((1.0 - sigvds) * mig * Cox * Weff * NF * Leff * V_NC_));
        break;
    }
    I_N2_gnd_ = V_N2_;
    I_NR_gnd_ = V_NR_;

    // Gate current shot noise
    if (IGCMOD != 0) {
        I_gi_si_ = white_noise(MULT_I * 2.0 * P_Q * abs(igcs + igs), "igs");
        I_gi_di_ = white_noise(MULT_I * 2.0 * P_Q * abs(igcd + igd), "igd");
    }
    if (IGBMOD != 0) {
        I_gi_bi_ = white_noise(MULT_I * 2.0 * P_Q * abs(igb), "igb");
    }

    // C-V model
    vgfbCV = vgfb;
    invgamg2 = 0.0;
    if (CVMOD == 1) {
        VFBCV_i = VFBCV_i + DELVTO;
        vg = Vg * inv_Vt;
        vs = Vscv * inv_Vt;
        vfb = VFBCV_i * inv_Vt;
        vgfbCV = vg - vfb;
        phibCV = lln(NDEPCV_i / ni);
        // Normalized body factor
        gamCV = sqrt(2.0 * P_Q * epssi * NDEPCV_i * inv_Vt) / Cox;
        inv_gam = 1.0 / gamCV;
        gamg2 = (2.0 * P_Q * epssi * NGATE_i) / (Cox * Cox * Vt);
        invgamg2 = (NGATE_i > 0.0) ? (1.0 / gamg2) : 0.0;
        DPD = (NGATE_i > 0.0) ? (NDEPCV_i / NGATE_i) : 0.0;

        // psip: pinch-off voltage
        psip = PO_psip(vgfbCV, gamCV, DPD, phibCV);

        // Normalized inversion charge at source } of channel
        qs = BSIM_q(psip, phibCV, vs, gamCV, CVSLOPE);
        psipclamp = Smooth(psip, 1.0, 2.0);
        sqrtpsip = sqrt(psipclamp);

        // Source side surface potential
        psiavg = psip - 2.0 * qs;
        T0 = Smooth(psiavg, 1.0, 2.0);
        nq = 1.0 + gamCV / (sqrtpsip + sqrt(T0));

        // Drain saturation voltage
        T0 = Vt * (vgfbCV - psip - 2.0 * qs * (nq - 1.0));
        qbs = Smooth(T0, 0.0, 0.1);

        // Source side qi and qb for Vdsat (normalized to Cox)
        qis = 2.0 * nq * Vt * qs;
        Eeffs = EeffFactor * (qbs + eta_mu * qis);

        // Ref: BSIM4 mobility model
        T3 = (UA_a + UC_a * Vbsxcv) * pow(Eeffs, EU_t);
        T4 = 1.0 + T3;
        Dmobs = Smooth(T4, 1.0, 0.0015);
        LambdaC_by2 = (U0_a / Dmobs) * Vt / (VSATCV_t * Lact);
        qdsat = LambdaC_by2 * (qs * qs + qs) / (1.0 + LambdaC_by2 * (1.0 + qs));
        vdsatcv = psip - 2.0 * phibCV - (2.0 * qdsat + lln((qdsat * 2.0 * nq * inv_gam) * ((qdsat * 2.0 * nq * inv_gam) + (gamCV / (nq - 1.0)))));
        VdsatCV = vdsatcv * Vt;
        VdssatCV = Smooth(VdsatCV - Vscv, 0.0, 1.0e-3);
        if (A0CV == 0.0 && AGSCV == 0.0) {
            AbulkCV = ABULK;
        } else {
            T1 = Leff / (Leff + sqrt(XJ_i * Xdep));
            AbulkCV = 1.0 + (A0CV * T1 - AGSCV * T1 * qs * nVt) / (1.0 + KETACV * Vbsx);
            AbulkCV = Smooth(AbulkCV, 0.1, 0.0005);
        }
        VdssatCV = VdssatCV / AbulkCV;
        T7 = pow((Vds / VdssatCV) + 1e-6, 1.0 / DELTA_t);
        T8 = pow(1.0 + T7, -DELTA_t);
        Vdseff = Vdscv * T8;
        vdeff = (Vdseff + Vscv) * inv_Vt;
        qdeff = BSIM_q(psip, phibCV, vdeff, gamCV, CVSLOPE);

        // Reevaluation of nq to include qdeff needed for gummel symmetry
        psiavg = psip - qs - qdeff - 1.0;
        T0 = Smooth(psiavg, 1.0, 2.0);
        T2 = sqrt(T0);
        T3 = 1.0 + DPD + gamCV / (sqrtpsip + T2);
        T4 = 0.5 + DPD * T2 * inv_gam;
        T5 = sqrt(T4 * T4 + T3 * (qs + qdeff) * invgamg2);
        nq = T3 / (T4 + T5);

        // C-V expressions including velocity saturation and CLM
        // Velocity saturation for C-V
        T0 = Vt * (vgfbCV - psip - 2.0 * qs * (nq - 1.0));
        qbs = Smooth(T0, 0.0, 0.1);
        T1 = Vt * (vgfbCV - psip - 2.0 * qdeff * (nq - 1.0));
        qbd = Smooth(T1, 0.0, 0.1);
        qb = 0.5 * (qbs + qbd);
        qia = nq * Vt * (qs + qdeff);
        Eeffm = EeffFactor * (qb + eta_mu * qia);
        psip = PO_psip((vgfbCV + DELVFBACC * inv_Vt), gamCV, DPD, phibCV);
        T3 = (UA_a + UC_a * Vbsxcv) * pow(Eeffm, EU_t);
        T4 = 1.0 + T3;
        Dmob = Smooth(T4, 1.0, 0.0015);
        LambdaC = 2.0 * (U0_a / Dmob) * Vt / (VSATCV_t * Lact);
        dps = qs - qdeff;
        T1 = 2.0 * (LambdaC * dps) * (LambdaC * dps);
        zsat = sqrt(1.0 + T1);
        Dvsat = 0.5 * (1.0 + zsat);
        // CLM for C-V
        Esat = 2.0 * VSATCV_t / (U0_a / Dmob);
        EsatL = Esat * Lact;
        Vasat = VdssatCV + EsatL;
        diffVds = Vdscv - Vdseff;
    }
    if (PCLMCV_i != 0.0) {
        MdL = 1.0 + PCLMCV_i * lln(1.0 + diffVds / PCLMCV_i / Vasat);
    } else {
        MdL = 1.0;
    }
    MdL_2 = MdL * MdL;
    inv_MdL = 1.0 / MdL;
    inv_MdL_2 = 1.0 / MdL_2;
    MdL_less_1 = MdL - 1.0;
    vgpqm = vgfbCV - psip;
    DQSD = (qs - qdeff);
    DQSD2 = (qs - qdeff) * (qs - qdeff);
    sis = vgpqm + 2.0 * qs;
    sid = vgpqm + 2.0 * qdeff;
    T1 = Smooth(sis, 0.0, 0.5);
    T2 = Smooth(sid, 0.0, 0.5);
    Temps = sqrt(0.25 + T1 * invgamg2);
    Tempd = sqrt(0.25 + T2 * invgamg2);
    T1 = sis / (1.0 + 2.0 * Temps);
    T2 = sid / (1.0 + 2.0 * Tempd);
    T3 = Temps + Tempd;
    T4 = ONE_THIRD * (DQSD2 / (T3 * T3 * T3));
    T5 = (AbulkCV * Dvsat * inv_MdL) / (1.0 + qs + qdeff);
    T6 = 0.8 * (T3 * T3 + Temps * Tempd) * T5;
    T7 = T6 + (2.0 * invgamg2);
    T8 = ONE_THIRD * DQSD2 * T5;
    dqgeff = sid * (2.0 * Tempd - 1.0) / (2.0 * Tempd + 1.0);
    qbeff = vgpqm - 2.0 * (nq - 1.0) * qdeff + dqgeff;
    Qb = inv_MdL * (T1 + T2 + (T4 * T7 - nq * (qs + qdeff + T8))) + MdL_less_1 * qbeff;
    T9 = qs + qdeff;
    T10 = DQSD2 * T5 * T5;
    Qi = nq * inv_MdL * (T9 + ONE_THIRD * DQSD2 * T5) + 2.0 * nq * MdL_less_1 * qdeff;
    Qd1 = nq * inv_MdL_2 * (0.5 * T9 - (DQSD / 6.0) * (1.0 - DQSD * T5 - 0.2 * T10));
    Qd2 = nq * (MdL - inv_MdL) * qdeff;
    Qd = Qd1 + Qd2;
    Qs = Qi - Qd;

    // Quantum mechanical effects
    qbaCV = Smooth(Vt * Qb, 0.0, SPQBACV);
    qiaCV = Vt * (Qs + Qd);
    T0 = (qiaCV + ETAQM * qbaCV) / QM0;
    T1 = 1.0 + pow(T0, 0.7 * BDOS);
    XDCinv = ADOS * 1.9e-9 / T1;
    Coxeffinv = 3.9 * P_EPS0 / (BSIMBULKTOXP * 3.9 / EPSROX + XDCinv / epsratio);
    QBi = -NF * Wact * Lact * (P_EPS0 * EPSROX / BSIMBULKTOXP) * Vt * Qb;
    WLCOXVtinv = NF * Wact * Lact * Coxeffinv * Vt;
    QSi = -WLCOXVtinv * Qs;
    QDi = -WLCOXVtinv * Qd;
    QGi = -(QBi + QSi + QDi);

    // Outer fringing capacitances
    if (!param_given(CF)) {
        CF_i = 2.0 * EPSROX * P_EPS0 / M_PI * lln(CFRCOEFF * (1.0 + 0.4e-6 / TOXE));
    }
    Cgsof = CGSO + CF_i;
    Cgdof = CGDO + CF_i;

    // Overlap capacitances
    if (COVMOD == 0) {
        Qovs = -Wact * NF * Cgsof * Vgs_ov_noswap;
        Qovd = -Wact * NF * Cgdof * Vgd_ov_noswapcv;
    } else {
        T0 = sqrt((Vgs_ov_noswap - Vfbsdr + DELTA_1) * (Vgs_ov_noswap - Vfbsdr + DELTA_1) + 4.0 * DELTA_1);
        Vgsov = 0.5 * (Vgs_ov_noswap - Vfbsdr + DELTA_1 - T0);
        T6 = Vgsov / pow(1.0 + pow((-Vgsov / CKAPPAS1), CKAPPAS2), 1.0 / CKAPPAS2);
        T1 = sqrt(1.0 - 4.0 * T6 / CKAPPAS_i);
        Qovs = -Wact * NF * (Cgsof * Vgs_ov_noswap + CGSL_i * (Vgs_ov_noswap - Vfbsdr - Vgsov - 0.5 * CKAPPAS_i * (-1.0 + T1)));
        T0 = sqrt((Vgd_ov_noswapcv - Vfbsdr + DELTA_1) * (Vgd_ov_noswapcv - Vfbsdr + DELTA_1) + 4.0 * DELTA_1);
        Vgdov = 0.5 * (Vgd_ov_noswapcv - Vfbsdr + DELTA_1 - T0);
        T6 = Vgdov / pow(1.0 + pow((-Vgdov / CKAPPAD1), CKAPPAD2), 1.0 / CKAPPAD2);
        T2 = sqrt(1.0 - 4.0 * T6 / CKAPPAD_i);
        Qovd = -Wact * NF * (Cgdof * Vgd_ov_noswapcv + CGDL_i * (Vgd_ov_noswapcv - Vfbsdr - Vgdov - 0.5 * CKAPPAD_i * (-1.0 + T2)));
    }
    Qovb = -devsign * NF * Lact * CGBO * V_gm_bi_;
    Qovg = -(Qovs + Qovd + Qovb);

    // Edge FET model
    if (EDGEFET == 1) {
        phib_edge = lln(NDEPEDGE_i / ni);
        Phist = fmax(0.4 + Vt * phib_edge + PHIN_i, 0.4);
        T1DEP = sqrt(2.0 * epssi / (P_Q * NDEPEDGE_i));
        NFACTOREDGE_t = NFACTOREDGE_i * hypsmooth((1.0 + TNFACTOREDGE_i * (TRatio - 1.0)), 1e-3);
        ETA0EDGE_t = ETA0EDGE_i * (1.0 + TETA0EDGE_i * (TRatio - 1.0));
        PhistVbs = Smooth(Phist - Vbsx, 0.05, 0.1);
        sqrtPhistVbs = sqrt(PhistVbs);
        Xdep = T1DEP * sqrtPhistVbs;
        Cdep = epssi / Xdep;
        cdsc = CITEDGE_i + NFACTOREDGE_t + CDSCDEDGE_i * Vdsx - CDSCBEDGE_i * Vbsx;
        T1 = 1.0 + cdsc / Cox;
        n = Smooth(T1, 1.0, 0.05);
        nVt = n * Vt;
        inv_nVt = 1.0 / nVt;
        vg = Vg * inv_nVt;
        vs = Vs * inv_nVt;
        vfb = VFB_i * inv_nVt;
        dvth_dibl = -(ETA0EDGE_t + ETABEDGE_i * Vbsx) * Vdsx;
        dvth_temp = (KT1EDGE_i + KT1LEDGE_i / Leff + KT2EDGE_i * Vbsx) * (pow(TRatio, KT1EXPEDGE_i) - 1.0);
        litl_edge = litl * (1.0 + DVT2EDGE * Vbsx);
        if (litl_edge > 0) {
            T0 = DVT1EDGE * Leff / litl_edge;
            if (T0 < 40.0) {
                theta_sce_edge = 0.5 * DVT0EDGE / (cosh(T0) - 1.0);
            } else {
                theta_sce_edge = DVT0EDGE * lexp(-T0);
            }
        } else {
            theta_sce_edge = 0.0;
        }
        dvth_sce = theta_sce_edge * (Vbi_edge - Phist);
        Vth_shift = dvth_dibl - dvth_temp + dvth_sce + DVTEDGE + vth0_stress_EDGE - (K2EDGE_i + k2_well_edge) * Vbsx + vth0_well_edge;
        vgfb = vg - vfb - Vth_shift * inv_nVt;
        // Normalized body factor
        DGAMMAEDGE_i = DGAMMAEDGE * (1.0 + DGAMMAEDGEL * pow(Leff, -DGAMMAEDGELEXP));
        gam_edge = sqrt(2.0 * P_Q * epssi * NDEPEDGE_i * inv_nVt) / Cox;
        gam_edge = gam_edge * (1.0 + DGAMMAEDGE_i);

        // psip: pinch-off voltage
        phib_n_edge = phib_edge / n;
        psip = PO_psip(vgfb, gam_edge, 0.0, phib_n_edge);
        qs_edge = BSIM_q(psip, phib_n_edge, vs, gam_edge, 1.0);

        // Approximate pinch-off voltage
        vdsatedge = 2.0 * nVt * qs_edge + 2.0 * nVt;
        Vdsatedge = vdsatedge;
        Vdsatedge = Vdsatedge + Vs;

        // Vdssat clamped to avoid negative values during transient simulation
        Vdssate = Smooth(Vdsatedge - Vs, 0.0, 1.0e-3);
        T7 = pow(Vds / Vdssate, 1.0 / DELTA_t);
        T8 = pow(1.0 + T7, -DELTA_t);
        Vdseff = Vds * T8;
        vdeff = (Vdseff + Vs) * inv_nVt;
        qdeff_edge = BSIM_q(psip, phib_n_edge, vdeff, gam_edge, 1.0);

        // Nq calculation for Edge FET
        psipclamp = Smooth(psip, 1.0, 2.0);
        sqrtpsip = sqrt(psipclamp);
        psiavg = psip - qs_edge - qdeff_edge - 1.0;
        T0 = Smooth(psiavg, 1.0, 2.0);
        T2 = sqrt(T0);
        nq_edge = 1.0 + gam_edge / (sqrtpsip + T2);
        ids_edge = 2.0 * NF * nq_edge * ueff * WEDGE / Leff * Cox * nVt * nVt * ((qs_edge - qdeff_edge) * (1.0 + qs_edge + qdeff_edge)) * Moc;
        ids = ids_edge + ids;

        // Flickernoise calculation for Edge FET
        noia_edge = NOIA * NEDGE;
        noib_edge = NOIB * NEDGE;
        noic_edge = NOIC * NEDGE;
        Leffnoi_edge = Leff - 2.0 * LINTNOI_i;
        Leffnoisq_edge = Leffnoi_edge * Leffnoi_edge;
        Nstar = Vt / P_Q * (Cox + Cdep + CITEDGE_i);
        Nl = 2.0 * nq_edge * Cox * Vt * qdeff_edge / P_Q;
        T0a = P_Q * P_Q * P_Q * Vt * abs(ids_edge) * ueff;
        T0b = P_Q * Vt * ids_edge * ids_edge;
        T0c = noia_edge + noib_edge * Nl + noic_edge * Nl * Nl;
        T0d = (Nl + Nstar) * (Nl + Nstar);
        T0e = noia_edge * P_Q * Vt;
        N0 = 2.0 * nq_edge * Cox * Vt * qs_edge / P_Q;
        T1 = noia_edge * lln((N0 + Nstar) / (Nl + Nstar));
        T2 = noib_edge * (N0 - Nl);
        T3 = 0.5 * noic_edge * (N0 * N0 - Nl * Nl);
        T4 = 1.0e10 * Leffnoisq_edge * WEDGE * NF;
        Ssi = T0a / T0 * (T1 + T2 + T3) + T0b / T4 * DelClm * T0c / T0d;
        T5 = WEDGE * NF * Leffnoi_edge * 1.0e10 * Nstar * Nstar;
        Swi = T0e / T5 * ids_edge * ids_edge;
        T6 = Swi + Ssi;
        if (T6 > 0.0) {
            T7 = (Ssi * Swi) / T6;
            T8 = 1.0 + NOIA1_EDGE * pow((qs_edge - qdeff_edge), NOIAX_EDGE);
            FNPowerAtedge = T7 / T8;
        } else {
            FNPowerAtedge = 0.0;
        }
        I_di_si_ = flicker_noise(sigvds * MULT_FN * FNPowerAtedge, EF, "1overf_edgefet");
    }
    // End of Edge FET parasitic device drain current model

    // Charge expressions including fringing and overlap capacitances
    QB = devsign * MULT_Q * (QBi + Qovb + Qbsj + Qbdj + Qbdj_ext);
    if (sigvds > 0) {
        QSI = devsign * MULT_Q * QSi;
        QDI = devsign * MULT_Q * QDi;
        QS = devsign * MULT_Q * (QSi + Qovs - Qbsj);
        QD = devsign * MULT_Q * (QDi + Qovd - Qbdj - Qbdj_ext);
    } else {
        QSI = devsign * MULT_Q * QDi;
        QDI = devsign * MULT_Q * QSi;
        QS = devsign * MULT_Q * (QDi + Qovs - Qbsj);
        QD = devsign * MULT_Q * (QSi + Qovd - Qbdj - Qbdj_ext);
    }
    QG = devsign * MULT_Q * (QGi + Qovg);

    if (HVMOD == 1 && HVCAP == 1) {
        Qovb = Qovb + QIOV;
        Qovd = Qovd + QBOV;
        if (HVCAPS == 1) {
            Qovb = Qovb + QIOVS;
            Qovs = Qovs + QBOVS;
        }
    }

    // Output
    // Intrinsic charges
    QBI = devsign * MULT_Q * QBi;
    QGI = devsign * MULT_Q * QGi;

    // QSI and QDI are defined above
    // Intrinsic capacitances
    CGSI = -ddx(QGI, V_si_);
    CGDI = -ddx(QGI, V_di_);
    CGBI = -ddx(QGI, V_bi_);
    CGGI = ddx(QGI, V_gi_);
    CSSI = ddx(QSI, V_si_);
    CSDI = -ddx(QSI, V_di_);
    CSBI = -ddx(QSI, V_bi_);
    CSGI = -ddx(QSI, V_gi_);
    CDSI = -ddx(QDI, V_si_);
    CDDI = ddx(QDI, V_di_);
    CDBI = -ddx(QDI, V_bi_);
    CDGI = -ddx(QDI, V_gi_);
    CBSI = -ddx(QBI, V_si_);
    CBDI = -ddx(QBI, V_di_);
    CBBI = ddx(QBI, V_bi_);
    CBGI = -ddx(QBI, V_gi_);

    // Total capacitances
    CGS = -ddx(QG, V_si_);
    CGD = -ddx(QG, V_di_);
    CGB = -ddx(QG, V_bi_);
    CGG = CGGI + ddx(devsign * MULT_Q * Qovg, V_gm_);
    CSS = ddx(QS, V_si_);
    CSD = -ddx(QS, V_di_);
    CSB = CSBI - ddx((QS - QSI), V_sbulk_);
    CSG = CSGI - ddx((QS - QSI), V_gm_);
    CDS = -ddx(QD, V_si_);
    CDD = ddx(QD, V_di_);
    CDB = CDBI - ddx((QD - QDI), V_dbulk_);
    CDG = CDGI - ddx((QD - QDI), V_gm_);
    CBS = -ddx(QB, V_si_);
    CBD = -ddx(QB, V_di_);
    CBB = CBBI + ddx(QB, V_sbulk_) + ddx(QB, V_dbulk_) + ddx((devsign * MULT_Q * Qovb), V_bi_);
    CBG = -ddx(QB, V_gi_) - ddx((devsign * MULT_Q * Qovb), V_gm_);

    // Total extrinsic capacitance
    CGSEXT = -devsign * ddx(MULT_Q * Qovg, V_si_);
    // Gate-to-source overlap + outer fringing
    CGDEXT = -devsign * ddx(MULT_Q * Qovg, V_di_);
    // Gate-to-drain overlap + outer fringing
    CGBOV = -devsign * ddx(MULT_Q * Qovg, V_bi_); // Gate-to-body overlap
    //
    // Total S/D junction capacitances
    CAPBS = -devsign * ddx(MULT_Q * Qbsj, V_si_);
    CAPBD = -devsign * (ddx(MULT_Q * Qbdj, V_di_) + ddx(MULT_Q * Qbdj_ext, V_ddbulk_));
    //
    // W & L
    WEFF = Weff; // Effective width for I-V
    LEFF = Leff; // Effective length for I-V
    WEFFCV = Wact; // Effective width for C-V
    LEFFCV = Lact; // Effective length for C-V
    IBS = -devsign * MULT_I * Ibs; // Source junction current
    IBD = -devsign * MULT_I * (Ibd + Ibd_ext); // Drain junction current
    // Currents and derivatives
    if (sigvds > 0) {
        IDS = devsign * MULT_I * ids; // Intrinsic drain-to-source current
        IDEFF = IDS - (IGD + IGCD) + ISUB + IGIDL + IBD; // Total drain current
        ISEFF = -IDS - (IGS + IGCS) + IGISL + IBS; // Total source current
    } else {
        IDS = -devsign * MULT_I * ids; // Intrinsic drain-to-source current
        IDEFF = IDS - (IGD + IGCD) + IGIDL + IBD; // Total drain current
        ISEFF = -IDS - (IGS + IGCS) + ISUB + IGISL + IBS; // Total source current
    }
    IGEFF = IGB + IGS + IGCS + IGD + IGCD; // Total gate tunneling current
    VDS = V_di_si_; // Drain-to-source voltage
    VGS = V_gi_si_;
    VBS = -V_si_bi_; // Source-to-body voltage
    VDSAT = Vdssat; // Drain-to-source saturation voltage
    GM = ddx(IDS, V_gi_); // Transconductance
    GMBS = ddx(IDS, V_bi_); // Body transconductance
    if (sigvds > 0) {
        GDS = ddx(IDS, V_di_); // Output conductance
    } else {
        GDS = ddx(-IDS, V_si_);
    }

    // Loading variables
    I_gi_bi_ = ddt(QGI);
    I_si_bi_ = ddt(QSI);
    I_di_bi_ = ddt(QDI);
    I_gm_si_ = MULT_Q * ddt(-devsign * Qovs);
    I_gm_di_ = MULT_Q * ddt(-devsign * Qovd);
    I_gm_bi_ = MULT_Q * ddt(-devsign * Qovb);

    // Drain-to-source current
    I_di_si_ = devsign * MULT_I * sigvds * ids;

    if (IGBMOD != 0) {
        I_gi_bi_ = IGB;
    }
    if (IGCMOD != 0) {
        I_gi_si_ = (IGS + IGCS);
        I_gi_di_ = (IGD + IGCD);
    }
    if (sigvds > 0) {
        I_di_bi_ = ISUB + IGIDL;
        I_di1_bi_ = MULT_I * devsign * IsubDR;
        I_si_bi_ = IGISL;
    } else {
        I_di_bi_ = IGIDL;
        I_si_bi_ = ISUB + IGISL;
    }

    // External S/D resistances
    if (RDSMOD != 2 && RDrainGeo > 0) {
        gdpr = 1.0 / Rdrain; // Note: gdpr considers all fingers
        I_d_di1_ = MULT_I * V_d_di1_ * gdpr;
        I_d_di1_ = white_noise(MULT_I * Nt * gdpr, "rd");
        if (RDSMOD == 1 && HVMOD == 1 && RDLCW > 0) {
            gdrift_d = 1.0 / rdrift_d;
            I_di1_di_ = MULT_I * V_di1_di_ * gdrift_d;
            I_di1_di_ = white_noise(MULT_I * Nt * gdrift_d, "rdrift_d");
            I_di1_di_ = flicker_noise(MULT_FN * KFND * W * pow((ids / W), AFND), BFND, "flicker");
        } else {
            V_di_di1_ = 0.0;
        }
    } else {
        V_d_di1_ = 0.0;
        V_di1_di_ = 0.0;
    }

    if (RDSMOD != 2 && RSourceGeo > 0) {
        gspr = 1.0 / Rsource; // Note: gspr considers all fingers
        I_s_si1_ = MULT_I * V_s_si1_ * gspr;
        I_s_si1_ = white_noise(MULT_I * Nt * gspr, "rs");
        if (RDSMOD == 1 && HVMOD == 1 && RSLCW > 0) {
            gdrift_s = 1.0 / rdrift_s;
            I_si1_si_ = MULT_I * V_si1_si_ * gdrift_s;
            I_si1_si_ = white_noise(MULT_I * Nt * gdrift_s, "rdrift_s");
            I_si1_si_ = flicker_noise(MULT_FN * KFNS * W * pow((ids / W), AFNS), BFNS, "flicker");
        } else {
            V_si_si1_ = 0.0;
        }
    } else {
        V_s_si1_ = 0.0;
        V_si1_si_ = 0.0;
    }

    if (RGATEMOD == 0) {
        V_g_gm_ = 0.0;
    } else {
        // TODO : rgate
        double Ggate, Gnoise;
        if (RGATEMOD == 2) {
            Ggate = Gcrg;
            Gnoise = Gcrg * Gcrg / Grgeltd;
        } else {
            Ggate = Grgeltd;
            Gnoise = Grgeltd;
        }
        I_g_gm_ = MULT_I * V_g_gm_ * Ggate;
        I_g_gm_ = white_noise(MULT_I * Nt * Gnoise, "rg");
    }

    if (RGATEMOD == 3) {
        I_gm_gi_ = V_gm_gi_ * MULT_I * Gcrg;
    } else {
        V_gm_gi_ = 0.0;
    }

    if ((SHMOD != 0) && (RTH0 > 0.0)) {
        Pdiss = devsign * sigvds * ids * V_di_si_;
        if (RDSMOD != 2 && RDrainGeo > 0) {
            if (RDSMOD == 1 && HVMOD == 1 && RDLCW > 0) {
                Pdiss = Pdiss + V_d_di1_ * V_d_di1_ * gdpr + V_di1_di_ * V_di1_di_ * gdrift_d;
            } else {
                Pdiss = Pdiss + V_d_di1_ * V_d_di1_ * gdpr;
            }
        }
        if (RDSMOD != 2 && RSourceGeo > 0) {
            if (RDSMOD == 1 && HVMOD == 1 && RSLCW > 0) {
                Pdiss = Pdiss + V_s_si1_ * V_s_si1_ * gspr + V_si1_si_ * V_si1_si_ * gdrift_s;
            } else {
                Pdiss = Pdiss + V_s_si1_ * V_s_si1_ * gspr;
            }
        }
        // TODO Pwr(t) = delTemp1 * gth + ddt(delTemp1 * cth) - Pdiss;
    } else {
        // TODO Temp(t) = 0.0;
    }

    if (RBODYMOD != 0) {
        I_bi_sbulk_ = MULT_I * V_bi_sbulk_ * Grbps;
        I_b_sbulk_ = MULT_I * V_b_sbulk_ * Grbsb;
        I_b_bi_ = MULT_I * V_b_bi_ * Grbpb;
        I_b_dbulk_ = MULT_I * V_b_dbulk_ * Grbdb;
        I_bi_dbulk_ = MULT_I * V_bi_dbulk_ * Grbpd;
        I_sbulk_bi_ = white_noise(Nt * MULT_I * Grbps, "rbps");
        I_sbulk_b_ = white_noise(Nt * MULT_I * Grbsb, "rbsb");
        I_b_bi_ = white_noise(Nt * MULT_I * Grbpb, "rbpb");
        I_dbulk_bi_ = white_noise(Nt * MULT_I * Grbpd, "rbpd");
        I_dbulk_b_ = white_noise(Nt * MULT_I * Grbdb, "rbdb");
    } else {
        V_b_sbulk_ = 0.0;
        V_b_bi_ = 0.0;
        V_b_dbulk_ = 0.0;
    }

    // Diode currents and capacitances
    if (RBODYMOD != 0) {
        I_sbulk_si_ = devsign * MULT_I * Ibs + V_sbulk_si_ * MULT_I * gmin;
        I_sbulk_si_ = devsign * ddt(MULT_Q * Qbsj);
        if (RBODYHVMOD == 0) {
            I_dbulk_di_ = devsign * MULT_I * Ibd + V_dbulk_di_ * MULT_I * gmin;
            I_dbulk_di_ = devsign * ddt(MULT_Q * Qbdj);
        }
    } else {
        I_bi_si_ = devsign * MULT_I * Ibs + V_bi_si_ * MULT_I * gmin;
        I_bi_di_ = devsign * MULT_I * Ibd + V_bi_di_ * MULT_I * gmin;
        I_bi_si_ = devsign * ddt(MULT_Q * Qbsj);
        I_bi_di_ = devsign * ddt(MULT_Q * Qbdj);
    }
    if (RBODYMOD != 0 && RBODYHVMOD == 1) {
        I_ddbulk_d_ = V_ddbulk_d_ * MULT_I * Grdb;
        I_ddbulk_d_ = white_noise(Nt * MULT_I * Grdb, "rdb");
    } else {
        V_d_ddbulk_ = 0.0;
    }

    // Diode currents and capacitances HV
    if (RBODYMOD != 0 && RBODYHVMOD == 1) {
        I_dbulk_di_ = devsign * MULT_I * Ibd + (1.0 - XPART) * MULT_I * V_dbulk_di_ * gmin;
        I_dbulk_ddbulk_ = devsign * MULT_I * Ibd_ext + XPART * MULT_I * V_dbulk_ddbulk_ * gmin;
        I_dbulk_di_ = devsign * ddt(MULT_Q * Qbdj);
        I_dbulk_ddbulk_ = devsign * ddt(MULT_Q * Qbdj_ext);
    }
}

int main()
{
    int NODE_MAX = 16;
    int gnd = 0;
    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;
    int t = 1;

    double* V;
    double* I;

    return 0;
}
