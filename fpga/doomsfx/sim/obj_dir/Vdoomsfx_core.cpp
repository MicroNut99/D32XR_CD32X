// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vdoomsfx_core__pch.h"

//============================================================
// Constructors

Vdoomsfx_core::Vdoomsfx_core(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vdoomsfx_core__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , rst{vlSymsp->TOP.rst}
    , tick{vlSymsp->TOP.tick}
    , ce_lo_n{vlSymsp->TOP.ce_lo_n}
    , oe_n{vlSymsp->TOP.oe_n}
    , area_rd{vlSymsp->TOP.area_rd}
    , r_oe{vlSymsp->TOP.r_oe}
    , s_oe{vlSymsp->TOP.s_oe}
    , s_busy{vlSymsp->TOP.s_busy}
    , q{vlSymsp->TOP.q}
    , rom1_do{vlSymsp->TOP.rom1_do}
    , sram_do{vlSymsp->TOP.sram_do}
    , snd_l{vlSymsp->TOP.snd_l}
    , snd_r{vlSymsp->TOP.snd_r}
    , addr{vlSymsp->TOP.addr}
    , r_addr{vlSymsp->TOP.r_addr}
    , s_addr{vlSymsp->TOP.s_addr}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vdoomsfx_core::Vdoomsfx_core(const char* _vcname__)
    : Vdoomsfx_core(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vdoomsfx_core::~Vdoomsfx_core() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vdoomsfx_core___024root___eval_debug_assertions(Vdoomsfx_core___024root* vlSelf);
#endif  // VL_DEBUG
void Vdoomsfx_core___024root___eval_static(Vdoomsfx_core___024root* vlSelf);
void Vdoomsfx_core___024root___eval_initial(Vdoomsfx_core___024root* vlSelf);
void Vdoomsfx_core___024root___eval_settle(Vdoomsfx_core___024root* vlSelf);
void Vdoomsfx_core___024root___eval(Vdoomsfx_core___024root* vlSelf);

void Vdoomsfx_core::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vdoomsfx_core::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vdoomsfx_core___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vdoomsfx_core___024root___eval_static(&(vlSymsp->TOP));
        Vdoomsfx_core___024root___eval_initial(&(vlSymsp->TOP));
        Vdoomsfx_core___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vdoomsfx_core___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vdoomsfx_core::eventsPending() { return false; }

uint64_t Vdoomsfx_core::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vdoomsfx_core::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vdoomsfx_core___024root___eval_final(Vdoomsfx_core___024root* vlSelf);

VL_ATTR_COLD void Vdoomsfx_core::final() {
    Vdoomsfx_core___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vdoomsfx_core::hierName() const { return vlSymsp->name(); }
const char* Vdoomsfx_core::modelName() const { return "Vdoomsfx_core"; }
unsigned Vdoomsfx_core::threads() const { return 1; }
void Vdoomsfx_core::prepareClone() const { contextp()->prepareClone(); }
void Vdoomsfx_core::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vdoomsfx_core::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vdoomsfx_core::trace()' called on model that was Verilated without --trace option");
}
