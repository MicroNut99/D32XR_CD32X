// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VDOOMSFX_CORE_H_
#define VERILATED_VDOOMSFX_CORE_H_  // guard

#include "verilated.h"

class Vdoomsfx_core__Syms;
class Vdoomsfx_core___024root;

// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) Vdoomsfx_core VL_NOT_FINAL : public VerilatedModel {
  private:
    // Symbol table holding complete model state (owned by this class)
    Vdoomsfx_core__Syms* const vlSymsp;

  public:

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(&clk,0,0);
    VL_IN8(&rst,0,0);
    VL_IN8(&tick,0,0);
    VL_IN8(&ce_lo_n,0,0);
    VL_IN8(&oe_n,0,0);
    VL_OUT8(&area_rd,0,0);
    VL_OUT8(&r_oe,0,0);
    VL_OUT8(&s_oe,0,0);
    VL_IN8(&s_busy,0,0);
    VL_OUT16(&q,15,0);
    VL_IN16(&rom1_do,15,0);
    VL_IN16(&sram_do,15,0);
    VL_OUT16(&snd_l,15,0);
    VL_OUT16(&snd_r,15,0);
    VL_IN(&addr,23,0);
    VL_OUT(&r_addr,22,0);
    VL_OUT(&s_addr,17,0);

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    Vdoomsfx_core___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit Vdoomsfx_core(VerilatedContext* contextp, const char* name = "TOP");
    explicit Vdoomsfx_core(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~Vdoomsfx_core();
  private:
    VL_UNCOPYABLE(Vdoomsfx_core);  ///< Copying not allowed

  public:
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    /// Are there scheduled events to handle?
    bool eventsPending();
    /// Returns time at next time slot. Aborts if !eventsPending()
    uint64_t nextTimeSlot();
    /// Trace signals in the model; called by application code
    void trace(VerilatedVcdC* tfp, int levels, int options = 0);
    /// Retrieve name of this model instance (as passed to constructor).
    const char* name() const;

    // Abstract methods from VerilatedModel
    const char* hierName() const override final;
    const char* modelName() const override final;
    unsigned threads() const override final;
    /// Prepare for cloning the model at the process level (e.g. fork in Linux)
    /// Release necessary resources. Called before cloning.
    void prepareClone() const;
    /// Re-init after cloning the model at the process level (e.g. fork in Linux)
    /// Re-allocate necessary resources. Called after cloning.
    void atClone() const;
};

#endif  // guard
