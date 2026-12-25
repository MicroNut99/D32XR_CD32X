// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdoomsfx_core.h for the primary calling header

#include "Vdoomsfx_core__pch.h"
#include "Vdoomsfx_core___024root.h"

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_static(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_initial(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
}

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_final(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__stl(Vdoomsfx_core___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vdoomsfx_core___024root___eval_phase__stl(Vdoomsfx_core___024root* vlSelf);

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_settle(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vdoomsfx_core___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("../rtl/doomsfx_core.sv", 10, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vdoomsfx_core___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__stl(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vdoomsfx_core___024root___stl_sequent__TOP__0(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___stl_sequent__TOP__0\n"); );
    // Body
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
    vlSelf->doomsfx_core__DOT__win_rd = ((~ (IData)(vlSelf->oe_n)) 
                                         & ((~ (IData)(vlSelf->ce_lo_n)) 
                                            & (0x3ffc00U 
                                               == (0x3ffc00U 
                                                   & vlSelf->addr))));
    vlSelf->area_rd = ((IData)(vlSelf->doomsfx_core__DOT__win_rd) 
                       & (vlSelf->addr >> 9U));
}

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_stl(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vdoomsfx_core___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_triggers__stl(Vdoomsfx_core___024root* vlSelf);

VL_ATTR_COLD bool Vdoomsfx_core___024root___eval_phase__stl(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vdoomsfx_core___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vdoomsfx_core___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__ico(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__act(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__nba(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vdoomsfx_core___024root___ctor_var_reset(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst = VL_RAND_RESET_I(1);
    vlSelf->tick = VL_RAND_RESET_I(1);
    vlSelf->addr = VL_RAND_RESET_I(24);
    vlSelf->ce_lo_n = VL_RAND_RESET_I(1);
    vlSelf->oe_n = VL_RAND_RESET_I(1);
    vlSelf->area_rd = VL_RAND_RESET_I(1);
    vlSelf->q = VL_RAND_RESET_I(16);
    vlSelf->r_addr = VL_RAND_RESET_I(23);
    vlSelf->r_oe = VL_RAND_RESET_I(1);
    vlSelf->rom1_do = VL_RAND_RESET_I(16);
    vlSelf->s_addr = VL_RAND_RESET_I(18);
    vlSelf->s_oe = VL_RAND_RESET_I(1);
    vlSelf->sram_do = VL_RAND_RESET_I(16);
    vlSelf->s_busy = VL_RAND_RESET_I(1);
    vlSelf->snd_l = VL_RAND_RESET_I(16);
    vlSelf->snd_r = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__win_rd = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__cst = VL_RAND_RESET_I(4);
    vlSelf->doomsfx_core__DOT__n_cmds = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__n_bad = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__n_ticks = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__count = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__lastop = VL_RAND_RESET_I(8);
    vlSelf->doomsfx_core__DOT__v_on = VL_RAND_RESET_I(6);
    vlSelf->doomsfx_core__DOT__v_look = VL_RAND_RESET_I(6);
    vlSelf->doomsfx_core__DOT__p_op = VL_RAND_RESET_I(8);
    vlSelf->doomsfx_core__DOT__p_need = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__p_got = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 7; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__p_a[__Vi0] = VL_RAND_RESET_I(7);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__fifo[__Vi0] = VL_RAND_RESET_Q(63);
    }
    vlSelf->doomsfx_core__DOT__f_wr = VL_RAND_RESET_I(2);
    vlSelf->doomsfx_core__DOT__f_rd = VL_RAND_RESET_I(2);
    vlSelf->doomsfx_core__DOT__f_n = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__push = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__push_w = VL_RAND_RESET_Q(63);
    vlSelf->doomsfx_core__DOT__pop = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__n_bad_inc = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_id[__Vi0] = VL_RAND_RESET_I(7);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_vl[__Vi0] = VL_RAND_RESET_I(7);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_vr[__Vi0] = VL_RAND_RESET_I(7);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_mu[__Vi0] = VL_RAND_RESET_I(7);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_se[__Vi0] = VL_RAND_RESET_I(7);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_pi[__Vi0] = VL_RAND_RESET_I(14);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_start[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_len[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_pos[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__v_y[__Vi0] = VL_RAND_RESET_I(18);
    }
    vlSelf->doomsfx_core__DOT__room = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__mix = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__dl1 = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT__dl2 = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT__m_on = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_start = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_loop = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_phase = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_vol = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__m_idx = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__m_pred = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__m_prev2 = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__m_pos = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__m_len = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__m_out = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__m_nib = VL_RAND_RESET_I(4);
    vlSelf->doomsfx_core__DOT__m_stp = VL_RAND_RESET_I(15);
    vlSelf->doomsfx_core__DOT__m_st = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_low = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_hi = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_idxr = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__m_predr = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__m_prev2r = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__m_outr = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__m_nibr = VL_RAND_RESET_I(4);
    vlSelf->doomsfx_core__DOT__m_stpr = VL_RAND_RESET_I(15);
    vlSelf->doomsfx_core__DOT__m_base = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__m_stream = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_sact = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__m_hc = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__m_cw = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__m_magic = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__m_lenhi = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__m_rp = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__m_held = VL_RAND_RESET_I(16);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__mfifo[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->doomsfx_core__DOT__mf_r = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__mf_w = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__mf_n = VL_RAND_RESET_I(8);
    vlSelf->doomsfx_core__DOT__mf_q = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__mf_d = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__mf_we = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__bsy = VL_RAND_RESET_I(2);
    vlSelf->doomsfx_core__DOT__pbad = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__pcnt = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__m_needw = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__dlt = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__np = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__ima_dec__Vstatic__ni = VL_RAND_RESET_I(8);
    for (int __Vi0 = 0; __Vi0 < 16384; ++__Vi0) {
        vlSelf->doomsfx_core__DOT__line[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->doomsfx_core__DOT__l_a = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT__l_q = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__l_d = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__l_we = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__w = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT__st = VL_RAND_RESET_I(6);
    vlSelf->doomsfx_core__DOT__ret = VL_RAND_RESET_I(6);
    vlSelf->doomsfx_core__DOT__vi = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__lk = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__rcnt = VL_RAND_RESET_I(3);
    vlSelf->doomsfx_core__DOT__rq = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__pend_tick = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__accl = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__accr = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__send = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__s0 = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__s1 = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__dd = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__x = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__y = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__e = VL_RAND_RESET_I(19);
    vlSelf->doomsfx_core__DOT__pr = VL_RAND_RESET_I(28);
    vlSelf->doomsfx_core__DOT__pk = VL_RAND_RESET_I(30);
    vlSelf->doomsfx_core__DOT__pl = VL_RAND_RESET_I(27);
    vlSelf->doomsfx_core__DOT__prr = VL_RAND_RESET_I(27);
    vlSelf->doomsfx_core__DOT__ps = VL_RAND_RESET_I(27);
    vlSelf->doomsfx_core__DOT__ol = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__orr = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__ln = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__fb = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__tl = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__tr = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__magic = VL_RAND_RESET_I(16);
    vlSelf->doomsfx_core__DOT__tmp = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__cw = VL_RAND_RESET_Q(63);
    vlSelf->doomsfx_core__DOT__pk2 = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__pk3 = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__c_start = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__c_len = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__c_pos = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__c_idx = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__c_a = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__c_pi = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT__c_vl = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__c_vr = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__c_mu = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__c_se = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__c_id = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT__c_y = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT__c_k = VL_RAND_RESET_I(9);
    vlSelf->doomsfx_core__DOT__c_fr = VL_RAND_RESET_I(8);
    vlSelf->doomsfx_core__DOT__c_last = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT__ea = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__parse__DOT__inc = VL_RAND_RESET_I(2);
    vlSelf->doomsfx_core__DOT__mdec__DOT__dq = VL_RAND_RESET_I(24);
    vlSelf->doomsfx_core__DOT__mdecr__DOT__dq = VL_RAND_RESET_I(24);
    vlSelf->doomsfx_core__DOT__mend__DOT__ol2 = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__mend__DOT__or2 = VL_RAND_RESET_I(17);
    vlSelf->doomsfx_core__DOT__mvol__DOT__mo = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__mvol__DOT__mv = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__mvolr__DOT__mo = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT__mvolr__DOT__mv = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT____Vlvbound_h9c8884c7__0 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h3b229d9c__0 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_h843dc62b__0 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_h7c8f5bfd__0 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_hea775bc4__0 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h6079191e__0 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h14c12720__0 = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT____Vlvbound_h7a77ab44__0 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_hb7262f65__0 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h166d90d3__0 = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT____Vlvbound_h62d9f09f__0 = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT____Vlvbound_hea775bc4__1 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h6079191e__1 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h14c12720__1 = VL_RAND_RESET_I(14);
    vlSelf->doomsfx_core__DOT____Vlvbound_h7a77ab44__1 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_hb7262f65__1 = VL_RAND_RESET_I(7);
    vlSelf->doomsfx_core__DOT____Vlvbound_h3b229d9c__1 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_h843dc62b__1 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_h28138821__0 = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT____Vlvbound_h79f7a834__0 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_hb2dcfb1d__0 = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__0 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__1 = VL_RAND_RESET_I(1);
    vlSelf->doomsfx_core__DOT____Vlvbound_h27055280__0 = VL_RAND_RESET_I(18);
    vlSelf->doomsfx_core__DOT____Vlvbound_h52962fb4__0 = VL_RAND_RESET_I(32);
    vlSelf->doomsfx_core__DOT____Vlvbound_h9cda43b8__2 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
