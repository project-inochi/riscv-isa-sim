// See LICENSE for license details.

#ifndef _RISCV_SIMIF_H
#define _RISCV_SIMIF_H

#include <map>
#include "decode.h"
#include "cfg.h"

class processor_t;
class mmu_t;

// this is the interface to the simulator used by the processors and memory
class simif_t
{
public:
  // should return NULL for MMIO addresses
  virtual char* addr_to_mem(reg_t paddr) = 0;
  virtual bool reservable(reg_t paddr) { return addr_to_mem(paddr); }
  // used for MMIO addresses
  virtual bool mmio_fetch(reg_t paddr, size_t len, uint8_t* bytes) { return mmio_load(paddr, len, bytes); }
  virtual bool mmio_mmu(reg_t paddr, size_t len, uint8_t* bytes) { return mmio_load(paddr, len, bytes); }
  virtual bool mmio_load(reg_t paddr, size_t len, uint8_t* bytes) = 0;
  virtual bool mmio_store(reg_t paddr, size_t len, const uint8_t* bytes) = 0;
  virtual bool mmio_mmu_store(reg_t paddr, size_t len, const uint8_t* bytes) {
    return mmio_store(paddr, len, bytes);
  }
  virtual void mmio_mmu_store_fault(reg_t paddr, size_t len, const uint8_t* bytes) {}
  // Optional hooks for integrations that observe the implementation's
  // conditional PTE A/D update.  Returning false preserves Spike's normal
  // implicit-store path.
  virtual bool mmio_mmu_pte_update_probe(reg_t paddr, size_t len,
      const uint8_t* expected, const uint8_t* desired, uint8_t* observed) { return false; }
  virtual bool mmio_mmu_compare_exchange(reg_t paddr, size_t len,
      const uint8_t* expected, const uint8_t* desired,
      bool* updated, bool* error) { return false; }
  virtual bool is_debug_module_access(reg_t, size_t) { return false; }
  // Callback for processors to let the simulation know they were reset.
  virtual void proc_reset(unsigned id) = 0;

  virtual const cfg_t &get_cfg() const = 0;
  virtual const std::map<size_t, processor_t*>& get_harts() const = 0;

  virtual const char* get_symbol(uint64_t paddr) = 0;

  virtual ~simif_t() = default;

  unsigned nprocs() const { return get_cfg().nprocs(); }

  mmu_t* debug_mmu;  // debug port into main memory, for use by debug_module
};

#endif
