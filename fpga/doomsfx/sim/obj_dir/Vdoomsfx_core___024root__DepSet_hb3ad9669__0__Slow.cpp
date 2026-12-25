// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdoomsfx_core.h for the primary calling header

#include "Vdoomsfx_core__pch.h"
#include "Vdoomsfx_core__Syms.h"
#include "Vdoomsfx_core___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vdoomsfx_core___024root___dump_triggers__stl(Vdoomsfx_core___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vdoomsfx_core___024root___eval_triggers__stl(Vdoomsfx_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdoomsfx_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdoomsfx_core___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.set(0U, (IData)(vlSelf->__VstlFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vdoomsfx_core___024root___dump_triggers__stl(vlSelf);
    }
#endif
}
