// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vdoomsfx_core.h for the primary calling header

#ifndef VERILATED_VDOOMSFX_CORE___024ROOT_H_
#define VERILATED_VDOOMSFX_CORE___024ROOT_H_  // guard

#include "verilated.h"


class Vdoomsfx_core__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vdoomsfx_core___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk,0,0);
        VL_IN8(rst,0,0);
        VL_IN8(tick,0,0);
        VL_IN8(ce_lo_n,0,0);
        VL_IN8(oe_n,0,0);
        VL_OUT8(area_rd,0,0);
        VL_OUT8(r_oe,0,0);
        VL_OUT8(s_oe,0,0);
        VL_IN8(s_busy,0,0);
        CData/*0:0*/ doomsfx_core__DOT__win_rd;
        CData/*3:0*/ doomsfx_core__DOT__cst;
        CData/*7:0*/ doomsfx_core__DOT__lastop;
        CData/*5:0*/ doomsfx_core__DOT__v_on;
        CData/*5:0*/ doomsfx_core__DOT__v_look;
        CData/*7:0*/ doomsfx_core__DOT__p_op;
        CData/*2:0*/ doomsfx_core__DOT__p_need;
        CData/*2:0*/ doomsfx_core__DOT__p_got;
        CData/*1:0*/ doomsfx_core__DOT__f_wr;
        CData/*1:0*/ doomsfx_core__DOT__f_rd;
        CData/*2:0*/ doomsfx_core__DOT__f_n;
        CData/*0:0*/ doomsfx_core__DOT__push;
        CData/*0:0*/ doomsfx_core__DOT__pop;
        CData/*0:0*/ doomsfx_core__DOT__n_bad_inc;
        CData/*6:0*/ doomsfx_core__DOT__room;
        CData/*6:0*/ doomsfx_core__DOT__mix;
        CData/*0:0*/ doomsfx_core__DOT__m_on;
        CData/*0:0*/ doomsfx_core__DOT__m_start;
        CData/*0:0*/ doomsfx_core__DOT__m_loop;
        CData/*0:0*/ doomsfx_core__DOT__m_phase;
        CData/*6:0*/ doomsfx_core__DOT__m_vol;
        CData/*6:0*/ doomsfx_core__DOT__m_idx;
        CData/*3:0*/ doomsfx_core__DOT__m_nib;
        CData/*0:0*/ doomsfx_core__DOT__m_st;
        CData/*0:0*/ doomsfx_core__DOT__m_low;
        CData/*0:0*/ doomsfx_core__DOT__m_hi;
        CData/*6:0*/ doomsfx_core__DOT__m_idxr;
        CData/*3:0*/ doomsfx_core__DOT__m_nibr;
        CData/*0:0*/ doomsfx_core__DOT__m_stream;
        CData/*0:0*/ doomsfx_core__DOT__m_sact;
        CData/*2:0*/ doomsfx_core__DOT__m_hc;
        CData/*6:0*/ doomsfx_core__DOT__mf_r;
        CData/*6:0*/ doomsfx_core__DOT__mf_w;
        CData/*7:0*/ doomsfx_core__DOT__mf_n;
        CData/*0:0*/ doomsfx_core__DOT__mf_we;
        CData/*1:0*/ doomsfx_core__DOT__bsy;
        CData/*0:0*/ doomsfx_core__DOT__pbad;
        CData/*2:0*/ doomsfx_core__DOT__pcnt;
        CData/*0:0*/ doomsfx_core__DOT__m_needw;
        CData/*7:0*/ doomsfx_core__DOT__ima_dec__Vstatic__ni;
        CData/*0:0*/ doomsfx_core__DOT__l_we;
        CData/*5:0*/ doomsfx_core__DOT__st;
        CData/*5:0*/ doomsfx_core__DOT__ret;
        CData/*2:0*/ doomsfx_core__DOT__vi;
        CData/*2:0*/ doomsfx_core__DOT__lk;
        CData/*2:0*/ doomsfx_core__DOT__rcnt;
        CData/*0:0*/ doomsfx_core__DOT__pend_tick;
        CData/*6:0*/ doomsfx_core__DOT__c_vl;
        CData/*6:0*/ doomsfx_core__DOT__c_vr;
        CData/*6:0*/ doomsfx_core__DOT__c_mu;
        CData/*6:0*/ doomsfx_core__DOT__c_se;
        CData/*6:0*/ doomsfx_core__DOT__c_id;
        CData/*7:0*/ doomsfx_core__DOT__c_fr;
        CData/*0:0*/ doomsfx_core__DOT__c_last;
        CData/*1:0*/ doomsfx_core__DOT__parse__DOT__inc;
    };
    struct {
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_h9c8884c7__0;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h3b229d9c__0;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h843dc62b__0;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_h7c8f5bfd__0;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_hea775bc4__0;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_h6079191e__0;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_h7a77ab44__0;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_hb7262f65__0;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_hea775bc4__1;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_h6079191e__1;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_h7a77ab44__1;
        CData/*6:0*/ doomsfx_core__DOT____Vlvbound_hb7262f65__1;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h3b229d9c__1;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h843dc62b__1;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h79f7a834__0;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h9cda43b8__0;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h9cda43b8__1;
        CData/*0:0*/ doomsfx_core__DOT____Vlvbound_h9cda43b8__2;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __VactContinue;
        VL_OUT16(q,15,0);
        VL_IN16(rom1_do,15,0);
        VL_IN16(sram_do,15,0);
        VL_OUT16(snd_l,15,0);
        VL_OUT16(snd_r,15,0);
        SData/*15:0*/ doomsfx_core__DOT__n_cmds;
        SData/*15:0*/ doomsfx_core__DOT__n_bad;
        SData/*15:0*/ doomsfx_core__DOT__n_ticks;
        SData/*15:0*/ doomsfx_core__DOT__count;
        SData/*13:0*/ doomsfx_core__DOT__dl1;
        SData/*13:0*/ doomsfx_core__DOT__dl2;
        SData/*14:0*/ doomsfx_core__DOT__m_stp;
        SData/*14:0*/ doomsfx_core__DOT__m_stpr;
        SData/*15:0*/ doomsfx_core__DOT__m_cw;
        SData/*15:0*/ doomsfx_core__DOT__m_magic;
        SData/*15:0*/ doomsfx_core__DOT__m_lenhi;
        SData/*15:0*/ doomsfx_core__DOT__m_held;
        SData/*15:0*/ doomsfx_core__DOT__mf_q;
        SData/*15:0*/ doomsfx_core__DOT__mf_d;
        SData/*13:0*/ doomsfx_core__DOT__l_a;
        SData/*15:0*/ doomsfx_core__DOT__l_q;
        SData/*15:0*/ doomsfx_core__DOT__l_d;
        SData/*13:0*/ doomsfx_core__DOT__w;
        SData/*15:0*/ doomsfx_core__DOT__rq;
        SData/*15:0*/ doomsfx_core__DOT__tl;
        SData/*15:0*/ doomsfx_core__DOT__tr;
        SData/*15:0*/ doomsfx_core__DOT__magic;
        SData/*13:0*/ doomsfx_core__DOT__c_pi;
        SData/*8:0*/ doomsfx_core__DOT__c_k;
        SData/*13:0*/ doomsfx_core__DOT____Vlvbound_h14c12720__0;
        SData/*13:0*/ doomsfx_core__DOT____Vlvbound_h14c12720__1;
        VL_IN(addr,23,0);
        VL_OUT(r_addr,22,0);
        VL_OUT(s_addr,17,0);
        IData/*16:0*/ doomsfx_core__DOT__m_pred;
        IData/*16:0*/ doomsfx_core__DOT__m_prev2;
        IData/*31:0*/ doomsfx_core__DOT__m_pos;
        IData/*31:0*/ doomsfx_core__DOT__m_len;
        IData/*16:0*/ doomsfx_core__DOT__m_out;
        IData/*16:0*/ doomsfx_core__DOT__m_predr;
        IData/*16:0*/ doomsfx_core__DOT__m_prev2r;
        IData/*16:0*/ doomsfx_core__DOT__m_outr;
    };
    struct {
        IData/*31:0*/ doomsfx_core__DOT__m_base;
        IData/*17:0*/ doomsfx_core__DOT__m_rp;
        IData/*17:0*/ doomsfx_core__DOT__ima_dec__Vstatic__dlt;
        IData/*17:0*/ doomsfx_core__DOT__ima_dec__Vstatic__np;
        IData/*31:0*/ doomsfx_core__DOT__accl;
        IData/*31:0*/ doomsfx_core__DOT__accr;
        IData/*31:0*/ doomsfx_core__DOT__send;
        IData/*16:0*/ doomsfx_core__DOT__s0;
        IData/*16:0*/ doomsfx_core__DOT__s1;
        IData/*17:0*/ doomsfx_core__DOT__dd;
        IData/*17:0*/ doomsfx_core__DOT__x;
        IData/*17:0*/ doomsfx_core__DOT__y;
        IData/*18:0*/ doomsfx_core__DOT__e;
        IData/*27:0*/ doomsfx_core__DOT__pr;
        IData/*29:0*/ doomsfx_core__DOT__pk;
        IData/*26:0*/ doomsfx_core__DOT__pl;
        IData/*26:0*/ doomsfx_core__DOT__prr;
        IData/*26:0*/ doomsfx_core__DOT__ps;
        IData/*31:0*/ doomsfx_core__DOT__ol;
        IData/*31:0*/ doomsfx_core__DOT__orr;
        IData/*31:0*/ doomsfx_core__DOT__ln;
        IData/*31:0*/ doomsfx_core__DOT__fb;
        IData/*31:0*/ doomsfx_core__DOT__tmp;
        IData/*31:0*/ doomsfx_core__DOT__pk2;
        IData/*31:0*/ doomsfx_core__DOT__pk3;
        IData/*31:0*/ doomsfx_core__DOT__c_start;
        IData/*31:0*/ doomsfx_core__DOT__c_len;
        IData/*31:0*/ doomsfx_core__DOT__c_pos;
        IData/*31:0*/ doomsfx_core__DOT__c_idx;
        IData/*31:0*/ doomsfx_core__DOT__c_a;
        IData/*17:0*/ doomsfx_core__DOT__c_y;
        IData/*31:0*/ doomsfx_core__DOT__ea;
        IData/*23:0*/ doomsfx_core__DOT__mdec__DOT__dq;
        IData/*23:0*/ doomsfx_core__DOT__mdecr__DOT__dq;
        IData/*16:0*/ doomsfx_core__DOT__mend__DOT__ol2;
        IData/*16:0*/ doomsfx_core__DOT__mend__DOT__or2;
        IData/*31:0*/ doomsfx_core__DOT__mvol__DOT__mo;
        IData/*31:0*/ doomsfx_core__DOT__mvol__DOT__mv;
        IData/*31:0*/ doomsfx_core__DOT__mvolr__DOT__mo;
        IData/*31:0*/ doomsfx_core__DOT__mvolr__DOT__mv;
        IData/*31:0*/ doomsfx_core__DOT____Vlvbound_h166d90d3__0;
        IData/*17:0*/ doomsfx_core__DOT____Vlvbound_h62d9f09f__0;
        IData/*31:0*/ doomsfx_core__DOT____Vlvbound_h28138821__0;
        IData/*31:0*/ doomsfx_core__DOT____Vlvbound_hb2dcfb1d__0;
        IData/*17:0*/ doomsfx_core__DOT____Vlvbound_h27055280__0;
        IData/*31:0*/ doomsfx_core__DOT____Vlvbound_h52962fb4__0;
        IData/*31:0*/ __VactIterCount;
        QData/*62:0*/ doomsfx_core__DOT__push_w;
        QData/*62:0*/ doomsfx_core__DOT__cw;
        VlUnpacked<CData/*6:0*/, 7> doomsfx_core__DOT__p_a;
        VlUnpacked<QData/*62:0*/, 4> doomsfx_core__DOT__fifo;
        VlUnpacked<CData/*6:0*/, 6> doomsfx_core__DOT__v_id;
        VlUnpacked<CData/*6:0*/, 6> doomsfx_core__DOT__v_vl;
        VlUnpacked<CData/*6:0*/, 6> doomsfx_core__DOT__v_vr;
        VlUnpacked<CData/*6:0*/, 6> doomsfx_core__DOT__v_mu;
        VlUnpacked<CData/*6:0*/, 6> doomsfx_core__DOT__v_se;
        VlUnpacked<SData/*13:0*/, 6> doomsfx_core__DOT__v_pi;
        VlUnpacked<IData/*31:0*/, 6> doomsfx_core__DOT__v_start;
        VlUnpacked<IData/*31:0*/, 6> doomsfx_core__DOT__v_len;
        VlUnpacked<IData/*31:0*/, 6> doomsfx_core__DOT__v_pos;
        VlUnpacked<IData/*17:0*/, 6> doomsfx_core__DOT__v_y;
        VlUnpacked<SData/*15:0*/, 128> doomsfx_core__DOT__mfifo;
        VlUnpacked<SData/*15:0*/, 16384> doomsfx_core__DOT__line;
    };
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vdoomsfx_core__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vdoomsfx_core___024root(Vdoomsfx_core__Syms* symsp, const char* v__name);
    ~Vdoomsfx_core___024root();
    VL_UNCOPYABLE(Vdoomsfx_core___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
