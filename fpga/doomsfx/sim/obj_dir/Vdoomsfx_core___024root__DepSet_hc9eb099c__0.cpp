// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdoomsfx_core.h for the primary calling header

#include "Vdoomsfx_core__pch.h"
#include "Vdoomsfx_core___024root.h"

VL_INLINE_OPT void Vdoomsfx_core___024root___ico_sequent__TOP__0(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___ico_sequent__TOP__0\n"); );
    // Body
    vlSelf->doomsfx_core__DOT__win_rd = ((~ (IData)(vlSelf->oe_n)) 
                                         & ((~ (IData)(vlSelf->ce_lo_n)) 
                                            & (0x3ffc00U 
                                               == (0x3ffc00U 
                                                   & vlSelf->addr))));
    vlSelf->area_rd = ((IData)(vlSelf->doomsfx_core__DOT__win_rd) 
                       & (vlSelf->addr >> 9U));
}

void Vdoomsfx_core___024root___eval_ico(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vdoomsfx_core___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void Vdoomsfx_core___024root___eval_triggers__ico(Vdoomsfx_core___024root* vlSelf);

bool Vdoomsfx_core___024root___eval_phase__ico(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vdoomsfx_core___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vdoomsfx_core___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vdoomsfx_core___024root___eval_act(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_act\n"); );
}

VL_INLINE_OPT void Vdoomsfx_core___024root___nba_sequent__TOP__0(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___nba_sequent__TOP__0\n"); );
    // Init
    CData/*2:0*/ __Vfunc_doomsfx_core__DOT__nargs__0__Vfuncout;
    __Vfunc_doomsfx_core__DOT__nargs__0__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_doomsfx_core__DOT__nargs__0__op;
    __Vfunc_doomsfx_core__DOT__nargs__0__op = 0;
    CData/*2:0*/ __Vfunc_doomsfx_core__DOT__nargs__1__Vfuncout;
    __Vfunc_doomsfx_core__DOT__nargs__1__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_doomsfx_core__DOT__nargs__1__op;
    __Vfunc_doomsfx_core__DOT__nargs__1__op = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__2__word;
    __Vtask_doomsfx_core__DOT__psram__2__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__3__word;
    __Vtask_doomsfx_core__DOT__psram__3__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__4__word;
    __Vtask_doomsfx_core__DOT__psram__4__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__5__word;
    __Vtask_doomsfx_core__DOT__psram__5__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__6__word;
    __Vtask_doomsfx_core__DOT__psram__6__word = 0;
    SData/*14:0*/ __Vfunc_doomsfx_core__DOT__ima_step__7__Vfuncout;
    __Vfunc_doomsfx_core__DOT__ima_step__7__Vfuncout = 0;
    CData/*6:0*/ __Vfunc_doomsfx_core__DOT__ima_step__7__i;
    __Vfunc_doomsfx_core__DOT__ima_step__7__i = 0;
    SData/*14:0*/ __Vfunc_doomsfx_core__DOT__ima_step__8__Vfuncout;
    __Vfunc_doomsfx_core__DOT__ima_step__8__Vfuncout = 0;
    CData/*6:0*/ __Vfunc_doomsfx_core__DOT__ima_step__8__i;
    __Vfunc_doomsfx_core__DOT__ima_step__8__i = 0;
    IData/*23:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__9__Vfuncout;
    __Vfunc_doomsfx_core__DOT__ima_dec__9__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__9__nib;
    __Vfunc_doomsfx_core__DOT__ima_dec__9__nib = 0;
    SData/*14:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__9__stp;
    __Vfunc_doomsfx_core__DOT__ima_dec__9__stp = 0;
    IData/*16:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__9__pred;
    __Vfunc_doomsfx_core__DOT__ima_dec__9__pred = 0;
    CData/*6:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__9__idx;
    __Vfunc_doomsfx_core__DOT__ima_dec__9__idx = 0;
    IData/*23:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__10__Vfuncout;
    __Vfunc_doomsfx_core__DOT__ima_dec__10__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__10__nib;
    __Vfunc_doomsfx_core__DOT__ima_dec__10__nib = 0;
    SData/*14:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__10__stp;
    __Vfunc_doomsfx_core__DOT__ima_dec__10__stp = 0;
    IData/*16:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__10__pred;
    __Vfunc_doomsfx_core__DOT__ima_dec__10__pred = 0;
    CData/*6:0*/ __Vfunc_doomsfx_core__DOT__ima_dec__10__idx;
    __Vfunc_doomsfx_core__DOT__ima_dec__10__idx = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__12__word;
    __Vtask_doomsfx_core__DOT__psram__12__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__13__word;
    __Vtask_doomsfx_core__DOT__psram__13__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__14__word;
    __Vtask_doomsfx_core__DOT__psram__14__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__15__word;
    __Vtask_doomsfx_core__DOT__psram__15__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__16__word;
    __Vtask_doomsfx_core__DOT__psram__16__word = 0;
    IData/*31:0*/ __Vtask_doomsfx_core__DOT__psram__18__word;
    __Vtask_doomsfx_core__DOT__psram__18__word = 0;
    SData/*15:0*/ __Vfunc_doomsfx_core__DOT__clamp16__19__Vfuncout;
    __Vfunc_doomsfx_core__DOT__clamp16__19__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_doomsfx_core__DOT__clamp16__19__v;
    __Vfunc_doomsfx_core__DOT__clamp16__19__v = 0;
    SData/*15:0*/ __Vfunc_doomsfx_core__DOT__clamp16__20__Vfuncout;
    __Vfunc_doomsfx_core__DOT__clamp16__20__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_doomsfx_core__DOT__clamp16__20__v;
    __Vfunc_doomsfx_core__DOT__clamp16__20__v = 0;
    SData/*15:0*/ __Vfunc_doomsfx_core__DOT__clamp16__21__Vfuncout;
    __Vfunc_doomsfx_core__DOT__clamp16__21__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_doomsfx_core__DOT__clamp16__21__v;
    __Vfunc_doomsfx_core__DOT__clamp16__21__v = 0;
    CData/*3:0*/ __Vdly__doomsfx_core__DOT__cst;
    __Vdly__doomsfx_core__DOT__cst = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__p_need;
    __Vdly__doomsfx_core__DOT__p_need = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__p_got;
    __Vdly__doomsfx_core__DOT__p_got = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__n_bad;
    __Vdly__doomsfx_core__DOT__n_bad = 0;
    CData/*7:0*/ __Vdly__doomsfx_core__DOT__p_op;
    __Vdly__doomsfx_core__DOT__p_op = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__p_a__v0;
    __Vdlyvdim0__doomsfx_core__DOT__p_a__v0 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__p_a__v0;
    __Vdlyvval__doomsfx_core__DOT__p_a__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__p_a__v0;
    __Vdlyvset__doomsfx_core__DOT__p_a__v0 = 0;
    CData/*1:0*/ __Vdly__doomsfx_core__DOT__f_wr;
    __Vdly__doomsfx_core__DOT__f_wr = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__f_n;
    __Vdly__doomsfx_core__DOT__f_n = 0;
    CData/*1:0*/ __Vdlyvdim0__doomsfx_core__DOT__fifo__v0;
    __Vdlyvdim0__doomsfx_core__DOT__fifo__v0 = 0;
    QData/*62:0*/ __Vdlyvval__doomsfx_core__DOT__fifo__v0;
    __Vdlyvval__doomsfx_core__DOT__fifo__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__fifo__v0;
    __Vdlyvset__doomsfx_core__DOT__fifo__v0 = 0;
    CData/*1:0*/ __Vdly__doomsfx_core__DOT__f_rd;
    __Vdly__doomsfx_core__DOT__f_rd = 0;
    CData/*6:0*/ __Vdlyvdim0__doomsfx_core__DOT__mfifo__v0;
    __Vdlyvdim0__doomsfx_core__DOT__mfifo__v0 = 0;
    SData/*15:0*/ __Vdlyvval__doomsfx_core__DOT__mfifo__v0;
    __Vdlyvval__doomsfx_core__DOT__mfifo__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__mfifo__v0;
    __Vdlyvset__doomsfx_core__DOT__mfifo__v0 = 0;
    CData/*1:0*/ __Vdly__doomsfx_core__DOT__bsy;
    __Vdly__doomsfx_core__DOT__bsy = 0;
    SData/*13:0*/ __Vdlyvdim0__doomsfx_core__DOT__line__v0;
    __Vdlyvdim0__doomsfx_core__DOT__line__v0 = 0;
    SData/*15:0*/ __Vdlyvval__doomsfx_core__DOT__line__v0;
    __Vdlyvval__doomsfx_core__DOT__line__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__line__v0;
    __Vdlyvset__doomsfx_core__DOT__line__v0 = 0;
    CData/*5:0*/ __Vdly__doomsfx_core__DOT__st;
    __Vdly__doomsfx_core__DOT__st = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__pend_tick;
    __Vdly__doomsfx_core__DOT__pend_tick = 0;
    CData/*5:0*/ __Vdly__doomsfx_core__DOT__v_on;
    __Vdly__doomsfx_core__DOT__v_on = 0;
    CData/*5:0*/ __Vdly__doomsfx_core__DOT__v_look;
    __Vdly__doomsfx_core__DOT__v_look = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__room;
    __Vdly__doomsfx_core__DOT__room = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__mix;
    __Vdly__doomsfx_core__DOT__mix = 0;
    SData/*13:0*/ __Vdly__doomsfx_core__DOT__w;
    __Vdly__doomsfx_core__DOT__w = 0;
    SData/*13:0*/ __Vdly__doomsfx_core__DOT__dl1;
    __Vdly__doomsfx_core__DOT__dl1 = 0;
    SData/*13:0*/ __Vdly__doomsfx_core__DOT__dl2;
    __Vdly__doomsfx_core__DOT__dl2 = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_on;
    __Vdly__doomsfx_core__DOT__m_on = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_start;
    __Vdly__doomsfx_core__DOT__m_start = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__m_vol;
    __Vdly__doomsfx_core__DOT__m_vol = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_loop;
    __Vdly__doomsfx_core__DOT__m_loop = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_phase;
    __Vdly__doomsfx_core__DOT__m_phase = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_st;
    __Vdly__doomsfx_core__DOT__m_st = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_hi;
    __Vdly__doomsfx_core__DOT__m_hi = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_stream;
    __Vdly__doomsfx_core__DOT__m_stream = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__m_sact;
    __Vdly__doomsfx_core__DOT__m_sact = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__m_hc;
    __Vdly__doomsfx_core__DOT__m_hc = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__mf_r;
    __Vdly__doomsfx_core__DOT__mf_r = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__mf_w;
    __Vdly__doomsfx_core__DOT__mf_w = 0;
    CData/*7:0*/ __Vdly__doomsfx_core__DOT__mf_n;
    __Vdly__doomsfx_core__DOT__mf_n = 0;
    IData/*17:0*/ __Vdly__doomsfx_core__DOT__m_rp;
    __Vdly__doomsfx_core__DOT__m_rp = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__m_held;
    __Vdly__doomsfx_core__DOT__m_held = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__n_cmds;
    __Vdly__doomsfx_core__DOT__n_cmds = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__n_ticks;
    __Vdly__doomsfx_core__DOT__n_ticks = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__count;
    __Vdly__doomsfx_core__DOT__count = 0;
    QData/*62:0*/ __Vdly__doomsfx_core__DOT__cw;
    __Vdly__doomsfx_core__DOT__cw = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__accl;
    __Vdly__doomsfx_core__DOT__accl = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__accr;
    __Vdly__doomsfx_core__DOT__accr = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__send;
    __Vdly__doomsfx_core__DOT__send = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__vi;
    __Vdly__doomsfx_core__DOT__vi = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_vl__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_vl__v0 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_vl__v0;
    __Vdlyvval__doomsfx_core__DOT__v_vl__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_vl__v0;
    __Vdlyvset__doomsfx_core__DOT__v_vl__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_vr__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_vr__v0 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_vr__v0;
    __Vdlyvval__doomsfx_core__DOT__v_vr__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_vr__v0;
    __Vdlyvset__doomsfx_core__DOT__v_vr__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_pi__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_pi__v0 = 0;
    SData/*13:0*/ __Vdlyvval__doomsfx_core__DOT__v_pi__v0;
    __Vdlyvval__doomsfx_core__DOT__v_pi__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_pi__v0;
    __Vdlyvset__doomsfx_core__DOT__v_pi__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_mu__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_mu__v0 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_mu__v0;
    __Vdlyvval__doomsfx_core__DOT__v_mu__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_mu__v0;
    __Vdlyvset__doomsfx_core__DOT__v_mu__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_se__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_se__v0 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_se__v0;
    __Vdlyvval__doomsfx_core__DOT__v_se__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_se__v0;
    __Vdlyvset__doomsfx_core__DOT__v_se__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_id__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_id__v0 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_id__v0;
    __Vdlyvval__doomsfx_core__DOT__v_id__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_id__v0;
    __Vdlyvset__doomsfx_core__DOT__v_id__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_vl__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_vl__v1 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_vl__v1;
    __Vdlyvval__doomsfx_core__DOT__v_vl__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_vl__v1;
    __Vdlyvset__doomsfx_core__DOT__v_vl__v1 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_vr__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_vr__v1 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_vr__v1;
    __Vdlyvval__doomsfx_core__DOT__v_vr__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_vr__v1;
    __Vdlyvset__doomsfx_core__DOT__v_vr__v1 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_pi__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_pi__v1 = 0;
    SData/*13:0*/ __Vdlyvval__doomsfx_core__DOT__v_pi__v1;
    __Vdlyvval__doomsfx_core__DOT__v_pi__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_pi__v1;
    __Vdlyvset__doomsfx_core__DOT__v_pi__v1 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_mu__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_mu__v1 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_mu__v1;
    __Vdlyvval__doomsfx_core__DOT__v_mu__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_mu__v1;
    __Vdlyvset__doomsfx_core__DOT__v_mu__v1 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_se__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_se__v1 = 0;
    CData/*6:0*/ __Vdlyvval__doomsfx_core__DOT__v_se__v1;
    __Vdlyvval__doomsfx_core__DOT__v_se__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_se__v1;
    __Vdlyvset__doomsfx_core__DOT__v_se__v1 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_pos__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_pos__v0 = 0;
    IData/*31:0*/ __Vdlyvval__doomsfx_core__DOT__v_pos__v0;
    __Vdlyvval__doomsfx_core__DOT__v_pos__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_pos__v0;
    __Vdlyvset__doomsfx_core__DOT__v_pos__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_y__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_y__v0 = 0;
    IData/*17:0*/ __Vdlyvval__doomsfx_core__DOT__v_y__v0;
    __Vdlyvval__doomsfx_core__DOT__v_y__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_y__v0;
    __Vdlyvset__doomsfx_core__DOT__v_y__v0 = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__tmp;
    __Vdly__doomsfx_core__DOT__tmp = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__pcnt;
    __Vdly__doomsfx_core__DOT__pcnt = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__pbad;
    __Vdly__doomsfx_core__DOT__pbad = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__m_out;
    __Vdly__doomsfx_core__DOT__m_out = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__m_outr;
    __Vdly__doomsfx_core__DOT__m_outr = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__m_magic;
    __Vdly__doomsfx_core__DOT__m_magic = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__m_lenhi;
    __Vdly__doomsfx_core__DOT__m_lenhi = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__m_len;
    __Vdly__doomsfx_core__DOT__m_len = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__m_pos;
    __Vdly__doomsfx_core__DOT__m_pos = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__m_pred;
    __Vdly__doomsfx_core__DOT__m_pred = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__m_idx;
    __Vdly__doomsfx_core__DOT__m_idx = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__m_predr;
    __Vdly__doomsfx_core__DOT__m_predr = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__m_idxr;
    __Vdly__doomsfx_core__DOT__m_idxr = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__m_cw;
    __Vdly__doomsfx_core__DOT__m_cw = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__rq;
    __Vdly__doomsfx_core__DOT__rq = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__lk;
    __Vdly__doomsfx_core__DOT__lk = 0;
    CData/*2:0*/ __Vdly__doomsfx_core__DOT__rcnt;
    __Vdly__doomsfx_core__DOT__rcnt = 0;
    CData/*5:0*/ __Vdly__doomsfx_core__DOT__ret;
    __Vdly__doomsfx_core__DOT__ret = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__magic;
    __Vdly__doomsfx_core__DOT__magic = 0;
    CData/*3:0*/ __Vdly__doomsfx_core__DOT__m_nib;
    __Vdly__doomsfx_core__DOT__m_nib = 0;
    CData/*3:0*/ __Vdly__doomsfx_core__DOT__m_nibr;
    __Vdly__doomsfx_core__DOT__m_nibr = 0;
    SData/*14:0*/ __Vdly__doomsfx_core__DOT__m_stp;
    __Vdly__doomsfx_core__DOT__m_stp = 0;
    SData/*14:0*/ __Vdly__doomsfx_core__DOT__m_stpr;
    __Vdly__doomsfx_core__DOT__m_stpr = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__m_prev2r;
    __Vdly__doomsfx_core__DOT__m_prev2r = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__m_prev2;
    __Vdly__doomsfx_core__DOT__m_prev2 = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__pk2;
    __Vdly__doomsfx_core__DOT__pk2 = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__pk3;
    __Vdly__doomsfx_core__DOT__pk3 = 0;
    SData/*13:0*/ __Vdly__doomsfx_core__DOT__l_a;
    __Vdly__doomsfx_core__DOT__l_a = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__c_start;
    __Vdly__doomsfx_core__DOT__c_start = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__c_len;
    __Vdly__doomsfx_core__DOT__c_len = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__c_pos;
    __Vdly__doomsfx_core__DOT__c_pos = 0;
    SData/*13:0*/ __Vdly__doomsfx_core__DOT__c_pi;
    __Vdly__doomsfx_core__DOT__c_pi = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__c_vl;
    __Vdly__doomsfx_core__DOT__c_vl = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__c_vr;
    __Vdly__doomsfx_core__DOT__c_vr = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__c_mu;
    __Vdly__doomsfx_core__DOT__c_mu = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__c_se;
    __Vdly__doomsfx_core__DOT__c_se = 0;
    IData/*17:0*/ __Vdly__doomsfx_core__DOT__c_y;
    __Vdly__doomsfx_core__DOT__c_y = 0;
    CData/*6:0*/ __Vdly__doomsfx_core__DOT__c_id;
    __Vdly__doomsfx_core__DOT__c_id = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__ea;
    __Vdly__doomsfx_core__DOT__ea = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__c_idx;
    __Vdly__doomsfx_core__DOT__c_idx = 0;
    SData/*8:0*/ __Vdly__doomsfx_core__DOT__c_k;
    __Vdly__doomsfx_core__DOT__c_k = 0;
    CData/*7:0*/ __Vdly__doomsfx_core__DOT__c_fr;
    __Vdly__doomsfx_core__DOT__c_fr = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__c_a;
    __Vdly__doomsfx_core__DOT__c_a = 0;
    CData/*0:0*/ __Vdly__doomsfx_core__DOT__c_last;
    __Vdly__doomsfx_core__DOT__c_last = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_len__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_len__v0 = 0;
    IData/*31:0*/ __Vdlyvval__doomsfx_core__DOT__v_len__v0;
    __Vdlyvval__doomsfx_core__DOT__v_len__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_len__v0;
    __Vdlyvset__doomsfx_core__DOT__v_len__v0 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_len__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_len__v1 = 0;
    IData/*31:0*/ __Vdlyvval__doomsfx_core__DOT__v_len__v1;
    __Vdlyvval__doomsfx_core__DOT__v_len__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_len__v1;
    __Vdlyvset__doomsfx_core__DOT__v_len__v1 = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_start__v0;
    __Vdlyvdim0__doomsfx_core__DOT__v_start__v0 = 0;
    IData/*31:0*/ __Vdlyvval__doomsfx_core__DOT__v_start__v0;
    __Vdlyvval__doomsfx_core__DOT__v_start__v0 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_start__v0;
    __Vdlyvset__doomsfx_core__DOT__v_start__v0 = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__s0;
    __Vdly__doomsfx_core__DOT__s0 = 0;
    IData/*16:0*/ __Vdly__doomsfx_core__DOT__s1;
    __Vdly__doomsfx_core__DOT__s1 = 0;
    IData/*17:0*/ __Vdly__doomsfx_core__DOT__dd;
    __Vdly__doomsfx_core__DOT__dd = 0;
    IData/*27:0*/ __Vdly__doomsfx_core__DOT__pr;
    __Vdly__doomsfx_core__DOT__pr = 0;
    IData/*17:0*/ __Vdly__doomsfx_core__DOT__x;
    __Vdly__doomsfx_core__DOT__x = 0;
    IData/*18:0*/ __Vdly__doomsfx_core__DOT__e;
    __Vdly__doomsfx_core__DOT__e = 0;
    IData/*29:0*/ __Vdly__doomsfx_core__DOT__pk;
    __Vdly__doomsfx_core__DOT__pk = 0;
    IData/*17:0*/ __Vdly__doomsfx_core__DOT__y;
    __Vdly__doomsfx_core__DOT__y = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_y__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_y__v1 = 0;
    IData/*17:0*/ __Vdlyvval__doomsfx_core__DOT__v_y__v1;
    __Vdlyvval__doomsfx_core__DOT__v_y__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_y__v1;
    __Vdlyvset__doomsfx_core__DOT__v_y__v1 = 0;
    IData/*26:0*/ __Vdly__doomsfx_core__DOT__pl;
    __Vdly__doomsfx_core__DOT__pl = 0;
    IData/*26:0*/ __Vdly__doomsfx_core__DOT__prr;
    __Vdly__doomsfx_core__DOT__prr = 0;
    IData/*26:0*/ __Vdly__doomsfx_core__DOT__ps;
    __Vdly__doomsfx_core__DOT__ps = 0;
    CData/*2:0*/ __Vdlyvdim0__doomsfx_core__DOT__v_pos__v1;
    __Vdlyvdim0__doomsfx_core__DOT__v_pos__v1 = 0;
    IData/*31:0*/ __Vdlyvval__doomsfx_core__DOT__v_pos__v1;
    __Vdlyvval__doomsfx_core__DOT__v_pos__v1 = 0;
    CData/*0:0*/ __Vdlyvset__doomsfx_core__DOT__v_pos__v1;
    __Vdlyvset__doomsfx_core__DOT__v_pos__v1 = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__tl;
    __Vdly__doomsfx_core__DOT__tl = 0;
    SData/*15:0*/ __Vdly__doomsfx_core__DOT__tr;
    __Vdly__doomsfx_core__DOT__tr = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__fb;
    __Vdly__doomsfx_core__DOT__fb = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__ol;
    __Vdly__doomsfx_core__DOT__ol = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__orr;
    __Vdly__doomsfx_core__DOT__orr = 0;
    IData/*31:0*/ __Vdly__doomsfx_core__DOT__ln;
    __Vdly__doomsfx_core__DOT__ln = 0;
    // Body
    __Vdly__doomsfx_core__DOT__bsy = vlSelf->doomsfx_core__DOT__bsy;
    __Vdly__doomsfx_core__DOT__f_rd = vlSelf->doomsfx_core__DOT__f_rd;
    __Vdly__doomsfx_core__DOT__cst = vlSelf->doomsfx_core__DOT__cst;
    __Vdly__doomsfx_core__DOT__ln = vlSelf->doomsfx_core__DOT__ln;
    __Vdly__doomsfx_core__DOT__orr = vlSelf->doomsfx_core__DOT__orr;
    __Vdly__doomsfx_core__DOT__ol = vlSelf->doomsfx_core__DOT__ol;
    __Vdly__doomsfx_core__DOT__fb = vlSelf->doomsfx_core__DOT__fb;
    __Vdly__doomsfx_core__DOT__tr = vlSelf->doomsfx_core__DOT__tr;
    __Vdly__doomsfx_core__DOT__tl = vlSelf->doomsfx_core__DOT__tl;
    __Vdly__doomsfx_core__DOT__ps = vlSelf->doomsfx_core__DOT__ps;
    __Vdly__doomsfx_core__DOT__prr = vlSelf->doomsfx_core__DOT__prr;
    __Vdly__doomsfx_core__DOT__pl = vlSelf->doomsfx_core__DOT__pl;
    __Vdly__doomsfx_core__DOT__y = vlSelf->doomsfx_core__DOT__y;
    __Vdly__doomsfx_core__DOT__pk = vlSelf->doomsfx_core__DOT__pk;
    __Vdly__doomsfx_core__DOT__e = vlSelf->doomsfx_core__DOT__e;
    __Vdly__doomsfx_core__DOT__x = vlSelf->doomsfx_core__DOT__x;
    __Vdly__doomsfx_core__DOT__pr = vlSelf->doomsfx_core__DOT__pr;
    __Vdly__doomsfx_core__DOT__dd = vlSelf->doomsfx_core__DOT__dd;
    __Vdly__doomsfx_core__DOT__s1 = vlSelf->doomsfx_core__DOT__s1;
    __Vdly__doomsfx_core__DOT__s0 = vlSelf->doomsfx_core__DOT__s0;
    __Vdly__doomsfx_core__DOT__c_last = vlSelf->doomsfx_core__DOT__c_last;
    __Vdly__doomsfx_core__DOT__c_a = vlSelf->doomsfx_core__DOT__c_a;
    __Vdly__doomsfx_core__DOT__c_fr = vlSelf->doomsfx_core__DOT__c_fr;
    __Vdly__doomsfx_core__DOT__c_k = vlSelf->doomsfx_core__DOT__c_k;
    __Vdly__doomsfx_core__DOT__c_idx = vlSelf->doomsfx_core__DOT__c_idx;
    __Vdly__doomsfx_core__DOT__ea = vlSelf->doomsfx_core__DOT__ea;
    __Vdly__doomsfx_core__DOT__c_id = vlSelf->doomsfx_core__DOT__c_id;
    __Vdly__doomsfx_core__DOT__c_y = vlSelf->doomsfx_core__DOT__c_y;
    __Vdly__doomsfx_core__DOT__c_se = vlSelf->doomsfx_core__DOT__c_se;
    __Vdly__doomsfx_core__DOT__c_mu = vlSelf->doomsfx_core__DOT__c_mu;
    __Vdly__doomsfx_core__DOT__c_vr = vlSelf->doomsfx_core__DOT__c_vr;
    __Vdly__doomsfx_core__DOT__c_vl = vlSelf->doomsfx_core__DOT__c_vl;
    __Vdly__doomsfx_core__DOT__c_pi = vlSelf->doomsfx_core__DOT__c_pi;
    __Vdly__doomsfx_core__DOT__c_pos = vlSelf->doomsfx_core__DOT__c_pos;
    __Vdly__doomsfx_core__DOT__c_len = vlSelf->doomsfx_core__DOT__c_len;
    __Vdly__doomsfx_core__DOT__c_start = vlSelf->doomsfx_core__DOT__c_start;
    __Vdly__doomsfx_core__DOT__l_a = vlSelf->doomsfx_core__DOT__l_a;
    __Vdly__doomsfx_core__DOT__pk3 = vlSelf->doomsfx_core__DOT__pk3;
    __Vdly__doomsfx_core__DOT__pk2 = vlSelf->doomsfx_core__DOT__pk2;
    __Vdly__doomsfx_core__DOT__m_prev2 = vlSelf->doomsfx_core__DOT__m_prev2;
    __Vdly__doomsfx_core__DOT__m_prev2r = vlSelf->doomsfx_core__DOT__m_prev2r;
    __Vdly__doomsfx_core__DOT__m_stpr = vlSelf->doomsfx_core__DOT__m_stpr;
    __Vdly__doomsfx_core__DOT__m_stp = vlSelf->doomsfx_core__DOT__m_stp;
    __Vdly__doomsfx_core__DOT__m_nibr = vlSelf->doomsfx_core__DOT__m_nibr;
    __Vdly__doomsfx_core__DOT__m_nib = vlSelf->doomsfx_core__DOT__m_nib;
    __Vdly__doomsfx_core__DOT__magic = vlSelf->doomsfx_core__DOT__magic;
    __Vdly__doomsfx_core__DOT__ret = vlSelf->doomsfx_core__DOT__ret;
    __Vdly__doomsfx_core__DOT__rcnt = vlSelf->doomsfx_core__DOT__rcnt;
    __Vdly__doomsfx_core__DOT__lk = vlSelf->doomsfx_core__DOT__lk;
    __Vdly__doomsfx_core__DOT__rq = vlSelf->doomsfx_core__DOT__rq;
    __Vdly__doomsfx_core__DOT__m_cw = vlSelf->doomsfx_core__DOT__m_cw;
    __Vdly__doomsfx_core__DOT__m_idxr = vlSelf->doomsfx_core__DOT__m_idxr;
    __Vdly__doomsfx_core__DOT__m_predr = vlSelf->doomsfx_core__DOT__m_predr;
    __Vdly__doomsfx_core__DOT__m_idx = vlSelf->doomsfx_core__DOT__m_idx;
    __Vdly__doomsfx_core__DOT__m_pred = vlSelf->doomsfx_core__DOT__m_pred;
    __Vdly__doomsfx_core__DOT__m_len = vlSelf->doomsfx_core__DOT__m_len;
    __Vdly__doomsfx_core__DOT__m_lenhi = vlSelf->doomsfx_core__DOT__m_lenhi;
    __Vdly__doomsfx_core__DOT__m_magic = vlSelf->doomsfx_core__DOT__m_magic;
    __Vdly__doomsfx_core__DOT__m_outr = vlSelf->doomsfx_core__DOT__m_outr;
    __Vdly__doomsfx_core__DOT__m_out = vlSelf->doomsfx_core__DOT__m_out;
    __Vdly__doomsfx_core__DOT__pbad = vlSelf->doomsfx_core__DOT__pbad;
    __Vdly__doomsfx_core__DOT__pcnt = vlSelf->doomsfx_core__DOT__pcnt;
    __Vdly__doomsfx_core__DOT__tmp = vlSelf->doomsfx_core__DOT__tmp;
    __Vdly__doomsfx_core__DOT__vi = vlSelf->doomsfx_core__DOT__vi;
    __Vdly__doomsfx_core__DOT__send = vlSelf->doomsfx_core__DOT__send;
    __Vdly__doomsfx_core__DOT__accr = vlSelf->doomsfx_core__DOT__accr;
    __Vdly__doomsfx_core__DOT__accl = vlSelf->doomsfx_core__DOT__accl;
    __Vdly__doomsfx_core__DOT__cw = vlSelf->doomsfx_core__DOT__cw;
    __Vdly__doomsfx_core__DOT__count = vlSelf->doomsfx_core__DOT__count;
    __Vdly__doomsfx_core__DOT__n_ticks = vlSelf->doomsfx_core__DOT__n_ticks;
    __Vdly__doomsfx_core__DOT__n_cmds = vlSelf->doomsfx_core__DOT__n_cmds;
    __Vdly__doomsfx_core__DOT__m_held = vlSelf->doomsfx_core__DOT__m_held;
    __Vdly__doomsfx_core__DOT__m_rp = vlSelf->doomsfx_core__DOT__m_rp;
    __Vdly__doomsfx_core__DOT__mf_n = vlSelf->doomsfx_core__DOT__mf_n;
    __Vdly__doomsfx_core__DOT__mf_w = vlSelf->doomsfx_core__DOT__mf_w;
    __Vdly__doomsfx_core__DOT__mf_r = vlSelf->doomsfx_core__DOT__mf_r;
    __Vdly__doomsfx_core__DOT__m_hc = vlSelf->doomsfx_core__DOT__m_hc;
    __Vdly__doomsfx_core__DOT__m_sact = vlSelf->doomsfx_core__DOT__m_sact;
    __Vdly__doomsfx_core__DOT__m_stream = vlSelf->doomsfx_core__DOT__m_stream;
    __Vdly__doomsfx_core__DOT__m_hi = vlSelf->doomsfx_core__DOT__m_hi;
    __Vdly__doomsfx_core__DOT__m_phase = vlSelf->doomsfx_core__DOT__m_phase;
    __Vdly__doomsfx_core__DOT__m_loop = vlSelf->doomsfx_core__DOT__m_loop;
    __Vdly__doomsfx_core__DOT__m_vol = vlSelf->doomsfx_core__DOT__m_vol;
    __Vdly__doomsfx_core__DOT__m_start = vlSelf->doomsfx_core__DOT__m_start;
    __Vdly__doomsfx_core__DOT__m_on = vlSelf->doomsfx_core__DOT__m_on;
    __Vdly__doomsfx_core__DOT__dl2 = vlSelf->doomsfx_core__DOT__dl2;
    __Vdly__doomsfx_core__DOT__dl1 = vlSelf->doomsfx_core__DOT__dl1;
    __Vdly__doomsfx_core__DOT__w = vlSelf->doomsfx_core__DOT__w;
    __Vdly__doomsfx_core__DOT__mix = vlSelf->doomsfx_core__DOT__mix;
    __Vdly__doomsfx_core__DOT__room = vlSelf->doomsfx_core__DOT__room;
    __Vdly__doomsfx_core__DOT__v_look = vlSelf->doomsfx_core__DOT__v_look;
    __Vdly__doomsfx_core__DOT__v_on = vlSelf->doomsfx_core__DOT__v_on;
    __Vdlyvset__doomsfx_core__DOT__v_start__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_id__v0 = 0U;
    __Vdly__doomsfx_core__DOT__m_pos = vlSelf->doomsfx_core__DOT__m_pos;
    __Vdly__doomsfx_core__DOT__m_st = vlSelf->doomsfx_core__DOT__m_st;
    __Vdlyvset__doomsfx_core__DOT__v_len__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_len__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_y__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_y__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_pos__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_pos__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_se__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_se__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_mu__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_mu__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_pi__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_pi__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_vr__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_vr__v1 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_vl__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__v_vl__v1 = 0U;
    __Vdly__doomsfx_core__DOT__pend_tick = vlSelf->doomsfx_core__DOT__pend_tick;
    __Vdly__doomsfx_core__DOT__st = vlSelf->doomsfx_core__DOT__st;
    __Vdly__doomsfx_core__DOT__p_op = vlSelf->doomsfx_core__DOT__p_op;
    __Vdly__doomsfx_core__DOT__n_bad = vlSelf->doomsfx_core__DOT__n_bad;
    __Vdly__doomsfx_core__DOT__p_got = vlSelf->doomsfx_core__DOT__p_got;
    __Vdly__doomsfx_core__DOT__p_need = vlSelf->doomsfx_core__DOT__p_need;
    __Vdlyvset__doomsfx_core__DOT__p_a__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__line__v0 = 0U;
    __Vdlyvset__doomsfx_core__DOT__mfifo__v0 = 0U;
    __Vdly__doomsfx_core__DOT__f_wr = vlSelf->doomsfx_core__DOT__f_wr;
    __Vdlyvset__doomsfx_core__DOT__fifo__v0 = 0U;
    __Vdly__doomsfx_core__DOT__f_n = vlSelf->doomsfx_core__DOT__f_n;
    if ((1U & (~ (IData)(vlSelf->rst)))) {
        if ((3U == (7U & (IData)(vlSelf->doomsfx_core__DOT__cst)))) {
            if ((0x100U & vlSelf->addr)) {
                if ((8U <= (0xfU & (vlSelf->addr >> 5U)))) {
                    if ((0U == ([&]() {
                                    __Vfunc_doomsfx_core__DOT__nargs__0__op 
                                        = (0xffU & 
                                           (vlSelf->addr 
                                            >> 1U));
                                    __Vfunc_doomsfx_core__DOT__nargs__0__Vfuncout 
                                        = ((0x80U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                            ? ((0x40U 
                                                & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                ? (
                                                   (0x20U 
                                                    & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                    ? 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 1U
                                                     : 0U)
                                                    : 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 2U
                                                     : 0U))
                                                : (
                                                   (0x20U 
                                                    & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                    ? 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 2U
                                                     : 0U)
                                                    : 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 6U
                                                     : 7U)))
                                            : 0U);
                                }(), (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__Vfuncout)))) {
                    } else {
                    }
                }
            }
        }
    }
    __Vdly__doomsfx_core__DOT__bsy = ((2U & ((IData)(vlSelf->doomsfx_core__DOT__bsy) 
                                             << 1U)) 
                                      | (IData)(vlSelf->s_busy));
    __Vdly__doomsfx_core__DOT__cst = ((0xeU & ((IData)(vlSelf->doomsfx_core__DOT__cst) 
                                               << 1U)) 
                                      | ((IData)(vlSelf->doomsfx_core__DOT__win_rd) 
                                         & (~ (vlSelf->addr 
                                               >> 9U))));
    if (vlSelf->doomsfx_core__DOT__l_we) {
        __Vdlyvval__doomsfx_core__DOT__line__v0 = vlSelf->doomsfx_core__DOT__l_d;
        __Vdlyvset__doomsfx_core__DOT__line__v0 = 1U;
        __Vdlyvdim0__doomsfx_core__DOT__line__v0 = vlSelf->doomsfx_core__DOT__l_a;
    }
    if (vlSelf->doomsfx_core__DOT__mf_we) {
        __Vdlyvval__doomsfx_core__DOT__mfifo__v0 = vlSelf->doomsfx_core__DOT__mf_d;
        __Vdlyvset__doomsfx_core__DOT__mfifo__v0 = 1U;
        __Vdlyvdim0__doomsfx_core__DOT__mfifo__v0 = vlSelf->doomsfx_core__DOT__mf_w;
    }
    vlSelf->q = (0xffffU & ((0x10U & vlSelf->addr) ? 
                            ((8U & vlSelf->addr) ? 0xa55aU
                              : ((4U & vlSelf->addr)
                                  ? 0xa55aU : ((2U 
                                                & vlSelf->addr)
                                                ? (IData)(vlSelf->doomsfx_core__DOT__m_held)
                                                : (vlSelf->doomsfx_core__DOT__m_rp 
                                                   >> 2U))))
                             : ((8U & vlSelf->addr)
                                 ? ((4U & vlSelf->addr)
                                     ? ((2U & vlSelf->addr)
                                         ? (IData)(vlSelf->doomsfx_core__DOT__count)
                                         : (IData)(vlSelf->doomsfx_core__DOT__lastop))
                                     : ((2U & vlSelf->addr)
                                         ? (IData)(vlSelf->doomsfx_core__DOT__n_ticks)
                                         : (IData)(vlSelf->doomsfx_core__DOT__n_bad)))
                                 : ((4U & vlSelf->addr)
                                     ? ((2U & vlSelf->addr)
                                         ? (IData)(vlSelf->doomsfx_core__DOT__n_cmds)
                                         : (((((IData)(vlSelf->doomsfx_core__DOT__m_on) 
                                               | (IData)(vlSelf->doomsfx_core__DOT__m_start)) 
                                              | (IData)(vlSelf->doomsfx_core__DOT__m_sact)) 
                                             << 8U) 
                                            | ((IData)(vlSelf->doomsfx_core__DOT__v_on) 
                                               | (IData)(vlSelf->doomsfx_core__DOT__v_look))))
                                     : ((2U & vlSelf->addr)
                                         ? 6U : 0x5346U)))));
    if (vlSelf->rst) {
        __Vdly__doomsfx_core__DOT__f_rd = 0U;
        __Vdly__doomsfx_core__DOT__f_wr = 0U;
        __Vdly__doomsfx_core__DOT__f_n = 0U;
    } else {
        if (vlSelf->doomsfx_core__DOT__pop) {
            __Vdly__doomsfx_core__DOT__f_rd = (3U & 
                                               ((IData)(1U) 
                                                + (IData)(vlSelf->doomsfx_core__DOT__f_rd)));
        }
        if (((IData)(vlSelf->doomsfx_core__DOT__push) 
             & (4U != (IData)(vlSelf->doomsfx_core__DOT__f_n)))) {
            __Vdlyvval__doomsfx_core__DOT__fifo__v0 
                = vlSelf->doomsfx_core__DOT__push_w;
            __Vdlyvset__doomsfx_core__DOT__fifo__v0 = 1U;
            __Vdlyvdim0__doomsfx_core__DOT__fifo__v0 
                = vlSelf->doomsfx_core__DOT__f_wr;
            __Vdly__doomsfx_core__DOT__f_wr = (3U & 
                                               ((IData)(1U) 
                                                + (IData)(vlSelf->doomsfx_core__DOT__f_wr)));
        }
        __Vdly__doomsfx_core__DOT__f_n = (7U & (((IData)(vlSelf->doomsfx_core__DOT__f_n) 
                                                 + 
                                                 ((IData)(vlSelf->doomsfx_core__DOT__push) 
                                                  & (4U 
                                                     != (IData)(vlSelf->doomsfx_core__DOT__f_n)))) 
                                                - (IData)(vlSelf->doomsfx_core__DOT__pop)));
    }
    vlSelf->doomsfx_core__DOT__f_wr = __Vdly__doomsfx_core__DOT__f_wr;
    if (vlSelf->rst) {
        __Vdly__doomsfx_core__DOT__p_need = 0U;
        __Vdly__doomsfx_core__DOT__p_got = 0U;
        __Vdly__doomsfx_core__DOT__n_bad = 0U;
        vlSelf->doomsfx_core__DOT__push = 0U;
    } else {
        vlSelf->doomsfx_core__DOT__parse__DOT__inc 
            = vlSelf->doomsfx_core__DOT__n_bad_inc;
        vlSelf->doomsfx_core__DOT__push = 0U;
        if ((3U == (7U & (IData)(vlSelf->doomsfx_core__DOT__cst)))) {
            if ((0x100U & vlSelf->addr)) {
                if ((0U != (IData)(vlSelf->doomsfx_core__DOT__p_need))) {
                    vlSelf->doomsfx_core__DOT__parse__DOT__inc 
                        = (3U & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__parse__DOT__inc)));
                }
                __Vdly__doomsfx_core__DOT__p_need = 0U;
                if ((8U <= (0xfU & (vlSelf->addr >> 5U)))) {
                    __Vdly__doomsfx_core__DOT__p_op 
                        = (0xffU & (vlSelf->addr >> 1U));
                    __Vdly__doomsfx_core__DOT__p_got = 0U;
                    if ((0U == ([&]() {
                                    __Vfunc_doomsfx_core__DOT__nargs__0__op 
                                        = (0xffU & 
                                           (vlSelf->addr 
                                            >> 1U));
                                    __Vfunc_doomsfx_core__DOT__nargs__0__Vfuncout 
                                        = ((0x80U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                            ? ((0x40U 
                                                & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                ? (
                                                   (0x20U 
                                                    & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                    ? 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 1U
                                                     : 0U)
                                                    : 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 2U
                                                     : 0U))
                                                : (
                                                   (0x20U 
                                                    & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                    ? 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 2U
                                                     : 0U)
                                                    : 
                                                   ((0x10U 
                                                     & (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__op))
                                                     ? 6U
                                                     : 7U)))
                                            : 0U);
                                }(), (IData)(__Vfunc_doomsfx_core__DOT__nargs__0__Vfuncout)))) {
                        vlSelf->doomsfx_core__DOT__push = 1U;
                        vlSelf->doomsfx_core__DOT__push_w 
                            = ((QData)((IData)((0xffU 
                                                & (vlSelf->addr 
                                                   >> 1U)))) 
                               << 0x37U);
                    } else {
                        __Vfunc_doomsfx_core__DOT__nargs__1__op 
                            = (0xffU & (vlSelf->addr 
                                        >> 1U));
                        __Vfunc_doomsfx_core__DOT__nargs__1__Vfuncout 
                            = ((0x80U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                ? ((0x40U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                    ? ((0x20U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                        ? ((0x10U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                            ? 1U : 0U)
                                        : ((0x10U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                            ? 2U : 0U))
                                    : ((0x20U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                        ? ((0x10U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                            ? 2U : 0U)
                                        : ((0x10U & (IData)(__Vfunc_doomsfx_core__DOT__nargs__1__op))
                                            ? 6U : 7U)))
                                : 0U);
                        __Vdly__doomsfx_core__DOT__p_need 
                            = __Vfunc_doomsfx_core__DOT__nargs__1__Vfuncout;
                    }
                } else {
                    vlSelf->doomsfx_core__DOT__parse__DOT__inc 
                        = (3U & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__parse__DOT__inc)));
                }
            } else if ((0U == (IData)(vlSelf->doomsfx_core__DOT__p_need))) {
                vlSelf->doomsfx_core__DOT__parse__DOT__inc 
                    = (3U & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__parse__DOT__inc)));
            } else {
                vlSelf->doomsfx_core__DOT____Vlvbound_h9c8884c7__0 
                    = (0x7fU & (vlSelf->addr >> 1U));
                if ((6U >= (IData)(vlSelf->doomsfx_core__DOT__p_got))) {
                    __Vdlyvval__doomsfx_core__DOT__p_a__v0 
                        = vlSelf->doomsfx_core__DOT____Vlvbound_h9c8884c7__0;
                    __Vdlyvset__doomsfx_core__DOT__p_a__v0 = 1U;
                    __Vdlyvdim0__doomsfx_core__DOT__p_a__v0 
                        = vlSelf->doomsfx_core__DOT__p_got;
                }
                __Vdly__doomsfx_core__DOT__p_got = 
                    (7U & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__p_got)));
                if (((7U & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__p_got))) 
                     == (IData)(vlSelf->doomsfx_core__DOT__p_need))) {
                    __Vdly__doomsfx_core__DOT__p_need = 0U;
                    vlSelf->doomsfx_core__DOT__push = 1U;
                    vlSelf->doomsfx_core__DOT__push_w 
                        = (((QData)((IData)(vlSelf->doomsfx_core__DOT__p_op)) 
                            << 0x37U) | (((QData)((IData)(
                                                          (0x7fU 
                                                           & ((0U 
                                                               == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                               ? 
                                                              (vlSelf->addr 
                                                               >> 1U)
                                                               : 
                                                              vlSelf->doomsfx_core__DOT__p_a
                                                              [0U])))) 
                                          << 0x30U) 
                                         | (((QData)((IData)(
                                                             (0x7fU 
                                                              & ((1U 
                                                                  == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                                  ? 
                                                                 (vlSelf->addr 
                                                                  >> 1U)
                                                                  : 
                                                                 vlSelf->doomsfx_core__DOT__p_a
                                                                 [1U])))) 
                                             << 0x29U) 
                                            | (((QData)((IData)(
                                                                (0x7fU 
                                                                 & ((2U 
                                                                     == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                                     ? 
                                                                    (vlSelf->addr 
                                                                     >> 1U)
                                                                     : 
                                                                    vlSelf->doomsfx_core__DOT__p_a
                                                                    [2U])))) 
                                                << 0x22U) 
                                               | (((QData)((IData)(
                                                                   (0x7fU 
                                                                    & ((3U 
                                                                        == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                                        ? 
                                                                       (vlSelf->addr 
                                                                        >> 1U)
                                                                        : 
                                                                       vlSelf->doomsfx_core__DOT__p_a
                                                                       [3U])))) 
                                                   << 0x1bU) 
                                                  | (QData)((IData)(
                                                                    ((0x7f00000U 
                                                                      & (((4U 
                                                                           == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                                           ? 
                                                                          (vlSelf->addr 
                                                                           >> 1U)
                                                                           : 
                                                                          vlSelf->doomsfx_core__DOT__p_a
                                                                          [4U]) 
                                                                         << 0x14U)) 
                                                                     | ((0xfe000U 
                                                                         & (((5U 
                                                                              == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                                              ? 
                                                                             (vlSelf->addr 
                                                                              >> 1U)
                                                                              : 
                                                                             vlSelf->doomsfx_core__DOT__p_a
                                                                             [5U]) 
                                                                            << 0xdU)) 
                                                                        | (0x1fc0U 
                                                                           & (((6U 
                                                                                == (IData)(vlSelf->doomsfx_core__DOT__p_got))
                                                                                ? 
                                                                               (vlSelf->addr 
                                                                                >> 1U)
                                                                                : 
                                                                               vlSelf->doomsfx_core__DOT__p_a
                                                                               [6U]) 
                                                                              << 6U)))))))))));
                }
            }
        }
        __Vdly__doomsfx_core__DOT__n_bad = (0xffffU 
                                            & ((IData)(vlSelf->doomsfx_core__DOT__n_bad) 
                                               + (IData)(vlSelf->doomsfx_core__DOT__parse__DOT__inc)));
    }
    if (vlSelf->rst) {
        __Vdly__doomsfx_core__DOT__st = 0U;
        vlSelf->r_oe = 0U;
        vlSelf->doomsfx_core__DOT__l_we = 0U;
        __Vdly__doomsfx_core__DOT__pend_tick = 0U;
        __Vdly__doomsfx_core__DOT__v_on = 0U;
        __Vdly__doomsfx_core__DOT__v_look = 0U;
        __Vdly__doomsfx_core__DOT__room = 0U;
        __Vdly__doomsfx_core__DOT__mix = 0U;
        __Vdly__doomsfx_core__DOT__w = 0U;
        __Vdly__doomsfx_core__DOT__dl1 = 0x800U;
        __Vdly__doomsfx_core__DOT__dl2 = 0x600U;
        __Vdly__doomsfx_core__DOT__m_on = 0U;
        __Vdly__doomsfx_core__DOT__m_start = 0U;
        __Vdly__doomsfx_core__DOT__m_vol = 0U;
        __Vdly__doomsfx_core__DOT__m_loop = 0U;
        __Vdly__doomsfx_core__DOT__m_phase = 0U;
        __Vdly__doomsfx_core__DOT__m_st = 0U;
        vlSelf->doomsfx_core__DOT__m_low = 0U;
        __Vdly__doomsfx_core__DOT__m_hi = 0U;
        __Vdly__doomsfx_core__DOT__m_stream = 0U;
        __Vdly__doomsfx_core__DOT__m_sact = 0U;
        __Vdly__doomsfx_core__DOT__m_hc = 0U;
        __Vdly__doomsfx_core__DOT__mf_r = 0U;
        __Vdly__doomsfx_core__DOT__mf_w = 0U;
        __Vdly__doomsfx_core__DOT__mf_n = 0U;
        __Vdly__doomsfx_core__DOT__m_rp = 0U;
        vlSelf->doomsfx_core__DOT__mf_we = 0U;
        vlSelf->s_oe = 0U;
        __Vdly__doomsfx_core__DOT__m_held = 0U;
        __Vdly__doomsfx_core__DOT__n_cmds = 0U;
        __Vdly__doomsfx_core__DOT__n_ticks = 0U;
        __Vdly__doomsfx_core__DOT__count = 0U;
        vlSelf->doomsfx_core__DOT__lastop = 0U;
        vlSelf->snd_l = 0U;
        vlSelf->snd_r = 0U;
        vlSelf->doomsfx_core__DOT__n_bad_inc = 0U;
    } else {
        vlSelf->doomsfx_core__DOT__l_we = 0U;
        vlSelf->doomsfx_core__DOT__n_bad_inc = 0U;
        if (vlSelf->tick) {
            __Vdly__doomsfx_core__DOT__pend_tick = 1U;
        }
        if (((((((((0U == (IData)(vlSelf->doomsfx_core__DOT__st)) 
                   | (1U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                  | (0x18U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                 | (0x17U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                | (0x23U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
               | (0x24U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
              | (0x25U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
             | (0x27U == (IData)(vlSelf->doomsfx_core__DOT__st)))) {
            if ((0U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if (((0U != (IData)(vlSelf->doomsfx_core__DOT__f_n)) 
                     & (~ (IData)(vlSelf->doomsfx_core__DOT__pend_tick)))) {
                    __Vdly__doomsfx_core__DOT__cw = 
                        vlSelf->doomsfx_core__DOT__fifo
                        [vlSelf->doomsfx_core__DOT__f_rd];
                    __Vdly__doomsfx_core__DOT__st = 1U;
                } else if (vlSelf->doomsfx_core__DOT__pend_tick) {
                    __Vdly__doomsfx_core__DOT__n_ticks 
                        = (0xffffU & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__n_ticks)));
                    __Vdly__doomsfx_core__DOT__pend_tick 
                        = vlSelf->tick;
                    __Vdly__doomsfx_core__DOT__accl = 0U;
                    __Vdly__doomsfx_core__DOT__accr = 0U;
                    __Vdly__doomsfx_core__DOT__send = 0U;
                    __Vdly__doomsfx_core__DOT__vi = 0U;
                    __Vdly__doomsfx_core__DOT__st = 0x23U;
                }
            } else if ((1U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__n_cmds = 
                    (0xffffU & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__n_cmds)));
                vlSelf->doomsfx_core__DOT__lastop = 
                    (0xffU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                      >> 0x37U)));
                __Vdly__doomsfx_core__DOT__st = 0U;
                if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                   >> 0x3eU)))) {
                    if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                       >> 0x3dU)))) {
                        if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                           >> 0x3cU)))) {
                            if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                               >> 0x3bU)))) {
                                __Vdly__doomsfx_core__DOT__m_vol 
                                    = (0x7fU & (IData)(
                                                       (vlSelf->doomsfx_core__DOT__cw 
                                                        >> 0x30U)));
                            } else {
                                __Vdly__doomsfx_core__DOT__m_on = 0U;
                                __Vdly__doomsfx_core__DOT__m_start = 0U;
                                __Vdly__doomsfx_core__DOT__m_sact = 0U;
                            }
                        } else if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                  >> 0x3bU)))) {
                            __Vdly__doomsfx_core__DOT__m_vol 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0x30U)));
                            __Vdly__doomsfx_core__DOT__m_on = 0U;
                            __Vdly__doomsfx_core__DOT__m_loop 
                                = (1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x29U)));
                            vlSelf->doomsfx_core__DOT__m_low 
                                = (1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x2aU)));
                            if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                               >> 0x2bU)))) {
                                __Vdly__doomsfx_core__DOT__m_stream = 1U;
                                __Vdly__doomsfx_core__DOT__m_start = 0U;
                                __Vdly__doomsfx_core__DOT__m_sact = 1U;
                                __Vdly__doomsfx_core__DOT__m_hc = 0U;
                                __Vdly__doomsfx_core__DOT__mf_r = 0U;
                                __Vdly__doomsfx_core__DOT__mf_w = 0U;
                                __Vdly__doomsfx_core__DOT__mf_n = 0U;
                                __Vdly__doomsfx_core__DOT__m_rp = 0U;
                                __Vdly__doomsfx_core__DOT__m_held = 0U;
                            } else {
                                __Vdly__doomsfx_core__DOT__m_stream = 0U;
                                __Vdly__doomsfx_core__DOT__m_start = 1U;
                                __Vdly__doomsfx_core__DOT__m_sact = 0U;
                            }
                        } else {
                            __Vdly__doomsfx_core__DOT__v_on = 0U;
                            __Vdly__doomsfx_core__DOT__v_look = 0U;
                        }
                    } else if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                              >> 0x3cU)))) {
                        if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                           >> 0x3bU)))) {
                            __Vdly__doomsfx_core__DOT__room 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0x30U)));
                            __Vdly__doomsfx_core__DOT__st = 0x18U;
                            __Vdly__doomsfx_core__DOT__mix 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0x29U)));
                        } else if ((6U > (0xfU & (IData)(
                                                         (vlSelf->doomsfx_core__DOT__cw 
                                                          >> 0x37U))))) {
                            vlSelf->doomsfx_core__DOT____Vlvbound_h3b229d9c__1 = 0U;
                            vlSelf->doomsfx_core__DOT____Vlvbound_h843dc62b__1 = 0U;
                            if ((5U >= (7U & (IData)(
                                                     (vlSelf->doomsfx_core__DOT__cw 
                                                      >> 0x37U))))) {
                                __Vdly__doomsfx_core__DOT__v_on 
                                    = (((~ ((IData)(1U) 
                                            << (7U 
                                                & (IData)(
                                                          (vlSelf->doomsfx_core__DOT__cw 
                                                           >> 0x37U))))) 
                                        & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                                       | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h3b229d9c__1) 
                                                   << 
                                                   (7U 
                                                    & (IData)(
                                                              (vlSelf->doomsfx_core__DOT__cw 
                                                               >> 0x37U))))));
                                __Vdly__doomsfx_core__DOT__v_look 
                                    = (((~ ((IData)(1U) 
                                            << (7U 
                                                & (IData)(
                                                          (vlSelf->doomsfx_core__DOT__cw 
                                                           >> 0x37U))))) 
                                        & (IData)(__Vdly__doomsfx_core__DOT__v_look)) 
                                       | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h843dc62b__1) 
                                                   << 
                                                   (7U 
                                                    & (IData)(
                                                              (vlSelf->doomsfx_core__DOT__cw 
                                                               >> 0x37U))))));
                            }
                        } else {
                            vlSelf->doomsfx_core__DOT__n_bad_inc = 1U;
                        }
                    } else if ((1U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                              >> 0x3bU)))) {
                        if ((6U > (0xfU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                   >> 0x37U))))) {
                            vlSelf->doomsfx_core__DOT____Vlvbound_hea775bc4__1 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0x30U)));
                            vlSelf->doomsfx_core__DOT____Vlvbound_h6079191e__1 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0x29U)));
                            vlSelf->doomsfx_core__DOT____Vlvbound_h14c12720__1 
                                = (0x3fffU & (IData)(
                                                     (vlSelf->doomsfx_core__DOT__cw 
                                                      >> 0x1bU)));
                            vlSelf->doomsfx_core__DOT____Vlvbound_h7a77ab44__1 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0x14U)));
                            vlSelf->doomsfx_core__DOT____Vlvbound_hb7262f65__1 
                                = (0x7fU & (IData)(
                                                   (vlSelf->doomsfx_core__DOT__cw 
                                                    >> 0xdU)));
                            if ((5U >= (7U & (IData)(
                                                     (vlSelf->doomsfx_core__DOT__cw 
                                                      >> 0x37U))))) {
                                __Vdlyvval__doomsfx_core__DOT__v_vl__v0 
                                    = vlSelf->doomsfx_core__DOT____Vlvbound_hea775bc4__1;
                                __Vdlyvset__doomsfx_core__DOT__v_vl__v0 = 1U;
                                __Vdlyvdim0__doomsfx_core__DOT__v_vl__v0 
                                    = (7U & (IData)(
                                                    (vlSelf->doomsfx_core__DOT__cw 
                                                     >> 0x37U)));
                                __Vdlyvval__doomsfx_core__DOT__v_vr__v0 
                                    = vlSelf->doomsfx_core__DOT____Vlvbound_h6079191e__1;
                                __Vdlyvset__doomsfx_core__DOT__v_vr__v0 = 1U;
                                __Vdlyvdim0__doomsfx_core__DOT__v_vr__v0 
                                    = (7U & (IData)(
                                                    (vlSelf->doomsfx_core__DOT__cw 
                                                     >> 0x37U)));
                                __Vdlyvval__doomsfx_core__DOT__v_pi__v0 
                                    = vlSelf->doomsfx_core__DOT____Vlvbound_h14c12720__1;
                                __Vdlyvset__doomsfx_core__DOT__v_pi__v0 = 1U;
                                __Vdlyvdim0__doomsfx_core__DOT__v_pi__v0 
                                    = (7U & (IData)(
                                                    (vlSelf->doomsfx_core__DOT__cw 
                                                     >> 0x37U)));
                                __Vdlyvval__doomsfx_core__DOT__v_mu__v0 
                                    = vlSelf->doomsfx_core__DOT____Vlvbound_h7a77ab44__1;
                                __Vdlyvset__doomsfx_core__DOT__v_mu__v0 = 1U;
                                __Vdlyvdim0__doomsfx_core__DOT__v_mu__v0 
                                    = (7U & (IData)(
                                                    (vlSelf->doomsfx_core__DOT__cw 
                                                     >> 0x37U)));
                                __Vdlyvval__doomsfx_core__DOT__v_se__v0 
                                    = vlSelf->doomsfx_core__DOT____Vlvbound_hb7262f65__1;
                                __Vdlyvset__doomsfx_core__DOT__v_se__v0 = 1U;
                                __Vdlyvdim0__doomsfx_core__DOT__v_se__v0 
                                    = (7U & (IData)(
                                                    (vlSelf->doomsfx_core__DOT__cw 
                                                     >> 0x37U)));
                            }
                        } else {
                            vlSelf->doomsfx_core__DOT__n_bad_inc = 1U;
                        }
                    } else if ((6U > (0xfU & (IData)(
                                                     (vlSelf->doomsfx_core__DOT__cw 
                                                      >> 0x37U))))) {
                        vlSelf->doomsfx_core__DOT____Vlvbound_h3b229d9c__0 = 0U;
                        vlSelf->doomsfx_core__DOT____Vlvbound_h843dc62b__0 = 1U;
                        vlSelf->doomsfx_core__DOT____Vlvbound_h7c8f5bfd__0 
                            = (0x7fU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                >> 0x30U)));
                        vlSelf->doomsfx_core__DOT____Vlvbound_hea775bc4__0 
                            = (0x7fU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                >> 0x29U)));
                        vlSelf->doomsfx_core__DOT____Vlvbound_h6079191e__0 
                            = (0x7fU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                >> 0x22U)));
                        vlSelf->doomsfx_core__DOT____Vlvbound_h14c12720__0 
                            = (0x3fffU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                  >> 0x14U)));
                        vlSelf->doomsfx_core__DOT____Vlvbound_h7a77ab44__0 
                            = (0x7fU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                >> 0xdU)));
                        vlSelf->doomsfx_core__DOT____Vlvbound_hb7262f65__0 
                            = (0x7fU & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                >> 6U)));
                        vlSelf->doomsfx_core__DOT____Vlvbound_h166d90d3__0 = 0U;
                        vlSelf->doomsfx_core__DOT____Vlvbound_h62d9f09f__0 = 0U;
                        if ((5U >= (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                  >> 0x37U))))) {
                            __Vdly__doomsfx_core__DOT__v_on 
                                = (((~ ((IData)(1U) 
                                        << (7U & (IData)(
                                                         (vlSelf->doomsfx_core__DOT__cw 
                                                          >> 0x37U))))) 
                                    & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                                   | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h3b229d9c__0) 
                                               << (7U 
                                                   & (IData)(
                                                             (vlSelf->doomsfx_core__DOT__cw 
                                                              >> 0x37U))))));
                            __Vdly__doomsfx_core__DOT__v_look 
                                = (((~ ((IData)(1U) 
                                        << (7U & (IData)(
                                                         (vlSelf->doomsfx_core__DOT__cw 
                                                          >> 0x37U))))) 
                                    & (IData)(__Vdly__doomsfx_core__DOT__v_look)) 
                                   | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h843dc62b__0) 
                                               << (7U 
                                                   & (IData)(
                                                             (vlSelf->doomsfx_core__DOT__cw 
                                                              >> 0x37U))))));
                            __Vdlyvval__doomsfx_core__DOT__v_id__v0 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h7c8f5bfd__0;
                            __Vdlyvset__doomsfx_core__DOT__v_id__v0 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_id__v0 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_vl__v1 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_hea775bc4__0;
                            __Vdlyvset__doomsfx_core__DOT__v_vl__v1 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_vl__v1 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_vr__v1 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h6079191e__0;
                            __Vdlyvset__doomsfx_core__DOT__v_vr__v1 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_vr__v1 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_pi__v1 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h14c12720__0;
                            __Vdlyvset__doomsfx_core__DOT__v_pi__v1 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_pi__v1 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_mu__v1 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h7a77ab44__0;
                            __Vdlyvset__doomsfx_core__DOT__v_mu__v1 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_mu__v1 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_se__v1 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_hb7262f65__0;
                            __Vdlyvset__doomsfx_core__DOT__v_se__v1 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_se__v1 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_pos__v0 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h166d90d3__0;
                            __Vdlyvset__doomsfx_core__DOT__v_pos__v0 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_pos__v0 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                            __Vdlyvval__doomsfx_core__DOT__v_y__v0 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h62d9f09f__0;
                            __Vdlyvset__doomsfx_core__DOT__v_y__v0 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_y__v0 
                                = (7U & (IData)((vlSelf->doomsfx_core__DOT__cw 
                                                 >> 0x37U)));
                        }
                    } else {
                        vlSelf->doomsfx_core__DOT__n_bad_inc = 1U;
                    }
                }
            } else if ((0x18U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__tmp = ((IData)(0x800U) 
                                                  + 
                                                  ((IData)(0x38U) 
                                                   * (IData)(vlSelf->doomsfx_core__DOT__room)));
                __Vdly__doomsfx_core__DOT__st = 0x17U;
            } else if ((0x17U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__dl1 = (0x3fffU 
                                                  & vlSelf->doomsfx_core__DOT__tmp);
                __Vdly__doomsfx_core__DOT__st = 0U;
                __Vdly__doomsfx_core__DOT__dl2 = (0x3fffU 
                                                  & (((IData)(3U) 
                                                      * vlSelf->doomsfx_core__DOT__tmp) 
                                                     >> 2U));
            } else if ((0x23U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if ((((IData)(vlSelf->doomsfx_core__DOT__m_sact) 
                      & (~ ((IData)(vlSelf->doomsfx_core__DOT__bsy) 
                            >> 1U))) & (0x80U != (IData)(vlSelf->doomsfx_core__DOT__mf_n)))) {
                    vlSelf->s_addr = vlSelf->doomsfx_core__DOT__m_rp;
                    vlSelf->s_oe = 1U;
                    __Vdly__doomsfx_core__DOT__pcnt = 0U;
                    __Vdly__doomsfx_core__DOT__pbad = 0U;
                    __Vdly__doomsfx_core__DOT__st = 0x24U;
                } else {
                    __Vdly__doomsfx_core__DOT__st = 0x1aU;
                }
            } else if ((0x24U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__pcnt = (7U 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->doomsfx_core__DOT__pcnt)));
                if ((6U == (IData)(vlSelf->doomsfx_core__DOT__pcnt))) {
                    vlSelf->s_oe = 0U;
                    if ((1U & ((~ (IData)(vlSelf->doomsfx_core__DOT__pbad)) 
                               & (~ ((IData)(vlSelf->doomsfx_core__DOT__bsy) 
                                     >> 1U))))) {
                        vlSelf->doomsfx_core__DOT__mf_d 
                            = vlSelf->sram_do;
                        vlSelf->doomsfx_core__DOT__mf_we = 1U;
                        __Vdly__doomsfx_core__DOT__st = 0x25U;
                    } else {
                        __Vdly__doomsfx_core__DOT__st = 0x1aU;
                    }
                }
                if ((2U & (IData)(vlSelf->doomsfx_core__DOT__bsy))) {
                    __Vdly__doomsfx_core__DOT__pbad = 1U;
                }
            } else if ((0x25U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__mf_w = (0x7fU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->doomsfx_core__DOT__mf_w)));
                __Vdly__doomsfx_core__DOT__mf_n = (0xffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->doomsfx_core__DOT__mf_n)));
                __Vdly__doomsfx_core__DOT__m_rp = (0x3ffffU 
                                                   & ((IData)(1U) 
                                                      + vlSelf->doomsfx_core__DOT__m_rp));
                vlSelf->doomsfx_core__DOT__mf_we = 0U;
                __Vdly__doomsfx_core__DOT__st = 0x1aU;
            } else if ((0U == (IData)(vlSelf->doomsfx_core__DOT__mf_n))) {
                __Vdly__doomsfx_core__DOT__m_out = 0U;
                __Vdly__doomsfx_core__DOT__m_outr = 0U;
                __Vdly__doomsfx_core__DOT__st = 0x1eU;
            } else {
                __Vdly__doomsfx_core__DOT__st = 0x28U;
            }
        } else if (((((((((0x28U == (IData)(vlSelf->doomsfx_core__DOT__st)) 
                          | (0x26U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                         | (0x1aU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                        | (0x1bU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                       | (0x1cU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                      | (0x20U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                     | (0x21U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                    | (0x1dU == (IData)(vlSelf->doomsfx_core__DOT__st)))) {
            if ((0x28U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__mf_r = (0x7fU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->doomsfx_core__DOT__mf_r)));
                __Vdly__doomsfx_core__DOT__mf_n = (0xffU 
                                                   & ((IData)(vlSelf->doomsfx_core__DOT__mf_n) 
                                                      - (IData)(1U)));
                __Vdly__doomsfx_core__DOT__m_hc = (7U 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->doomsfx_core__DOT__m_hc)));
                if ((0U == (IData)(vlSelf->doomsfx_core__DOT__m_hc))) {
                    __Vdly__doomsfx_core__DOT__m_magic 
                        = vlSelf->doomsfx_core__DOT__mf_q;
                } else if ((1U == (IData)(vlSelf->doomsfx_core__DOT__m_hc))) {
                    __Vdly__doomsfx_core__DOT__m_st 
                        = (1U & (IData)(vlSelf->doomsfx_core__DOT__mf_q));
                    __Vdly__doomsfx_core__DOT__m_hi 
                        = (1U & ((IData)(vlSelf->doomsfx_core__DOT__mf_q) 
                                 >> 1U));
                } else if ((2U == (IData)(vlSelf->doomsfx_core__DOT__m_hc))) {
                    __Vdly__doomsfx_core__DOT__m_lenhi 
                        = vlSelf->doomsfx_core__DOT__mf_q;
                } else {
                    __Vdly__doomsfx_core__DOT__m_len 
                        = (((IData)(vlSelf->doomsfx_core__DOT__m_lenhi) 
                            << 0x10U) | (IData)(vlSelf->doomsfx_core__DOT__mf_q));
                    __Vdly__doomsfx_core__DOT__m_pos = 0U;
                    __Vdly__doomsfx_core__DOT__m_pred = 0U;
                    __Vdly__doomsfx_core__DOT__m_idx = 0U;
                    __Vdly__doomsfx_core__DOT__m_phase = 0U;
                    __Vdly__doomsfx_core__DOT__m_predr = 0U;
                    __Vdly__doomsfx_core__DOT__m_idxr = 0U;
                    if (((0x4d55U == (IData)(vlSelf->doomsfx_core__DOT__m_magic)) 
                         & (0U != (((IData)(vlSelf->doomsfx_core__DOT__m_lenhi) 
                                    << 0x10U) | (IData)(vlSelf->doomsfx_core__DOT__mf_q))))) {
                        __Vdly__doomsfx_core__DOT__m_on = 1U;
                    } else {
                        __Vdly__doomsfx_core__DOT__m_sact = 0U;
                    }
                }
                __Vdly__doomsfx_core__DOT__m_out = 0U;
                __Vdly__doomsfx_core__DOT__m_outr = 0U;
                __Vdly__doomsfx_core__DOT__st = 0x1eU;
            } else if ((0x26U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__mf_r = (0x7fU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelf->doomsfx_core__DOT__mf_r)));
                __Vdly__doomsfx_core__DOT__mf_n = (0xffU 
                                                   & ((IData)(vlSelf->doomsfx_core__DOT__mf_n) 
                                                      - (IData)(1U)));
                __Vdly__doomsfx_core__DOT__m_cw = vlSelf->doomsfx_core__DOT__mf_q;
                __Vdly__doomsfx_core__DOT__rq = vlSelf->doomsfx_core__DOT__mf_q;
                __Vdly__doomsfx_core__DOT__m_phase 
                    = (1U & (~ (IData)(vlSelf->doomsfx_core__DOT__m_hi)));
                __Vdly__doomsfx_core__DOT__st = 0x1cU;
            } else if ((0x1aU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if (((IData)(vlSelf->doomsfx_core__DOT__m_sact) 
                     & (~ (IData)(vlSelf->doomsfx_core__DOT__m_on)))) {
                    __Vdly__doomsfx_core__DOT__st = 0x27U;
                } else if (vlSelf->doomsfx_core__DOT__m_start) {
                    __Vtask_doomsfx_core__DOT__psram__2__word 
                        = vlSelf->doomsfx_core__DOT__m_base;
                    __Vdly__doomsfx_core__DOT__lk = 0U;
                    vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__2__word 
                                                   << 1U));
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 0x1bU;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                } else if (vlSelf->doomsfx_core__DOT__m_on) {
                    if (vlSelf->doomsfx_core__DOT__m_phase) {
                        __Vdly__doomsfx_core__DOT__m_phase = 0U;
                        __Vdly__doomsfx_core__DOT__m_out 
                            = vlSelf->doomsfx_core__DOT__m_pred;
                        __Vdly__doomsfx_core__DOT__st = 0x1eU;
                        __Vdly__doomsfx_core__DOT__m_outr 
                            = ((IData)(vlSelf->doomsfx_core__DOT__m_st)
                                ? vlSelf->doomsfx_core__DOT__m_predr
                                : vlSelf->doomsfx_core__DOT__m_pred);
                    } else if (vlSelf->doomsfx_core__DOT__m_stream) {
                        if (vlSelf->doomsfx_core__DOT__m_needw) {
                            if ((0U == (IData)(vlSelf->doomsfx_core__DOT__mf_n))) {
                                if ((0xffffU != (IData)(vlSelf->doomsfx_core__DOT__m_held))) {
                                    __Vdly__doomsfx_core__DOT__m_held 
                                        = (0xffffU 
                                           & ((IData)(1U) 
                                              + (IData)(vlSelf->doomsfx_core__DOT__m_held)));
                                }
                                __Vdly__doomsfx_core__DOT__m_out 
                                    = vlSelf->doomsfx_core__DOT__m_pred;
                                __Vdly__doomsfx_core__DOT__st = 0x1eU;
                                __Vdly__doomsfx_core__DOT__m_outr 
                                    = ((IData)(vlSelf->doomsfx_core__DOT__m_st)
                                        ? vlSelf->doomsfx_core__DOT__m_predr
                                        : vlSelf->doomsfx_core__DOT__m_pred);
                            } else {
                                __Vdly__doomsfx_core__DOT__st = 0x26U;
                            }
                        } else {
                            __Vdly__doomsfx_core__DOT__m_phase 
                                = (1U & (~ (IData)(vlSelf->doomsfx_core__DOT__m_hi)));
                            __Vdly__doomsfx_core__DOT__rq 
                                = vlSelf->doomsfx_core__DOT__m_cw;
                            __Vdly__doomsfx_core__DOT__st = 0x1cU;
                        }
                    } else {
                        __Vtask_doomsfx_core__DOT__psram__3__word 
                            = ((IData)(4U) + (vlSelf->doomsfx_core__DOT__m_base 
                                              + ((IData)(vlSelf->doomsfx_core__DOT__m_st)
                                                  ? 
                                                 VL_SHIFTR_III(32,32,32, vlSelf->doomsfx_core__DOT__m_pos, 1U)
                                                  : 
                                                 VL_SHIFTR_III(32,32,32, vlSelf->doomsfx_core__DOT__m_pos, 2U))));
                        __Vdly__doomsfx_core__DOT__m_phase 
                            = (1U & (~ (IData)(vlSelf->doomsfx_core__DOT__m_hi)));
                        vlSelf->r_addr = (0x7ffffeU 
                                          & (__Vtask_doomsfx_core__DOT__psram__3__word 
                                             << 1U));
                        vlSelf->r_oe = 1U;
                        __Vdly__doomsfx_core__DOT__rcnt = 0U;
                        __Vdly__doomsfx_core__DOT__ret = 0x1cU;
                        __Vdly__doomsfx_core__DOT__st = 0x15U;
                    }
                } else {
                    __Vdly__doomsfx_core__DOT__m_out = 0U;
                    __Vdly__doomsfx_core__DOT__m_outr = 0U;
                    __Vdly__doomsfx_core__DOT__st = 0x1eU;
                }
            } else if ((0x1bU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if ((0U == (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                    __Vtask_doomsfx_core__DOT__psram__4__word 
                        = ((IData)(1U) + vlSelf->doomsfx_core__DOT__m_base);
                    __Vdly__doomsfx_core__DOT__magic 
                        = vlSelf->doomsfx_core__DOT__rq;
                    __Vdly__doomsfx_core__DOT__lk = 1U;
                    vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__4__word 
                                                   << 1U));
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 0x1bU;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                } else if ((1U == (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                    __Vtask_doomsfx_core__DOT__psram__5__word 
                        = ((IData)(2U) + vlSelf->doomsfx_core__DOT__m_base);
                    __Vdly__doomsfx_core__DOT__m_st 
                        = (1U & (IData)(vlSelf->doomsfx_core__DOT__rq));
                    __Vdly__doomsfx_core__DOT__lk = 2U;
                    vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__5__word 
                                                   << 1U));
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 0x1bU;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                    __Vdly__doomsfx_core__DOT__m_hi 
                        = (1U & ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                 >> 1U));
                } else if ((2U == (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                    __Vtask_doomsfx_core__DOT__psram__6__word 
                        = ((IData)(3U) + vlSelf->doomsfx_core__DOT__m_base);
                    __Vdly__doomsfx_core__DOT__tmp 
                        = ((0xffffU & __Vdly__doomsfx_core__DOT__tmp) 
                           | ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                              << 0x10U));
                    __Vdly__doomsfx_core__DOT__lk = 3U;
                    vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__6__word 
                                                   << 1U));
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 0x1bU;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                } else {
                    __Vdly__doomsfx_core__DOT__m_start = 0U;
                    __Vdly__doomsfx_core__DOT__m_len 
                        = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                           | (IData)(vlSelf->doomsfx_core__DOT__rq));
                    __Vdly__doomsfx_core__DOT__m_pos = 0U;
                    __Vdly__doomsfx_core__DOT__m_pred = 0U;
                    __Vdly__doomsfx_core__DOT__m_idx = 0U;
                    __Vdly__doomsfx_core__DOT__m_phase = 0U;
                    __Vdly__doomsfx_core__DOT__m_predr = 0U;
                    __Vdly__doomsfx_core__DOT__m_idxr = 0U;
                    __Vdly__doomsfx_core__DOT__st = 0x1aU;
                    __Vdly__doomsfx_core__DOT__m_on 
                        = ((0x4d55U == (IData)(vlSelf->doomsfx_core__DOT__magic)) 
                           & (0U != ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                                     | (IData)(vlSelf->doomsfx_core__DOT__rq))));
                }
            } else if ((0x1cU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vfunc_doomsfx_core__DOT__ima_step__7__i 
                    = vlSelf->doomsfx_core__DOT__m_idx;
                __Vfunc_doomsfx_core__DOT__ima_step__8__i 
                    = vlSelf->doomsfx_core__DOT__m_idxr;
                __Vfunc_doomsfx_core__DOT__ima_step__7__Vfuncout 
                    = (((((((((0U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                              | (1U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                             | (2U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                            | (3U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                           | (4U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                          | (5U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                         | (6U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                        | (7U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                        ? ((0U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                            ? 7U : ((1U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                     ? 8U : ((2U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                              ? 9U : 
                                             ((3U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                               ? 0xaU
                                               : ((4U 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                   ? 0xbU
                                                   : 
                                                  ((5U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0xcU
                                                    : 
                                                   ((6U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0xdU
                                                     : 0xeU)))))))
                        : (((((((((8U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                  | (9U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                 | (0xaU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                | (0xbU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                               | (0xcU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                              | (0xdU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                             | (0xeU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                            | (0xfU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                            ? ((8U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                ? 0x10U : ((9U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                            ? 0x11U
                                            : ((0xaU 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                ? 0x13U
                                                : (
                                                   (0xbU 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0x15U
                                                    : 
                                                   ((0xcU 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0x17U
                                                     : 
                                                    ((0xdU 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0x19U
                                                      : 
                                                     ((0xeU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x1cU
                                                       : 0x1fU)))))))
                            : (((((((((0x10U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                      | (0x11U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                     | (0x12U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                    | (0x13U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                   | (0x14U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                  | (0x15U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                 | (0x16U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                | (0x17U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                ? ((0x10U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                    ? 0x22U : ((0x11U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                ? 0x25U
                                                : (
                                                   (0x12U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0x29U
                                                    : 
                                                   ((0x13U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0x2dU
                                                     : 
                                                    ((0x14U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0x32U
                                                      : 
                                                     ((0x15U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x37U
                                                       : 
                                                      ((0x16U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x3cU
                                                        : 0x42U)))))))
                                : (((((((((0x18U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                          | (0x19U 
                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                         | (0x1aU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                        | (0x1bU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                       | (0x1cU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                      | (0x1dU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                     | (0x1eU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                    | (0x1fU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                    ? ((0x18U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                        ? 0x49U : (
                                                   (0x19U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0x50U
                                                    : 
                                                   ((0x1aU 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0x58U
                                                     : 
                                                    ((0x1bU 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0x61U
                                                      : 
                                                     ((0x1cU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x6bU
                                                       : 
                                                      ((0x1dU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x76U
                                                        : 
                                                       ((0x1eU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x82U
                                                         : 0x8fU)))))))
                                    : (((((((((0x20U 
                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                              | (0x21U 
                                                 == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                             | (0x22U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                            | (0x23U 
                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                           | (0x24U 
                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                          | (0x25U 
                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                         | (0x26U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                        | (0x27U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                        ? ((0x20U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                            ? 0x9dU
                                            : ((0x21U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                ? 0xadU
                                                : (
                                                   (0x22U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0xbeU
                                                    : 
                                                   ((0x23U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0xd1U
                                                     : 
                                                    ((0x24U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0xe6U
                                                      : 
                                                     ((0x25U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0xfdU
                                                       : 
                                                      ((0x26U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x117U
                                                        : 0x133U)))))))
                                        : (((((((((0x28U 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                                  | (0x29U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                 | (0x2aU 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                | (0x2bU 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                               | (0x2cU 
                                                  == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                              | (0x2dU 
                                                 == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                             | (0x2eU 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                            | (0x2fU 
                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                            ? ((0x28U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                ? 0x151U
                                                : (
                                                   (0x29U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0x173U
                                                    : 
                                                   ((0x2aU 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0x198U
                                                     : 
                                                    ((0x2bU 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0x1c1U
                                                      : 
                                                     ((0x2cU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x1eeU
                                                       : 
                                                      ((0x2dU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x220U
                                                        : 
                                                       ((0x2eU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x256U
                                                         : 0x292U)))))))
                                            : (((((
                                                   ((((0x30U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                                      | (0x31U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                     | (0x32U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                    | (0x33U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                   | (0x34U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                  | (0x35U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                 | (0x36U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                | (0x37U 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                                ? (
                                                   (0x30U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                    ? 0x2d4U
                                                    : 
                                                   ((0x31U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0x31cU
                                                     : 
                                                    ((0x32U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0x36cU
                                                      : 
                                                     ((0x33U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x3c3U
                                                       : 
                                                      ((0x34U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x424U
                                                        : 
                                                       ((0x35U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x48eU
                                                         : 
                                                        ((0x36U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                          ? 0x502U
                                                          : 0x583U)))))))
                                                : (
                                                   ((((((((0x38U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                                          | (0x39U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                         | (0x3aU 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                        | (0x3bU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                       | (0x3cU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                      | (0x3dU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                     | (0x3eU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                    | (0x3fU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                                    ? 
                                                   ((0x38U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                     ? 0x610U
                                                     : 
                                                    ((0x39U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0x6abU
                                                      : 
                                                     ((0x3aU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x756U
                                                       : 
                                                      ((0x3bU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x812U
                                                        : 
                                                       ((0x3cU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x8e0U
                                                         : 
                                                        ((0x3dU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                          ? 0x9c3U
                                                          : 
                                                         ((0x3eU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                           ? 0xabdU
                                                           : 0xbd0U)))))))
                                                    : 
                                                   (((((((((0x40U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                                           | (0x41U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                          | (0x42U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                         | (0x43U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                        | (0x44U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                       | (0x45U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                      | (0x46U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                     | (0x47U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                                     ? 
                                                    ((0x40U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                      ? 0xcffU
                                                      : 
                                                     ((0x41U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0xe4cU
                                                       : 
                                                      ((0x42U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0xfbaU
                                                        : 
                                                       ((0x43U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x114cU
                                                         : 
                                                        ((0x44U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                          ? 0x1307U
                                                          : 
                                                         ((0x45U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                           ? 0x14eeU
                                                           : 
                                                          ((0x46U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                            ? 0x1706U
                                                            : 0x1954U)))))))
                                                     : 
                                                    (((((((((0x48U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                                            | (0x49U 
                                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                           | (0x4aU 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                          | (0x4bU 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                         | (0x4cU 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                        | (0x4dU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                       | (0x4eU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                      | (0x4fU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                                      ? 
                                                     ((0x48U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                       ? 0x1bdcU
                                                       : 
                                                      ((0x49U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x1ea5U
                                                        : 
                                                       ((0x4aU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x21b6U
                                                         : 
                                                        ((0x4bU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                          ? 0x2515U
                                                          : 
                                                         ((0x4cU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                           ? 0x28caU
                                                           : 
                                                          ((0x4dU 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                            ? 0x2cdfU
                                                            : 
                                                           ((0x4eU 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                             ? 0x315bU
                                                             : 0x364bU)))))))
                                                      : 
                                                     (((((((((0x50U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)) 
                                                             | (0x51U 
                                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                            | (0x52U 
                                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                           | (0x53U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                          | (0x54U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                         | (0x55U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                        | (0x56U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))) 
                                                       | (0x57U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i)))
                                                       ? 
                                                      ((0x50U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                        ? 0x3bb9U
                                                        : 
                                                       ((0x51U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                         ? 0x41b2U
                                                         : 
                                                        ((0x52U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                          ? 0x4844U
                                                          : 
                                                         ((0x53U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                           ? 0x4f7eU
                                                           : 
                                                          ((0x54U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                            ? 0x5771U
                                                            : 
                                                           ((0x55U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                             ? 0x602fU
                                                             : 
                                                            ((0x56U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__7__i))
                                                              ? 0x69ceU
                                                              : 0x7462U)))))))
                                                       : 0x7fffU)))))))))));
                __Vfunc_doomsfx_core__DOT__ima_step__8__Vfuncout 
                    = (((((((((0U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                              | (1U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                             | (2U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                            | (3U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                           | (4U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                          | (5U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                         | (6U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                        | (7U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                        ? ((0U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                            ? 7U : ((1U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                     ? 8U : ((2U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                              ? 9U : 
                                             ((3U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                               ? 0xaU
                                               : ((4U 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                   ? 0xbU
                                                   : 
                                                  ((5U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0xcU
                                                    : 
                                                   ((6U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0xdU
                                                     : 0xeU)))))))
                        : (((((((((8U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                  | (9U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                 | (0xaU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                | (0xbU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                               | (0xcU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                              | (0xdU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                             | (0xeU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                            | (0xfU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                            ? ((8U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                ? 0x10U : ((9U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                            ? 0x11U
                                            : ((0xaU 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                ? 0x13U
                                                : (
                                                   (0xbU 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0x15U
                                                    : 
                                                   ((0xcU 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0x17U
                                                     : 
                                                    ((0xdU 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0x19U
                                                      : 
                                                     ((0xeU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x1cU
                                                       : 0x1fU)))))))
                            : (((((((((0x10U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                      | (0x11U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                     | (0x12U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                    | (0x13U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                   | (0x14U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                  | (0x15U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                 | (0x16U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                | (0x17U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                ? ((0x10U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                    ? 0x22U : ((0x11U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                ? 0x25U
                                                : (
                                                   (0x12U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0x29U
                                                    : 
                                                   ((0x13U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0x2dU
                                                     : 
                                                    ((0x14U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0x32U
                                                      : 
                                                     ((0x15U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x37U
                                                       : 
                                                      ((0x16U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x3cU
                                                        : 0x42U)))))))
                                : (((((((((0x18U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                          | (0x19U 
                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                         | (0x1aU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                        | (0x1bU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                       | (0x1cU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                      | (0x1dU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                     | (0x1eU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                    | (0x1fU == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                    ? ((0x18U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                        ? 0x49U : (
                                                   (0x19U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0x50U
                                                    : 
                                                   ((0x1aU 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0x58U
                                                     : 
                                                    ((0x1bU 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0x61U
                                                      : 
                                                     ((0x1cU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x6bU
                                                       : 
                                                      ((0x1dU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x76U
                                                        : 
                                                       ((0x1eU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x82U
                                                         : 0x8fU)))))))
                                    : (((((((((0x20U 
                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                              | (0x21U 
                                                 == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                             | (0x22U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                            | (0x23U 
                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                           | (0x24U 
                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                          | (0x25U 
                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                         | (0x26U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                        | (0x27U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                        ? ((0x20U == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                            ? 0x9dU
                                            : ((0x21U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                ? 0xadU
                                                : (
                                                   (0x22U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0xbeU
                                                    : 
                                                   ((0x23U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0xd1U
                                                     : 
                                                    ((0x24U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0xe6U
                                                      : 
                                                     ((0x25U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0xfdU
                                                       : 
                                                      ((0x26U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x117U
                                                        : 0x133U)))))))
                                        : (((((((((0x28U 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                                  | (0x29U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                 | (0x2aU 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                | (0x2bU 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                               | (0x2cU 
                                                  == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                              | (0x2dU 
                                                 == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                             | (0x2eU 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                            | (0x2fU 
                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                            ? ((0x28U 
                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                ? 0x151U
                                                : (
                                                   (0x29U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0x173U
                                                    : 
                                                   ((0x2aU 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0x198U
                                                     : 
                                                    ((0x2bU 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0x1c1U
                                                      : 
                                                     ((0x2cU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x1eeU
                                                       : 
                                                      ((0x2dU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x220U
                                                        : 
                                                       ((0x2eU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x256U
                                                         : 0x292U)))))))
                                            : (((((
                                                   ((((0x30U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                                      | (0x31U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                     | (0x32U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                    | (0x33U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                   | (0x34U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                  | (0x35U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                 | (0x36U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                | (0x37U 
                                                   == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                                ? (
                                                   (0x30U 
                                                    == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                    ? 0x2d4U
                                                    : 
                                                   ((0x31U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0x31cU
                                                     : 
                                                    ((0x32U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0x36cU
                                                      : 
                                                     ((0x33U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x3c3U
                                                       : 
                                                      ((0x34U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x424U
                                                        : 
                                                       ((0x35U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x48eU
                                                         : 
                                                        ((0x36U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                          ? 0x502U
                                                          : 0x583U)))))))
                                                : (
                                                   ((((((((0x38U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                                          | (0x39U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                         | (0x3aU 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                        | (0x3bU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                       | (0x3cU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                      | (0x3dU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                     | (0x3eU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                    | (0x3fU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                                    ? 
                                                   ((0x38U 
                                                     == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                     ? 0x610U
                                                     : 
                                                    ((0x39U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0x6abU
                                                      : 
                                                     ((0x3aU 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x756U
                                                       : 
                                                      ((0x3bU 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x812U
                                                        : 
                                                       ((0x3cU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x8e0U
                                                         : 
                                                        ((0x3dU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                          ? 0x9c3U
                                                          : 
                                                         ((0x3eU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                           ? 0xabdU
                                                           : 0xbd0U)))))))
                                                    : 
                                                   (((((((((0x40U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                                           | (0x41U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                          | (0x42U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                         | (0x43U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                        | (0x44U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                       | (0x45U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                      | (0x46U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                     | (0x47U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                                     ? 
                                                    ((0x40U 
                                                      == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                      ? 0xcffU
                                                      : 
                                                     ((0x41U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0xe4cU
                                                       : 
                                                      ((0x42U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0xfbaU
                                                        : 
                                                       ((0x43U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x114cU
                                                         : 
                                                        ((0x44U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                          ? 0x1307U
                                                          : 
                                                         ((0x45U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                           ? 0x14eeU
                                                           : 
                                                          ((0x46U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                            ? 0x1706U
                                                            : 0x1954U)))))))
                                                     : 
                                                    (((((((((0x48U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                                            | (0x49U 
                                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                           | (0x4aU 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                          | (0x4bU 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                         | (0x4cU 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                        | (0x4dU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                       | (0x4eU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                      | (0x4fU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                                      ? 
                                                     ((0x48U 
                                                       == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                       ? 0x1bdcU
                                                       : 
                                                      ((0x49U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x1ea5U
                                                        : 
                                                       ((0x4aU 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x21b6U
                                                         : 
                                                        ((0x4bU 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                          ? 0x2515U
                                                          : 
                                                         ((0x4cU 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                           ? 0x28caU
                                                           : 
                                                          ((0x4dU 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                            ? 0x2cdfU
                                                            : 
                                                           ((0x4eU 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                             ? 0x315bU
                                                             : 0x364bU)))))))
                                                      : 
                                                     (((((((((0x50U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)) 
                                                             | (0x51U 
                                                                == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                            | (0x52U 
                                                               == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                           | (0x53U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                          | (0x54U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                         | (0x55U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                        | (0x56U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))) 
                                                       | (0x57U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i)))
                                                       ? 
                                                      ((0x50U 
                                                        == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                        ? 0x3bb9U
                                                        : 
                                                       ((0x51U 
                                                         == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                         ? 0x41b2U
                                                         : 
                                                        ((0x52U 
                                                          == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                          ? 0x4844U
                                                          : 
                                                         ((0x53U 
                                                           == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                           ? 0x4f7eU
                                                           : 
                                                          ((0x54U 
                                                            == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                            ? 0x5771U
                                                            : 
                                                           ((0x55U 
                                                             == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                             ? 0x602fU
                                                             : 
                                                            ((0x56U 
                                                              == (IData)(__Vfunc_doomsfx_core__DOT__ima_step__8__i))
                                                              ? 0x69ceU
                                                              : 0x7462U)))))))
                                                       : 0x7fffU)))))))))));
                if (vlSelf->doomsfx_core__DOT__m_st) {
                    if ((1U & vlSelf->doomsfx_core__DOT__m_pos)) {
                        __Vdly__doomsfx_core__DOT__m_nib 
                            = (0xfU & ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                       >> 4U));
                        __Vdly__doomsfx_core__DOT__m_nibr 
                            = (0xfU & (IData)(vlSelf->doomsfx_core__DOT__rq));
                    } else {
                        __Vdly__doomsfx_core__DOT__m_nib 
                            = (0xfU & ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                       >> 0xcU));
                        __Vdly__doomsfx_core__DOT__m_nibr 
                            = (0xfU & ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                       >> 8U));
                    }
                } else {
                    __Vdly__doomsfx_core__DOT__m_nib 
                        = (0xfU & ((0U == (3U & vlSelf->doomsfx_core__DOT__m_pos))
                                    ? ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                       >> 0xcU) : (
                                                   (1U 
                                                    == 
                                                    (3U 
                                                     & vlSelf->doomsfx_core__DOT__m_pos))
                                                    ? 
                                                   ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                                    >> 8U)
                                                    : 
                                                   ((2U 
                                                     == 
                                                     (3U 
                                                      & vlSelf->doomsfx_core__DOT__m_pos))
                                                     ? 
                                                    ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                                     >> 4U)
                                                     : (IData)(vlSelf->doomsfx_core__DOT__rq)))));
                }
                __Vdly__doomsfx_core__DOT__m_stp = __Vfunc_doomsfx_core__DOT__ima_step__7__Vfuncout;
                __Vdly__doomsfx_core__DOT__m_stpr = __Vfunc_doomsfx_core__DOT__ima_step__8__Vfuncout;
                __Vdly__doomsfx_core__DOT__st = 0x20U;
            } else if ((0x20U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vfunc_doomsfx_core__DOT__ima_dec__9__idx 
                    = vlSelf->doomsfx_core__DOT__m_idx;
                __Vfunc_doomsfx_core__DOT__ima_dec__9__pred 
                    = vlSelf->doomsfx_core__DOT__m_pred;
                __Vfunc_doomsfx_core__DOT__ima_dec__9__stp 
                    = vlSelf->doomsfx_core__DOT__m_stp;
                __Vdly__doomsfx_core__DOT__m_prev2r 
                    = vlSelf->doomsfx_core__DOT__m_predr;
                if (vlSelf->doomsfx_core__DOT__m_st) {
                    __Vdly__doomsfx_core__DOT__st = 0x21U;
                } else {
                    __Vdly__doomsfx_core__DOT__m_pos 
                        = ((IData)(1U) + vlSelf->doomsfx_core__DOT__m_pos);
                    __Vdly__doomsfx_core__DOT__st = 0x1dU;
                }
                __Vfunc_doomsfx_core__DOT__ima_dec__9__nib 
                    = vlSelf->doomsfx_core__DOT__m_nib;
                vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                    = (0x3ffffU & VL_SHIFTR_III(18,18,32, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__stp), 3U));
                if ((4U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                        = (0x3ffffU & (vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                                       + (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__stp)));
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni 
                        = (0xffU & ((2U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))
                                     ? ((1U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))
                                         ? ((IData)(8U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__idx)))
                                         : ((IData)(6U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__idx))))
                                     : ((1U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))
                                         ? ((IData)(4U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__idx)))
                                         : ((IData)(2U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__idx))))));
                } else {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni 
                        = (0xffU & (VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__idx)) 
                                    - (IData)(1U)));
                }
                if ((2U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                        = (0x3ffffU & (vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                                       + VL_SHIFTR_III(18,18,32, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__stp), 1U)));
                }
                if ((1U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                        = (0x3ffffU & (vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                                       + VL_SHIFTR_III(18,18,32, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__stp), 2U)));
                }
                vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np 
                    = (0x3ffffU & ((8U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__9__nib))
                                    ? (VL_EXTENDS_II(18,17, __Vfunc_doomsfx_core__DOT__ima_dec__9__pred) 
                                       - vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt)
                                    : (VL_EXTENDS_II(18,17, __Vfunc_doomsfx_core__DOT__ima_dec__9__pred) 
                                       + vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt)));
                if (VL_LTS_III(32, 0x7fffU, VL_EXTENDS_II(32,18, vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np = 0x7fffU;
                }
                if (VL_GTS_III(32, 0xffff8000U, VL_EXTENDS_II(32,18, vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np = 0x38000U;
                }
                if (VL_GTS_III(32, 0U, VL_EXTENDS_II(32,8, (IData)(vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni)))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni = 0U;
                }
                if (VL_LTS_III(32, 0x58U, VL_EXTENDS_II(32,8, (IData)(vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni)))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni = 0x58U;
                }
                __Vfunc_doomsfx_core__DOT__ima_dec__9__Vfuncout 
                    = ((0xfe0000U & ((IData)(vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni) 
                                     << 0x11U)) | (0x1ffffU 
                                                   & vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np));
                vlSelf->doomsfx_core__DOT__mdec__DOT__dq 
                    = __Vfunc_doomsfx_core__DOT__ima_dec__9__Vfuncout;
                __Vdly__doomsfx_core__DOT__m_prev2 
                    = vlSelf->doomsfx_core__DOT__m_pred;
                __Vdly__doomsfx_core__DOT__m_pred = 
                    (0x1ffffU & vlSelf->doomsfx_core__DOT__mdec__DOT__dq);
                __Vdly__doomsfx_core__DOT__m_idx = 
                    (0x7fU & (vlSelf->doomsfx_core__DOT__mdec__DOT__dq 
                              >> 0x11U));
            } else if ((0x21U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vfunc_doomsfx_core__DOT__ima_dec__10__idx 
                    = vlSelf->doomsfx_core__DOT__m_idxr;
                __Vdly__doomsfx_core__DOT__m_pos = 
                    ((IData)(1U) + vlSelf->doomsfx_core__DOT__m_pos);
                __Vfunc_doomsfx_core__DOT__ima_dec__10__pred 
                    = vlSelf->doomsfx_core__DOT__m_predr;
                __Vfunc_doomsfx_core__DOT__ima_dec__10__stp 
                    = vlSelf->doomsfx_core__DOT__m_stpr;
                __Vdly__doomsfx_core__DOT__st = 0x1dU;
                __Vfunc_doomsfx_core__DOT__ima_dec__10__nib 
                    = vlSelf->doomsfx_core__DOT__m_nibr;
                vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                    = (0x3ffffU & VL_SHIFTR_III(18,18,32, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__stp), 3U));
                if ((4U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                        = (0x3ffffU & (vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                                       + (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__stp)));
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni 
                        = (0xffU & ((2U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))
                                     ? ((1U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))
                                         ? ((IData)(8U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__idx)))
                                         : ((IData)(6U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__idx))))
                                     : ((1U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))
                                         ? ((IData)(4U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__idx)))
                                         : ((IData)(2U) 
                                            + VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__idx))))));
                } else {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni 
                        = (0xffU & (VL_EXTENDS_II(8,8, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__idx)) 
                                    - (IData)(1U)));
                }
                if ((2U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                        = (0x3ffffU & (vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                                       + VL_SHIFTR_III(18,18,32, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__stp), 1U)));
                }
                if ((1U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                        = (0x3ffffU & (vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt 
                                       + VL_SHIFTR_III(18,18,32, (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__stp), 2U)));
                }
                vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np 
                    = (0x3ffffU & ((8U & (IData)(__Vfunc_doomsfx_core__DOT__ima_dec__10__nib))
                                    ? (VL_EXTENDS_II(18,17, __Vfunc_doomsfx_core__DOT__ima_dec__10__pred) 
                                       - vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt)
                                    : (VL_EXTENDS_II(18,17, __Vfunc_doomsfx_core__DOT__ima_dec__10__pred) 
                                       + vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt)));
                if (VL_LTS_III(32, 0x7fffU, VL_EXTENDS_II(32,18, vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np = 0x7fffU;
                }
                if (VL_GTS_III(32, 0xffff8000U, VL_EXTENDS_II(32,18, vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np = 0x38000U;
                }
                if (VL_GTS_III(32, 0U, VL_EXTENDS_II(32,8, (IData)(vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni)))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni = 0U;
                }
                if (VL_LTS_III(32, 0x58U, VL_EXTENDS_II(32,8, (IData)(vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni)))) {
                    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni = 0x58U;
                }
                __Vfunc_doomsfx_core__DOT__ima_dec__10__Vfuncout 
                    = ((0xfe0000U & ((IData)(vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni) 
                                     << 0x11U)) | (0x1ffffU 
                                                   & vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np));
                vlSelf->doomsfx_core__DOT__mdecr__DOT__dq 
                    = __Vfunc_doomsfx_core__DOT__ima_dec__10__Vfuncout;
                __Vdly__doomsfx_core__DOT__m_predr 
                    = (0x1ffffU & vlSelf->doomsfx_core__DOT__mdecr__DOT__dq);
                __Vdly__doomsfx_core__DOT__m_idxr = 
                    (0x7fU & (vlSelf->doomsfx_core__DOT__mdecr__DOT__dq 
                              >> 0x11U));
            } else {
                if ((vlSelf->doomsfx_core__DOT__m_pos 
                     >= vlSelf->doomsfx_core__DOT__m_len)) {
                    if (vlSelf->doomsfx_core__DOT__m_loop) {
                        vlSelf->doomsfx_core__DOT__mend__DOT__ol2 
                            = (0x1ffffU & VL_SHIFTRS_III(17,17,32, vlSelf->doomsfx_core__DOT__m_prev2, 1U));
                        vlSelf->doomsfx_core__DOT__mend__DOT__or2 
                            = (0x1ffffU & VL_SHIFTRS_III(17,17,32, vlSelf->doomsfx_core__DOT__m_prev2r, 1U));
                        __Vdly__doomsfx_core__DOT__m_pos = 0U;
                        __Vdly__doomsfx_core__DOT__m_pred = 0U;
                        __Vdly__doomsfx_core__DOT__m_idx = 0U;
                        __Vdly__doomsfx_core__DOT__m_predr = 0U;
                        __Vdly__doomsfx_core__DOT__m_idxr = 0U;
                    } else {
                        vlSelf->doomsfx_core__DOT__mend__DOT__ol2 
                            = (0x1ffffU & VL_SHIFTRS_III(17,17,32, 
                                                         (0x1ffffU 
                                                          & (vlSelf->doomsfx_core__DOT__m_prev2 
                                                             + vlSelf->doomsfx_core__DOT__m_pred)), 1U));
                        vlSelf->doomsfx_core__DOT__mend__DOT__or2 
                            = (0x1ffffU & VL_SHIFTRS_III(17,17,32, 
                                                         (0x1ffffU 
                                                          & (vlSelf->doomsfx_core__DOT__m_prev2r 
                                                             + vlSelf->doomsfx_core__DOT__m_predr)), 1U));
                        __Vdly__doomsfx_core__DOT__m_on = 0U;
                        __Vdly__doomsfx_core__DOT__m_sact = 0U;
                    }
                } else {
                    vlSelf->doomsfx_core__DOT__mend__DOT__ol2 
                        = (0x1ffffU & VL_SHIFTRS_III(17,17,32, 
                                                     (0x1ffffU 
                                                      & (vlSelf->doomsfx_core__DOT__m_prev2 
                                                         + vlSelf->doomsfx_core__DOT__m_pred)), 1U));
                    vlSelf->doomsfx_core__DOT__mend__DOT__or2 
                        = (0x1ffffU & VL_SHIFTRS_III(17,17,32, 
                                                     (0x1ffffU 
                                                      & (vlSelf->doomsfx_core__DOT__m_prev2r 
                                                         + vlSelf->doomsfx_core__DOT__m_predr)), 1U));
                }
                __Vdly__doomsfx_core__DOT__st = 0x1eU;
                if (vlSelf->doomsfx_core__DOT__m_hi) {
                    vlSelf->doomsfx_core__DOT__mend__DOT__ol2 
                        = vlSelf->doomsfx_core__DOT__m_pred;
                    vlSelf->doomsfx_core__DOT__mend__DOT__or2 
                        = vlSelf->doomsfx_core__DOT__m_predr;
                }
                __Vdly__doomsfx_core__DOT__m_out = vlSelf->doomsfx_core__DOT__mend__DOT__ol2;
                __Vdly__doomsfx_core__DOT__m_outr = 
                    ((IData)(vlSelf->doomsfx_core__DOT__m_st)
                      ? vlSelf->doomsfx_core__DOT__mend__DOT__or2
                      : vlSelf->doomsfx_core__DOT__mend__DOT__ol2);
            }
        } else if (((((((((0x1eU == (IData)(vlSelf->doomsfx_core__DOT__st)) 
                          | (0x22U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                         | (0x1fU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                        | (2U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                       | (0x16U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                      | (0x19U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                     | (3U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                    | (4U == (IData)(vlSelf->doomsfx_core__DOT__st)))) {
            if ((0x1eU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                vlSelf->doomsfx_core__DOT__mvol__DOT__mo 
                    = VL_EXTENDS_II(32,17, vlSelf->doomsfx_core__DOT__m_out);
                vlSelf->doomsfx_core__DOT__mvol__DOT__mv 
                    = vlSelf->doomsfx_core__DOT__m_vol;
                __Vdly__doomsfx_core__DOT__pk2 = VL_MULS_III(32, vlSelf->doomsfx_core__DOT__mvol__DOT__mo, vlSelf->doomsfx_core__DOT__mvol__DOT__mv);
                __Vdly__doomsfx_core__DOT__st = 0x22U;
            } else if ((0x22U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                vlSelf->doomsfx_core__DOT__mvolr__DOT__mo 
                    = VL_EXTENDS_II(32,17, vlSelf->doomsfx_core__DOT__m_outr);
                vlSelf->doomsfx_core__DOT__mvolr__DOT__mv 
                    = vlSelf->doomsfx_core__DOT__m_vol;
                __Vdly__doomsfx_core__DOT__pk3 = VL_MULS_III(32, vlSelf->doomsfx_core__DOT__mvolr__DOT__mo, vlSelf->doomsfx_core__DOT__mvolr__DOT__mv);
                __Vdly__doomsfx_core__DOT__st = 0x1fU;
            } else if ((0x1fU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__accl = VL_SHIFTRS_III(32,32,32, vlSelf->doomsfx_core__DOT__pk2, 7U);
                __Vdly__doomsfx_core__DOT__accr = VL_SHIFTRS_III(32,32,32, vlSelf->doomsfx_core__DOT__pk3, 7U);
                __Vdly__doomsfx_core__DOT__st = 2U;
            } else if ((2U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if ((6U == (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                    __Vdly__doomsfx_core__DOT__l_a 
                        = (0x3fffU & ((IData)(vlSelf->doomsfx_core__DOT__w) 
                                      - (IData)(vlSelf->doomsfx_core__DOT__dl1)));
                    __Vdly__doomsfx_core__DOT__st = 0xfU;
                } else {
                    if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                        __Vdly__doomsfx_core__DOT__c_start 
                            = vlSelf->doomsfx_core__DOT__v_start
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_len 
                            = vlSelf->doomsfx_core__DOT__v_len
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_pos 
                            = vlSelf->doomsfx_core__DOT__v_pos
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_pi 
                            = vlSelf->doomsfx_core__DOT__v_pi
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_vl 
                            = vlSelf->doomsfx_core__DOT__v_vl
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_vr 
                            = vlSelf->doomsfx_core__DOT__v_vr
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_mu 
                            = vlSelf->doomsfx_core__DOT__v_mu
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_se 
                            = vlSelf->doomsfx_core__DOT__v_se
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_y 
                            = vlSelf->doomsfx_core__DOT__v_y
                            [vlSelf->doomsfx_core__DOT__vi];
                        __Vdly__doomsfx_core__DOT__c_id 
                            = vlSelf->doomsfx_core__DOT__v_id
                            [vlSelf->doomsfx_core__DOT__vi];
                    } else {
                        __Vdly__doomsfx_core__DOT__c_start = 0U;
                        __Vdly__doomsfx_core__DOT__c_len = 0U;
                        __Vdly__doomsfx_core__DOT__c_pos = 0U;
                        __Vdly__doomsfx_core__DOT__c_pi = 0U;
                        __Vdly__doomsfx_core__DOT__c_vl = 0U;
                        __Vdly__doomsfx_core__DOT__c_vr = 0U;
                        __Vdly__doomsfx_core__DOT__c_mu = 0U;
                        __Vdly__doomsfx_core__DOT__c_se = 0U;
                        __Vdly__doomsfx_core__DOT__c_y = 0U;
                        __Vdly__doomsfx_core__DOT__c_id = 0U;
                    }
                    if (((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi)) 
                         && (1U & ((IData)(vlSelf->doomsfx_core__DOT__v_look) 
                                   >> (IData)(vlSelf->doomsfx_core__DOT__vi))))) {
                        __Vdly__doomsfx_core__DOT__lk = 0U;
                        __Vdly__doomsfx_core__DOT__ea 
                            = ((IData)(2U) + (((5U 
                                                >= (IData)(vlSelf->doomsfx_core__DOT__vi))
                                                ? vlSelf->doomsfx_core__DOT__v_id
                                               [vlSelf->doomsfx_core__DOT__vi]
                                                : 0U) 
                                              << 2U));
                        vlSelf->r_addr = 0U;
                        vlSelf->r_oe = 1U;
                        __Vdly__doomsfx_core__DOT__rcnt = 0U;
                        __Vdly__doomsfx_core__DOT__ret = 3U;
                        __Vdly__doomsfx_core__DOT__st = 0x15U;
                    } else if (((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi)) 
                                && (1U & ((IData)(vlSelf->doomsfx_core__DOT__v_on) 
                                          >> (IData)(vlSelf->doomsfx_core__DOT__vi))))) {
                        __Vdly__doomsfx_core__DOT__st = 0x16U;
                    } else {
                        __Vdly__doomsfx_core__DOT__vi 
                            = (7U & ((IData)(1U) + (IData)(vlSelf->doomsfx_core__DOT__vi)));
                    }
                }
            } else if ((0x16U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__c_idx = 
                    VL_SHIFTR_III(32,32,32, vlSelf->doomsfx_core__DOT__c_pos, 0x10U);
                __Vdly__doomsfx_core__DOT__c_k = (0x1ffU 
                                                  & ((IData)(0x100U) 
                                                     - 
                                                     ((IData)(vlSelf->doomsfx_core__DOT__c_mu) 
                                                      << 1U)));
                __Vdly__doomsfx_core__DOT__st = 0x19U;
                __Vdly__doomsfx_core__DOT__c_fr = (0xffU 
                                                   & (vlSelf->doomsfx_core__DOT__c_pos 
                                                      >> 8U));
                __Vdly__doomsfx_core__DOT__c_a = (vlSelf->doomsfx_core__DOT__c_start 
                                                  + 
                                                  VL_SHIFTR_III(32,32,32, vlSelf->doomsfx_core__DOT__c_pos, 0x10U));
            } else if ((0x19U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vtask_doomsfx_core__DOT__psram__12__word 
                    = vlSelf->doomsfx_core__DOT__c_a;
                __Vdly__doomsfx_core__DOT__c_last = 
                    (((IData)(1U) + vlSelf->doomsfx_core__DOT__c_idx) 
                     >= vlSelf->doomsfx_core__DOT__c_len);
                vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__12__word 
                                               << 1U));
                vlSelf->r_oe = 1U;
                __Vdly__doomsfx_core__DOT__rcnt = 0U;
                __Vdly__doomsfx_core__DOT__ret = 4U;
                __Vdly__doomsfx_core__DOT__st = 0x15U;
            } else if ((3U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if ((4U & (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                    if ((2U & (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                        vlSelf->doomsfx_core__DOT____Vlvbound_h79f7a834__0 = 0U;
                        vlSelf->doomsfx_core__DOT____Vlvbound_hb2dcfb1d__0 
                            = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                               | (IData)(vlSelf->doomsfx_core__DOT__rq));
                        if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                            __Vdly__doomsfx_core__DOT__v_look 
                                = (((~ ((IData)(1U) 
                                        << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                    & (IData)(__Vdly__doomsfx_core__DOT__v_look)) 
                                   | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h79f7a834__0) 
                                               << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                            __Vdlyvval__doomsfx_core__DOT__v_len__v0 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_hb2dcfb1d__0;
                            __Vdlyvset__doomsfx_core__DOT__v_len__v0 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_len__v0 
                                = vlSelf->doomsfx_core__DOT__vi;
                        }
                        __Vdly__doomsfx_core__DOT__c_len 
                            = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                               | (IData)(vlSelf->doomsfx_core__DOT__rq));
                        if ((((0x5342U == (IData)(vlSelf->doomsfx_core__DOT__magic)) 
                              & ((IData)(vlSelf->doomsfx_core__DOT__c_id) 
                                 < (IData)(vlSelf->doomsfx_core__DOT__count))) 
                             & (0U != ((0xffff0000U 
                                        & vlSelf->doomsfx_core__DOT__tmp) 
                                       | (IData)(vlSelf->doomsfx_core__DOT__rq))))) {
                            vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__0 = 1U;
                            if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                                __Vdly__doomsfx_core__DOT__v_on 
                                    = (((~ ((IData)(1U) 
                                            << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                        & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                                       | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__0) 
                                                   << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                            }
                            __Vdly__doomsfx_core__DOT__st = 0x16U;
                        } else {
                            vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__1 = 0U;
                            if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                                __Vdly__doomsfx_core__DOT__v_on 
                                    = (((~ ((IData)(1U) 
                                            << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                        & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                                       | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__1) 
                                                   << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                            }
                            __Vdly__doomsfx_core__DOT__st = 2U;
                            __Vdly__doomsfx_core__DOT__vi 
                                = (7U & ((IData)(1U) 
                                         + (IData)(vlSelf->doomsfx_core__DOT__vi)));
                        }
                    } else if ((1U & (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                        vlSelf->doomsfx_core__DOT____Vlvbound_h79f7a834__0 = 0U;
                        vlSelf->doomsfx_core__DOT____Vlvbound_hb2dcfb1d__0 
                            = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                               | (IData)(vlSelf->doomsfx_core__DOT__rq));
                        if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                            __Vdly__doomsfx_core__DOT__v_look 
                                = (((~ ((IData)(1U) 
                                        << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                    & (IData)(__Vdly__doomsfx_core__DOT__v_look)) 
                                   | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h79f7a834__0) 
                                               << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                            __Vdlyvval__doomsfx_core__DOT__v_len__v1 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_hb2dcfb1d__0;
                            __Vdlyvset__doomsfx_core__DOT__v_len__v1 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_len__v1 
                                = vlSelf->doomsfx_core__DOT__vi;
                        }
                        __Vdly__doomsfx_core__DOT__c_len 
                            = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                               | (IData)(vlSelf->doomsfx_core__DOT__rq));
                        if ((((0x5342U == (IData)(vlSelf->doomsfx_core__DOT__magic)) 
                              & ((IData)(vlSelf->doomsfx_core__DOT__c_id) 
                                 < (IData)(vlSelf->doomsfx_core__DOT__count))) 
                             & (0U != ((0xffff0000U 
                                        & vlSelf->doomsfx_core__DOT__tmp) 
                                       | (IData)(vlSelf->doomsfx_core__DOT__rq))))) {
                            vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__0 = 1U;
                            if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                                __Vdly__doomsfx_core__DOT__v_on 
                                    = (((~ ((IData)(1U) 
                                            << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                        & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                                       | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__0) 
                                                   << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                            }
                            __Vdly__doomsfx_core__DOT__st = 0x16U;
                        } else {
                            vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__1 = 0U;
                            if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                                __Vdly__doomsfx_core__DOT__v_on 
                                    = (((~ ((IData)(1U) 
                                            << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                        & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                                       | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__1) 
                                                   << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                            }
                            __Vdly__doomsfx_core__DOT__st = 2U;
                            __Vdly__doomsfx_core__DOT__vi 
                                = (7U & ((IData)(1U) 
                                         + (IData)(vlSelf->doomsfx_core__DOT__vi)));
                        }
                    } else {
                        __Vtask_doomsfx_core__DOT__psram__13__word 
                            = ((IData)(3U) + vlSelf->doomsfx_core__DOT__ea);
                        __Vdly__doomsfx_core__DOT__tmp 
                            = ((0xffffU & __Vdly__doomsfx_core__DOT__tmp) 
                               | ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                  << 0x10U));
                        __Vdly__doomsfx_core__DOT__lk = 5U;
                        vlSelf->r_addr = (0x7ffffeU 
                                          & (__Vtask_doomsfx_core__DOT__psram__13__word 
                                             << 1U));
                        vlSelf->r_oe = 1U;
                        __Vdly__doomsfx_core__DOT__rcnt = 0U;
                        __Vdly__doomsfx_core__DOT__ret = 3U;
                        __Vdly__doomsfx_core__DOT__st = 0x15U;
                    }
                } else if ((2U & (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                    if ((1U & (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                        __Vtask_doomsfx_core__DOT__psram__14__word 
                            = ((IData)(2U) + vlSelf->doomsfx_core__DOT__ea);
                        __Vdly__doomsfx_core__DOT__c_start 
                            = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                               | (IData)(vlSelf->doomsfx_core__DOT__rq));
                        __Vdly__doomsfx_core__DOT__lk = 4U;
                        vlSelf->r_addr = (0x7ffffeU 
                                          & (__Vtask_doomsfx_core__DOT__psram__14__word 
                                             << 1U));
                        vlSelf->r_oe = 1U;
                        __Vdly__doomsfx_core__DOT__rcnt = 0U;
                        __Vdly__doomsfx_core__DOT__ret = 3U;
                        __Vdly__doomsfx_core__DOT__st = 0x15U;
                        vlSelf->doomsfx_core__DOT____Vlvbound_h28138821__0 
                            = ((0xffff0000U & vlSelf->doomsfx_core__DOT__tmp) 
                               | (IData)(vlSelf->doomsfx_core__DOT__rq));
                        if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                            __Vdlyvval__doomsfx_core__DOT__v_start__v0 
                                = vlSelf->doomsfx_core__DOT____Vlvbound_h28138821__0;
                            __Vdlyvset__doomsfx_core__DOT__v_start__v0 = 1U;
                            __Vdlyvdim0__doomsfx_core__DOT__v_start__v0 
                                = vlSelf->doomsfx_core__DOT__vi;
                        }
                    } else {
                        __Vtask_doomsfx_core__DOT__psram__15__word 
                            = ((IData)(1U) + vlSelf->doomsfx_core__DOT__ea);
                        __Vdly__doomsfx_core__DOT__tmp 
                            = ((0xffffU & __Vdly__doomsfx_core__DOT__tmp) 
                               | ((IData)(vlSelf->doomsfx_core__DOT__rq) 
                                  << 0x10U));
                        __Vdly__doomsfx_core__DOT__lk = 3U;
                        vlSelf->r_addr = (0x7ffffeU 
                                          & (__Vtask_doomsfx_core__DOT__psram__15__word 
                                             << 1U));
                        vlSelf->r_oe = 1U;
                        __Vdly__doomsfx_core__DOT__rcnt = 0U;
                        __Vdly__doomsfx_core__DOT__ret = 3U;
                        __Vdly__doomsfx_core__DOT__st = 0x15U;
                    }
                } else if ((1U & (IData)(vlSelf->doomsfx_core__DOT__lk))) {
                    __Vtask_doomsfx_core__DOT__psram__16__word 
                        = vlSelf->doomsfx_core__DOT__ea;
                    __Vdly__doomsfx_core__DOT__count 
                        = vlSelf->doomsfx_core__DOT__rq;
                    __Vdly__doomsfx_core__DOT__lk = 2U;
                    vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__16__word 
                                                   << 1U));
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 3U;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                } else {
                    __Vdly__doomsfx_core__DOT__magic 
                        = vlSelf->doomsfx_core__DOT__rq;
                    __Vdly__doomsfx_core__DOT__lk = 1U;
                    vlSelf->r_addr = 2U;
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 3U;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                }
            } else {
                __Vdly__doomsfx_core__DOT__s0 = (0x1ffffU 
                                                 & VL_EXTENDS_II(17,16, (IData)(vlSelf->doomsfx_core__DOT__rq)));
                if (vlSelf->doomsfx_core__DOT__c_last) {
                    __Vdly__doomsfx_core__DOT__s1 = 0U;
                    __Vdly__doomsfx_core__DOT__st = 6U;
                } else {
                    __Vtask_doomsfx_core__DOT__psram__18__word 
                        = ((IData)(1U) + vlSelf->doomsfx_core__DOT__c_a);
                    vlSelf->r_addr = (0x7ffffeU & (__Vtask_doomsfx_core__DOT__psram__18__word 
                                                   << 1U));
                    vlSelf->r_oe = 1U;
                    __Vdly__doomsfx_core__DOT__rcnt = 0U;
                    __Vdly__doomsfx_core__DOT__ret = 5U;
                    __Vdly__doomsfx_core__DOT__st = 0x15U;
                }
            }
        } else if (((((((((5U == (IData)(vlSelf->doomsfx_core__DOT__st)) 
                          | (6U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                         | (7U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                        | (8U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                       | (9U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                      | (0xaU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                     | (0xbU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                    | (0xcU == (IData)(vlSelf->doomsfx_core__DOT__st)))) {
            if ((5U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__s1 = (0x1ffffU 
                                                 & VL_EXTENDS_II(17,16, (IData)(vlSelf->doomsfx_core__DOT__rq)));
                __Vdly__doomsfx_core__DOT__st = 6U;
            } else if ((6U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__dd = (0x3ffffU 
                                                 & (VL_EXTENDS_II(18,17, vlSelf->doomsfx_core__DOT__s1) 
                                                    - 
                                                    VL_EXTENDS_II(18,17, vlSelf->doomsfx_core__DOT__s0)));
                __Vdly__doomsfx_core__DOT__st = 7U;
            } else if ((7U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__pr = (0xfffffffU 
                                                 & VL_MULS_III(28, 
                                                               (0xfffffffU 
                                                                & VL_EXTENDS_II(28,18, vlSelf->doomsfx_core__DOT__dd)), 
                                                               (0xfffffffU 
                                                                & VL_EXTENDS_II(28,9, (IData)(vlSelf->doomsfx_core__DOT__c_fr)))));
                __Vdly__doomsfx_core__DOT__st = 8U;
            } else if ((8U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__x = (0x3ffffU 
                                                & ((0xfffffffU 
                                                    & VL_EXTENDS_II(28,17, vlSelf->doomsfx_core__DOT__s0)) 
                                                   + 
                                                   (0xfffffffU 
                                                    & VL_SHIFTRS_III(28,28,32, vlSelf->doomsfx_core__DOT__pr, 8U))));
                __Vdly__doomsfx_core__DOT__st = 9U;
            } else if ((9U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__e = (0x7ffffU 
                                                & (VL_EXTENDS_II(19,18, vlSelf->doomsfx_core__DOT__x) 
                                                   - 
                                                   VL_EXTENDS_II(19,18, vlSelf->doomsfx_core__DOT__c_y)));
                __Vdly__doomsfx_core__DOT__st = 0xaU;
            } else if ((0xaU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__pk = (0x3fffffffU 
                                                 & VL_MULS_III(30, 
                                                               (0x3fffffffU 
                                                                & VL_EXTENDS_II(30,19, vlSelf->doomsfx_core__DOT__e)), 
                                                               (0x3fffffffU 
                                                                & VL_EXTENDS_II(30,10, (IData)(vlSelf->doomsfx_core__DOT__c_k)))));
                __Vdly__doomsfx_core__DOT__st = 0xbU;
            } else if ((0xbU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__y = (0x3ffffU 
                                                & ((0x3fffffffU 
                                                    & VL_EXTENDS_II(30,18, vlSelf->doomsfx_core__DOT__c_y)) 
                                                   + 
                                                   (0x3fffffffU 
                                                    & VL_SHIFTRS_III(30,30,32, vlSelf->doomsfx_core__DOT__pk, 8U))));
                __Vdly__doomsfx_core__DOT__st = 0xcU;
            } else {
                vlSelf->doomsfx_core__DOT____Vlvbound_h27055280__0 
                    = vlSelf->doomsfx_core__DOT__y;
                __Vdly__doomsfx_core__DOT__c_pos = 
                    (vlSelf->doomsfx_core__DOT__c_pos 
                     + ((IData)(vlSelf->doomsfx_core__DOT__c_pi) 
                        << 4U));
                if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                    __Vdlyvval__doomsfx_core__DOT__v_y__v1 
                        = vlSelf->doomsfx_core__DOT____Vlvbound_h27055280__0;
                    __Vdlyvset__doomsfx_core__DOT__v_y__v1 = 1U;
                    __Vdlyvdim0__doomsfx_core__DOT__v_y__v1 
                        = vlSelf->doomsfx_core__DOT__vi;
                }
                __Vdly__doomsfx_core__DOT__st = 0xdU;
                __Vdly__doomsfx_core__DOT__pl = (0x7ffffffU 
                                                 & VL_MULS_III(27, 
                                                               (0x7ffffffU 
                                                                & VL_EXTENDS_II(27,18, vlSelf->doomsfx_core__DOT__y)), 
                                                               (0x7ffffffU 
                                                                & VL_EXTENDS_II(27,8, (IData)(vlSelf->doomsfx_core__DOT__c_vl)))));
                __Vdly__doomsfx_core__DOT__prr = (0x7ffffffU 
                                                  & VL_MULS_III(27, 
                                                                (0x7ffffffU 
                                                                 & VL_EXTENDS_II(27,18, vlSelf->doomsfx_core__DOT__y)), 
                                                                (0x7ffffffU 
                                                                 & VL_EXTENDS_II(27,8, (IData)(vlSelf->doomsfx_core__DOT__c_vr)))));
                __Vdly__doomsfx_core__DOT__ps = (0x7ffffffU 
                                                 & VL_MULS_III(27, 
                                                               (0x7ffffffU 
                                                                & VL_EXTENDS_II(27,18, vlSelf->doomsfx_core__DOT__y)), 
                                                               (0x7ffffffU 
                                                                & VL_EXTENDS_II(27,8, (IData)(vlSelf->doomsfx_core__DOT__c_se)))));
            }
        } else if (((((((((0xdU == (IData)(vlSelf->doomsfx_core__DOT__st)) 
                          | (0xeU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                         | (0xfU == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                        | (0x10U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                       | (0x11U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                      | (0x12U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                     | (0x13U == (IData)(vlSelf->doomsfx_core__DOT__st))) 
                    | (0x14U == (IData)(vlSelf->doomsfx_core__DOT__st)))) {
            if ((0xdU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__accl = (vlSelf->doomsfx_core__DOT__accl 
                                                   + 
                                                   VL_SHIFTRS_III(32,32,32, 
                                                                  VL_EXTENDS_II(32,27, vlSelf->doomsfx_core__DOT__pl), 7U));
                __Vdly__doomsfx_core__DOT__accr = (vlSelf->doomsfx_core__DOT__accr 
                                                   + 
                                                   VL_SHIFTRS_III(32,32,32, 
                                                                  VL_EXTENDS_II(32,27, vlSelf->doomsfx_core__DOT__prr), 7U));
                __Vdly__doomsfx_core__DOT__send = (vlSelf->doomsfx_core__DOT__send 
                                                   + 
                                                   VL_SHIFTRS_III(32,32,32, 
                                                                  VL_EXTENDS_II(32,27, vlSelf->doomsfx_core__DOT__ps), 7U));
                vlSelf->doomsfx_core__DOT____Vlvbound_h52962fb4__0 
                    = vlSelf->doomsfx_core__DOT__c_pos;
                if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                    __Vdlyvval__doomsfx_core__DOT__v_pos__v1 
                        = vlSelf->doomsfx_core__DOT____Vlvbound_h52962fb4__0;
                    __Vdlyvset__doomsfx_core__DOT__v_pos__v1 = 1U;
                    __Vdlyvdim0__doomsfx_core__DOT__v_pos__v1 
                        = vlSelf->doomsfx_core__DOT__vi;
                }
                __Vdly__doomsfx_core__DOT__st = 0xeU;
            } else if ((0xeU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                if ((VL_SHIFTR_III(32,32,32, vlSelf->doomsfx_core__DOT__c_pos, 0x10U) 
                     >= vlSelf->doomsfx_core__DOT__c_len)) {
                    vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__2 = 0U;
                    if ((5U >= (IData)(vlSelf->doomsfx_core__DOT__vi))) {
                        __Vdly__doomsfx_core__DOT__v_on 
                            = (((~ ((IData)(1U) << (IData)(vlSelf->doomsfx_core__DOT__vi))) 
                                & (IData)(__Vdly__doomsfx_core__DOT__v_on)) 
                               | (0x3fU & ((IData)(vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__2) 
                                           << (IData)(vlSelf->doomsfx_core__DOT__vi))));
                    }
                }
                __Vdly__doomsfx_core__DOT__st = 2U;
                __Vdly__doomsfx_core__DOT__vi = (7U 
                                                 & ((IData)(1U) 
                                                    + (IData)(vlSelf->doomsfx_core__DOT__vi)));
            } else if ((0xfU == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__l_a = (0x3fffU 
                                                  & ((IData)(vlSelf->doomsfx_core__DOT__w) 
                                                     - (IData)(vlSelf->doomsfx_core__DOT__dl2)));
                __Vdly__doomsfx_core__DOT__st = 0x10U;
            } else if ((0x10U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__tl = vlSelf->doomsfx_core__DOT__l_q;
                __Vdly__doomsfx_core__DOT__st = 0x11U;
            } else if ((0x11U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__tr = vlSelf->doomsfx_core__DOT__l_q;
                __Vdly__doomsfx_core__DOT__st = 0x12U;
            } else if ((0x12U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__fb = VL_MULS_III(32, (IData)(0x2dU), 
                                                            ((((- (IData)(
                                                                          (1U 
                                                                           & ((IData)(vlSelf->doomsfx_core__DOT__tl) 
                                                                              >> 0xfU)))) 
                                                               << 0x10U) 
                                                              | (IData)(vlSelf->doomsfx_core__DOT__tl)) 
                                                             + 
                                                             (((- (IData)(
                                                                          (1U 
                                                                           & ((IData)(vlSelf->doomsfx_core__DOT__tr) 
                                                                              >> 0xfU)))) 
                                                               << 0x10U) 
                                                              | (IData)(vlSelf->doomsfx_core__DOT__tr))));
                __Vdly__doomsfx_core__DOT__st = 0x13U;
                __Vdly__doomsfx_core__DOT__ol = VL_MULS_III(32, 
                                                            (((- (IData)(
                                                                         (1U 
                                                                          & ((IData)(vlSelf->doomsfx_core__DOT__tl) 
                                                                             >> 0xfU)))) 
                                                              << 0x10U) 
                                                             | (IData)(vlSelf->doomsfx_core__DOT__tl)), (IData)(vlSelf->doomsfx_core__DOT__mix));
                __Vdly__doomsfx_core__DOT__orr = VL_MULS_III(32, 
                                                             (((- (IData)(
                                                                          (1U 
                                                                           & ((IData)(vlSelf->doomsfx_core__DOT__tr) 
                                                                              >> 0xfU)))) 
                                                               << 0x10U) 
                                                              | (IData)(vlSelf->doomsfx_core__DOT__tr)), (IData)(vlSelf->doomsfx_core__DOT__mix));
            } else if ((0x13U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
                __Vdly__doomsfx_core__DOT__ol = (vlSelf->doomsfx_core__DOT__accl 
                                                 + 
                                                 VL_SHIFTRS_III(32,32,32, vlSelf->doomsfx_core__DOT__ol, 7U));
                __Vdly__doomsfx_core__DOT__orr = (vlSelf->doomsfx_core__DOT__accr 
                                                  + 
                                                  VL_SHIFTRS_III(32,32,32, vlSelf->doomsfx_core__DOT__orr, 7U));
                __Vdly__doomsfx_core__DOT__ln = (VL_SHIFTRS_III(32,32,32, vlSelf->doomsfx_core__DOT__send, 2U) 
                                                 + 
                                                 VL_SHIFTRS_III(32,32,32, vlSelf->doomsfx_core__DOT__fb, 7U));
                __Vdly__doomsfx_core__DOT__st = 0x14U;
            } else {
                __Vfunc_doomsfx_core__DOT__clamp16__19__v 
                    = vlSelf->doomsfx_core__DOT__ln;
                __Vfunc_doomsfx_core__DOT__clamp16__20__v 
                    = vlSelf->doomsfx_core__DOT__ol;
                __Vfunc_doomsfx_core__DOT__clamp16__21__v 
                    = vlSelf->doomsfx_core__DOT__orr;
                __Vfunc_doomsfx_core__DOT__clamp16__19__Vfuncout 
                    = (VL_LTS_III(32, 0x7fffU, __Vfunc_doomsfx_core__DOT__clamp16__19__v)
                        ? 0x7fffU : (VL_GTS_III(32, 0xffff8000U, __Vfunc_doomsfx_core__DOT__clamp16__19__v)
                                      ? 0x8000U : (0xffffU 
                                                   & __Vfunc_doomsfx_core__DOT__clamp16__19__v)));
                __Vfunc_doomsfx_core__DOT__clamp16__20__Vfuncout 
                    = (VL_LTS_III(32, 0x7fffU, __Vfunc_doomsfx_core__DOT__clamp16__20__v)
                        ? 0x7fffU : (VL_GTS_III(32, 0xffff8000U, __Vfunc_doomsfx_core__DOT__clamp16__20__v)
                                      ? 0x8000U : (0xffffU 
                                                   & __Vfunc_doomsfx_core__DOT__clamp16__20__v)));
                __Vfunc_doomsfx_core__DOT__clamp16__21__Vfuncout 
                    = (VL_LTS_III(32, 0x7fffU, __Vfunc_doomsfx_core__DOT__clamp16__21__v)
                        ? 0x7fffU : (VL_GTS_III(32, 0xffff8000U, __Vfunc_doomsfx_core__DOT__clamp16__21__v)
                                      ? 0x8000U : (0xffffU 
                                                   & __Vfunc_doomsfx_core__DOT__clamp16__21__v)));
                __Vdly__doomsfx_core__DOT__l_a = vlSelf->doomsfx_core__DOT__w;
                vlSelf->doomsfx_core__DOT__l_d = __Vfunc_doomsfx_core__DOT__clamp16__19__Vfuncout;
                vlSelf->doomsfx_core__DOT__l_we = 1U;
                vlSelf->snd_l = __Vfunc_doomsfx_core__DOT__clamp16__20__Vfuncout;
                vlSelf->snd_r = __Vfunc_doomsfx_core__DOT__clamp16__21__Vfuncout;
                __Vdly__doomsfx_core__DOT__st = 0U;
                __Vdly__doomsfx_core__DOT__w = (0x3fffU 
                                                & ((IData)(1U) 
                                                   + (IData)(vlSelf->doomsfx_core__DOT__w)));
            }
        } else if ((0x15U == (IData)(vlSelf->doomsfx_core__DOT__st))) {
            __Vdly__doomsfx_core__DOT__rcnt = (7U & 
                                               ((IData)(1U) 
                                                + (IData)(vlSelf->doomsfx_core__DOT__rcnt)));
            if ((6U == (IData)(vlSelf->doomsfx_core__DOT__rcnt))) {
                __Vdly__doomsfx_core__DOT__rq = vlSelf->rom1_do;
                vlSelf->r_oe = 0U;
                __Vdly__doomsfx_core__DOT__st = vlSelf->doomsfx_core__DOT__ret;
            }
        } else {
            __Vdly__doomsfx_core__DOT__st = 0U;
        }
    }
    vlSelf->doomsfx_core__DOT__p_need = __Vdly__doomsfx_core__DOT__p_need;
    vlSelf->doomsfx_core__DOT__p_got = __Vdly__doomsfx_core__DOT__p_got;
    vlSelf->doomsfx_core__DOT__p_op = __Vdly__doomsfx_core__DOT__p_op;
    vlSelf->doomsfx_core__DOT__n_bad = __Vdly__doomsfx_core__DOT__n_bad;
    vlSelf->doomsfx_core__DOT__cst = __Vdly__doomsfx_core__DOT__cst;
    if (__Vdlyvset__doomsfx_core__DOT__p_a__v0) {
        vlSelf->doomsfx_core__DOT__p_a[__Vdlyvdim0__doomsfx_core__DOT__p_a__v0] 
            = __Vdlyvval__doomsfx_core__DOT__p_a__v0;
    }
    vlSelf->doomsfx_core__DOT__room = __Vdly__doomsfx_core__DOT__room;
    vlSelf->doomsfx_core__DOT__mix = __Vdly__doomsfx_core__DOT__mix;
    vlSelf->doomsfx_core__DOT__w = __Vdly__doomsfx_core__DOT__w;
    vlSelf->doomsfx_core__DOT__dl1 = __Vdly__doomsfx_core__DOT__dl1;
    vlSelf->doomsfx_core__DOT__dl2 = __Vdly__doomsfx_core__DOT__dl2;
    vlSelf->doomsfx_core__DOT__m_vol = __Vdly__doomsfx_core__DOT__m_vol;
    vlSelf->doomsfx_core__DOT__m_loop = __Vdly__doomsfx_core__DOT__m_loop;
    vlSelf->doomsfx_core__DOT__m_phase = __Vdly__doomsfx_core__DOT__m_phase;
    vlSelf->doomsfx_core__DOT__m_hi = __Vdly__doomsfx_core__DOT__m_hi;
    vlSelf->doomsfx_core__DOT__m_stream = __Vdly__doomsfx_core__DOT__m_stream;
    vlSelf->doomsfx_core__DOT__m_hc = __Vdly__doomsfx_core__DOT__m_hc;
    vlSelf->doomsfx_core__DOT__mf_n = __Vdly__doomsfx_core__DOT__mf_n;
    vlSelf->doomsfx_core__DOT__f_rd = __Vdly__doomsfx_core__DOT__f_rd;
    vlSelf->doomsfx_core__DOT__cw = __Vdly__doomsfx_core__DOT__cw;
    vlSelf->doomsfx_core__DOT__n_ticks = __Vdly__doomsfx_core__DOT__n_ticks;
    vlSelf->doomsfx_core__DOT__accl = __Vdly__doomsfx_core__DOT__accl;
    vlSelf->doomsfx_core__DOT__accr = __Vdly__doomsfx_core__DOT__accr;
    vlSelf->doomsfx_core__DOT__send = __Vdly__doomsfx_core__DOT__send;
    vlSelf->doomsfx_core__DOT__vi = __Vdly__doomsfx_core__DOT__vi;
    vlSelf->doomsfx_core__DOT__n_cmds = __Vdly__doomsfx_core__DOT__n_cmds;
    vlSelf->doomsfx_core__DOT__tmp = __Vdly__doomsfx_core__DOT__tmp;
    vlSelf->doomsfx_core__DOT__m_sact = __Vdly__doomsfx_core__DOT__m_sact;
    vlSelf->doomsfx_core__DOT__bsy = __Vdly__doomsfx_core__DOT__bsy;
    vlSelf->doomsfx_core__DOT__m_rp = __Vdly__doomsfx_core__DOT__m_rp;
    vlSelf->doomsfx_core__DOT__pcnt = __Vdly__doomsfx_core__DOT__pcnt;
    vlSelf->doomsfx_core__DOT__pbad = __Vdly__doomsfx_core__DOT__pbad;
    vlSelf->doomsfx_core__DOT__mf_w = __Vdly__doomsfx_core__DOT__mf_w;
    vlSelf->doomsfx_core__DOT__m_out = __Vdly__doomsfx_core__DOT__m_out;
    vlSelf->doomsfx_core__DOT__m_outr = __Vdly__doomsfx_core__DOT__m_outr;
    vlSelf->doomsfx_core__DOT__m_magic = __Vdly__doomsfx_core__DOT__m_magic;
    vlSelf->doomsfx_core__DOT__m_lenhi = __Vdly__doomsfx_core__DOT__m_lenhi;
    vlSelf->doomsfx_core__DOT__m_len = __Vdly__doomsfx_core__DOT__m_len;
    vlSelf->doomsfx_core__DOT__m_pred = __Vdly__doomsfx_core__DOT__m_pred;
    vlSelf->doomsfx_core__DOT__m_idx = __Vdly__doomsfx_core__DOT__m_idx;
    vlSelf->doomsfx_core__DOT__m_predr = __Vdly__doomsfx_core__DOT__m_predr;
    vlSelf->doomsfx_core__DOT__m_idxr = __Vdly__doomsfx_core__DOT__m_idxr;
    vlSelf->doomsfx_core__DOT__m_cw = __Vdly__doomsfx_core__DOT__m_cw;
    vlSelf->doomsfx_core__DOT__rq = __Vdly__doomsfx_core__DOT__rq;
    vlSelf->doomsfx_core__DOT__m_on = __Vdly__doomsfx_core__DOT__m_on;
    vlSelf->doomsfx_core__DOT__m_start = __Vdly__doomsfx_core__DOT__m_start;
    vlSelf->doomsfx_core__DOT__lk = __Vdly__doomsfx_core__DOT__lk;
    vlSelf->doomsfx_core__DOT__rcnt = __Vdly__doomsfx_core__DOT__rcnt;
    vlSelf->doomsfx_core__DOT__ret = __Vdly__doomsfx_core__DOT__ret;
    vlSelf->doomsfx_core__DOT__m_held = __Vdly__doomsfx_core__DOT__m_held;
    vlSelf->doomsfx_core__DOT__magic = __Vdly__doomsfx_core__DOT__magic;
    vlSelf->doomsfx_core__DOT__m_nib = __Vdly__doomsfx_core__DOT__m_nib;
    vlSelf->doomsfx_core__DOT__m_nibr = __Vdly__doomsfx_core__DOT__m_nibr;
    vlSelf->doomsfx_core__DOT__m_stp = __Vdly__doomsfx_core__DOT__m_stp;
    vlSelf->doomsfx_core__DOT__m_stpr = __Vdly__doomsfx_core__DOT__m_stpr;
    vlSelf->doomsfx_core__DOT__m_prev2r = __Vdly__doomsfx_core__DOT__m_prev2r;
    vlSelf->doomsfx_core__DOT__m_prev2 = __Vdly__doomsfx_core__DOT__m_prev2;
    vlSelf->doomsfx_core__DOT__pk2 = __Vdly__doomsfx_core__DOT__pk2;
    vlSelf->doomsfx_core__DOT__pk3 = __Vdly__doomsfx_core__DOT__pk3;
    vlSelf->doomsfx_core__DOT__c_start = __Vdly__doomsfx_core__DOT__c_start;
    vlSelf->doomsfx_core__DOT__c_len = __Vdly__doomsfx_core__DOT__c_len;
    vlSelf->doomsfx_core__DOT__c_pos = __Vdly__doomsfx_core__DOT__c_pos;
    vlSelf->doomsfx_core__DOT__c_pi = __Vdly__doomsfx_core__DOT__c_pi;
    vlSelf->doomsfx_core__DOT__c_vl = __Vdly__doomsfx_core__DOT__c_vl;
    vlSelf->doomsfx_core__DOT__c_vr = __Vdly__doomsfx_core__DOT__c_vr;
    vlSelf->doomsfx_core__DOT__c_mu = __Vdly__doomsfx_core__DOT__c_mu;
    vlSelf->doomsfx_core__DOT__c_se = __Vdly__doomsfx_core__DOT__c_se;
    vlSelf->doomsfx_core__DOT__c_y = __Vdly__doomsfx_core__DOT__c_y;
    vlSelf->doomsfx_core__DOT__c_id = __Vdly__doomsfx_core__DOT__c_id;
    vlSelf->doomsfx_core__DOT__v_look = __Vdly__doomsfx_core__DOT__v_look;
    vlSelf->doomsfx_core__DOT__ea = __Vdly__doomsfx_core__DOT__ea;
    vlSelf->doomsfx_core__DOT__v_on = __Vdly__doomsfx_core__DOT__v_on;
    vlSelf->doomsfx_core__DOT__c_idx = __Vdly__doomsfx_core__DOT__c_idx;
    vlSelf->doomsfx_core__DOT__c_k = __Vdly__doomsfx_core__DOT__c_k;
    vlSelf->doomsfx_core__DOT__c_fr = __Vdly__doomsfx_core__DOT__c_fr;
    vlSelf->doomsfx_core__DOT__c_a = __Vdly__doomsfx_core__DOT__c_a;
    vlSelf->doomsfx_core__DOT__c_last = __Vdly__doomsfx_core__DOT__c_last;
    vlSelf->doomsfx_core__DOT__count = __Vdly__doomsfx_core__DOT__count;
    vlSelf->doomsfx_core__DOT__s0 = __Vdly__doomsfx_core__DOT__s0;
    vlSelf->doomsfx_core__DOT__s1 = __Vdly__doomsfx_core__DOT__s1;
    vlSelf->doomsfx_core__DOT__dd = __Vdly__doomsfx_core__DOT__dd;
    vlSelf->doomsfx_core__DOT__pr = __Vdly__doomsfx_core__DOT__pr;
    vlSelf->doomsfx_core__DOT__x = __Vdly__doomsfx_core__DOT__x;
    vlSelf->doomsfx_core__DOT__e = __Vdly__doomsfx_core__DOT__e;
    vlSelf->doomsfx_core__DOT__pk = __Vdly__doomsfx_core__DOT__pk;
    vlSelf->doomsfx_core__DOT__y = __Vdly__doomsfx_core__DOT__y;
    vlSelf->doomsfx_core__DOT__pl = __Vdly__doomsfx_core__DOT__pl;
    vlSelf->doomsfx_core__DOT__prr = __Vdly__doomsfx_core__DOT__prr;
    vlSelf->doomsfx_core__DOT__ps = __Vdly__doomsfx_core__DOT__ps;
    vlSelf->doomsfx_core__DOT__tl = __Vdly__doomsfx_core__DOT__tl;
    vlSelf->doomsfx_core__DOT__tr = __Vdly__doomsfx_core__DOT__tr;
    vlSelf->doomsfx_core__DOT__fb = __Vdly__doomsfx_core__DOT__fb;
    vlSelf->doomsfx_core__DOT__ol = __Vdly__doomsfx_core__DOT__ol;
    vlSelf->doomsfx_core__DOT__orr = __Vdly__doomsfx_core__DOT__orr;
    vlSelf->doomsfx_core__DOT__ln = __Vdly__doomsfx_core__DOT__ln;
    if (__Vdlyvset__doomsfx_core__DOT__fifo__v0) {
        vlSelf->doomsfx_core__DOT__fifo[__Vdlyvdim0__doomsfx_core__DOT__fifo__v0] 
            = __Vdlyvval__doomsfx_core__DOT__fifo__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_id__v0) {
        vlSelf->doomsfx_core__DOT__v_id[__Vdlyvdim0__doomsfx_core__DOT__v_id__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_id__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_start__v0) {
        vlSelf->doomsfx_core__DOT__v_start[__Vdlyvdim0__doomsfx_core__DOT__v_start__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_start__v0;
    }
    vlSelf->doomsfx_core__DOT__m_st = __Vdly__doomsfx_core__DOT__m_st;
    vlSelf->doomsfx_core__DOT__m_pos = __Vdly__doomsfx_core__DOT__m_pos;
    vlSelf->doomsfx_core__DOT__st = __Vdly__doomsfx_core__DOT__st;
    vlSelf->doomsfx_core__DOT__pend_tick = __Vdly__doomsfx_core__DOT__pend_tick;
    vlSelf->doomsfx_core__DOT__f_n = __Vdly__doomsfx_core__DOT__f_n;
    if (__Vdlyvset__doomsfx_core__DOT__v_vl__v0) {
        vlSelf->doomsfx_core__DOT__v_vl[__Vdlyvdim0__doomsfx_core__DOT__v_vl__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_vl__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_vl__v1) {
        vlSelf->doomsfx_core__DOT__v_vl[__Vdlyvdim0__doomsfx_core__DOT__v_vl__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_vl__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_vr__v0) {
        vlSelf->doomsfx_core__DOT__v_vr[__Vdlyvdim0__doomsfx_core__DOT__v_vr__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_vr__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_vr__v1) {
        vlSelf->doomsfx_core__DOT__v_vr[__Vdlyvdim0__doomsfx_core__DOT__v_vr__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_vr__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_pi__v0) {
        vlSelf->doomsfx_core__DOT__v_pi[__Vdlyvdim0__doomsfx_core__DOT__v_pi__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_pi__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_pi__v1) {
        vlSelf->doomsfx_core__DOT__v_pi[__Vdlyvdim0__doomsfx_core__DOT__v_pi__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_pi__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_mu__v0) {
        vlSelf->doomsfx_core__DOT__v_mu[__Vdlyvdim0__doomsfx_core__DOT__v_mu__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_mu__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_mu__v1) {
        vlSelf->doomsfx_core__DOT__v_mu[__Vdlyvdim0__doomsfx_core__DOT__v_mu__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_mu__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_se__v0) {
        vlSelf->doomsfx_core__DOT__v_se[__Vdlyvdim0__doomsfx_core__DOT__v_se__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_se__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_se__v1) {
        vlSelf->doomsfx_core__DOT__v_se[__Vdlyvdim0__doomsfx_core__DOT__v_se__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_se__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_len__v0) {
        vlSelf->doomsfx_core__DOT__v_len[__Vdlyvdim0__doomsfx_core__DOT__v_len__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_len__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_len__v1) {
        vlSelf->doomsfx_core__DOT__v_len[__Vdlyvdim0__doomsfx_core__DOT__v_len__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_len__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_y__v0) {
        vlSelf->doomsfx_core__DOT__v_y[__Vdlyvdim0__doomsfx_core__DOT__v_y__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_y__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_y__v1) {
        vlSelf->doomsfx_core__DOT__v_y[__Vdlyvdim0__doomsfx_core__DOT__v_y__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_y__v1;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_pos__v0) {
        vlSelf->doomsfx_core__DOT__v_pos[__Vdlyvdim0__doomsfx_core__DOT__v_pos__v0] 
            = __Vdlyvval__doomsfx_core__DOT__v_pos__v0;
    }
    if (__Vdlyvset__doomsfx_core__DOT__v_pos__v1) {
        vlSelf->doomsfx_core__DOT__v_pos[__Vdlyvdim0__doomsfx_core__DOT__v_pos__v1] 
            = __Vdlyvval__doomsfx_core__DOT__v_pos__v1;
    }
    vlSelf->doomsfx_core__DOT__m_base = ((IData)(vlSelf->doomsfx_core__DOT__m_low)
                                          ? 0U : 0x100000U);
    vlSelf->doomsfx_core__DOT__m_needw = (1U & ((IData)(vlSelf->doomsfx_core__DOT__m_st)
                                                 ? 
                                                (~ vlSelf->doomsfx_core__DOT__m_pos)
                                                 : 
                                                (0U 
                                                 == 
                                                 (3U 
                                                  & vlSelf->doomsfx_core__DOT__m_pos))));
    vlSelf->doomsfx_core__DOT__pop = ((~ ((IData)(vlSelf->doomsfx_core__DOT__pend_tick) 
                                          | (0U == (IData)(vlSelf->doomsfx_core__DOT__f_n)))) 
                                      & (0U == (IData)(vlSelf->doomsfx_core__DOT__st)));
    vlSelf->doomsfx_core__DOT__mf_q = vlSelf->doomsfx_core__DOT__mfifo
        [vlSelf->doomsfx_core__DOT__mf_r];
    vlSelf->doomsfx_core__DOT__l_q = vlSelf->doomsfx_core__DOT__line
        [vlSelf->doomsfx_core__DOT__l_a];
    vlSelf->doomsfx_core__DOT__mf_r = __Vdly__doomsfx_core__DOT__mf_r;
    if (__Vdlyvset__doomsfx_core__DOT__mfifo__v0) {
        vlSelf->doomsfx_core__DOT__mfifo[__Vdlyvdim0__doomsfx_core__DOT__mfifo__v0] 
            = __Vdlyvval__doomsfx_core__DOT__mfifo__v0;
    }
    vlSelf->doomsfx_core__DOT__l_a = __Vdly__doomsfx_core__DOT__l_a;
    if (__Vdlyvset__doomsfx_core__DOT__line__v0) {
        vlSelf->doomsfx_core__DOT__line[__Vdlyvdim0__doomsfx_core__DOT__line__v0] 
            = __Vdlyvval__doomsfx_core__DOT__line__v0;
    }
}

void Vdoomsfx_core___024root___eval_nba(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vdoomsfx_core___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void Vdoomsfx_core___024root___eval_triggers__act(Vdoomsfx_core___024root* vlSelf);

bool Vdoomsfx_core___024root___eval_phase__act(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vdoomsfx_core___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vdoomsfx_core___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vdoomsfx_core___024root___eval_phase__nba(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vdoomsfx_core___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__ico(Vdoomsfx_core___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__nba(Vdoomsfx_core___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__act(Vdoomsfx_core___024root* vlSelf);
#endif  // VL_DEBUG

void Vdoomsfx_core___024root___eval(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vdoomsfx_core___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("../rtl/doomsfx_core.sv", 10, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vdoomsfx_core___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vdoomsfx_core___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("../rtl/doomsfx_core.sv", 10, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vdoomsfx_core___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("../rtl/doomsfx_core.sv", 10, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vdoomsfx_core___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vdoomsfx_core___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vdoomsfx_core___024root___eval_debug_assertions(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst & 0xfeU))) {
        Verilated::overWidthError("rst");}
    if (VL_UNLIKELY((vlSelf->tick & 0xfeU))) {
        Verilated::overWidthError("tick");}
    if (VL_UNLIKELY((vlSelf->addr & 0xff000000U))) {
        Verilated::overWidthError("addr");}
    if (VL_UNLIKELY((vlSelf->ce_lo_n & 0xfeU))) {
        Verilated::overWidthError("ce_lo_n");}
    if (VL_UNLIKELY((vlSelf->oe_n & 0xfeU))) {
        Verilated::overWidthError("oe_n");}
    if (VL_UNLIKELY((vlSelf->s_busy & 0xfeU))) {
        Verilated::overWidthError("s_busy");}
}
#endif  // VL_DEBUG
