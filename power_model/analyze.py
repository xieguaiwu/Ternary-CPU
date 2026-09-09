# TritonSim Power Model
# Analytical energy estimation for binary vs ternary CPU
# Based on gate-level switching activity and interconnect modeling

import json
import math
from dataclasses import dataclass, field
from typing import Dict, List, Tuple, Optional

@dataclass
class GateParams:
    """Gate-level parameters for a functional unit"""
    name: str
    binary_gate_count: int      # Baseline binary gate count
    alpha: float = 1.5          # Ternary gate count ratio (ternary/binary)
    beta: float = 1.3           # Ternary energy ratio (ternary/binary)
    switching_activity: float = 0.15  # Average switching activity factor

@dataclass
class SimStats:
    """Simulation statistics input for power model"""
    cycles: int = 0
    instructions: int = 0
    alu_ops: int = 0
    mem_ops: int = 0
    loads: int = 0
    stores: int = 0
    cache_misses_l1i: int = 0
    cache_misses_l1d: int = 0
    cache_accesses_l1i: int = 0
    cache_accesses_l1d: int = 0
    branch_ops: int = 0
    branch_mispredicts: int = 0

@dataclass
class ArchParams:
    """Processor architecture parameters"""
    name: str = "RV32I"
    data_width: int = 32        # bits or trits
    is_ternary: bool = False
    clock_freq_ghz: float = 1.0
    voltage: float = 0.9        # V
    wire_cap_pf_per_mm: float = 0.2  # pF/mm interconnect capacitance
    wire_length_mm: float = 5.0      # Average wire length
    process_node_nm: int = 32

    # Cache parameters
    l1_size_bytes: int = 32768
    l2_size_bytes: int = 262144
    cache_line_bytes: int = 64

class PowerModel:
    """Analytical power model for TritonSim"""

    # Default gate parameters for different functional units
    DEFAULT_GATES: Dict[str, GateParams] = {
        'alu_add':    GateParams('ALU (adder)',      928, 1.6, 1.4),
        'alu_mul':    GateParams('ALU (multiplier)', 8000, 1.3, 1.2),
        'decoder':    GateParams('Decoder',          500,  2.0, 1.5),
        'regfile':    GateParams('Register File',    2048, 1.8, 1.5),
        'forwarding': GateParams('Forwarding Logic', 300,  1.5, 1.3),
        'bpredictor': GateParams('Branch Predictor', 1000, 1.0, 1.0),
    }

    def __init__(self, arch: ArchParams, gates: Dict[str, GateParams] = None):
        self.arch = arch
        self.gates = gates or self.DEFAULT_GATES.copy()
        self._adjust_for_ternary()

    def _adjust_for_ternary(self):
        """Scale gate parameters for ternary mode"""
        if not self.arch.is_ternary:
            return
        for name, gate in self.gates.items():
            # In ternary mode, gate count and energy scale by alpha/beta
            # But interconnect savings from fewer signal lines
            gate.alpha = max(1.0, gate.alpha)
            gate.beta = max(1.0, gate.beta)

    def compute_power(self, stats: SimStats) -> Dict[str, float]:
        """Compute power breakdown for given simulation statistics"""
        result = {}

        # Per-unit active power: P = α * β * switching * gate_count * per_gate_energy
        per_gate_energy = 0.5 * self.arch.voltage ** 2  # Simplified: 0.5*C*V^2*f

        result['alu'] = self._unit_power('alu_add', stats.alu_ops, stats.cycles, per_gate_energy)
        result['decoder'] = self._unit_power('decoder', stats.instructions, stats.cycles, per_gate_energy)
        result['regfile'] = self._unit_power('regfile', stats.instructions, stats.cycles, per_gate_energy)
        result['forwarding'] = self._unit_power('forwarding', stats.instructions, stats.cycles, per_gate_energy)

        # Branch predictor power
        result['bpredictor'] = self._unit_power('bpredictor', stats.branch_ops, stats.cycles, per_gate_energy)

        # Interconnect power
        result['interconnect'] = self._interconnect_power(stats)

        # Clock tree power (~15-30% of total)
        clock_power = sum(result.values()) * 0.20
        result['clock_tree'] = clock_power

        # Leakage power (simplified: proportional to gate count)
        leakage = self._leakage_power()
        result['leakage'] = leakage

        result['total'] = sum(result.values())
        return result

    def _unit_power(self, gate_name: str, ops: int, cycles: int, per_gate_energy: float) -> float:
        """Compute dynamic power for a functional unit"""
        gate = self.gates.get(gate_name)
        if not gate or cycles == 0:
            return 0.0

        eff_gates = gate.binary_gate_count
        if self.arch.is_ternary:
            eff_gates *= gate.alpha

        activity = gate.switching_activity
        op_rate = ops / cycles  # operations per cycle

        # Dynamic power: 0.5 * C * V^2 * f * activity * op_rate
        # C proportional to effective gate count
        power = (eff_gates * per_gate_energy * self.arch.clock_freq_ghz * 1e9 *
                 activity * op_rate * gate.beta)
        return power

    def _interconnect_power(self, stats: SimStats) -> float:
        """Compute interconnect power based on data width and switching"""
        width = self.arch.data_width

        # Wire count depends on encoding:
        # Binary: 1 wire/bit
        # Ternary (dual-rail): 2 wires/trit
        # Ternary (single-rail): 1 wire/trit
        if self.arch.is_ternary:
            wire_count = width * 2  # dual-rail (conservative)
            # wire_count = width * 1  # single-rail (optimistic — uncomment if applicable)
        else:
            wire_count = width

        # Wire capacitance
        c_wire_pf = wire_count * self.arch.wire_cap_pf_per_mm * self.arch.wire_length_mm

        # Activity factor: fraction of wires switching per cycle
        # Typically 0.1-0.3 for data buses
        activity = 0.15

        # Interconnect power = 0.5 * C_wire * V^2 * f * activity
        power = (0.5 * c_wire_pf * 1e-12 * self.arch.voltage ** 2 *
                 self.arch.clock_freq_ghz * 1e9 * activity)
        return power

    def _leakage_power(self) -> float:
        """Simplified leakage power estimation"""
        total_gates = sum(g.binary_gate_count for g in self.gates.values())
        if self.arch.is_ternary:
            total_gates *= 1.5  # Ternary gates have more leakage

        # Approximate: 10 pW/gate at 32nm
        leakage_per_gate = 10e-12
        return total_gates * leakage_per_gate * self.arch.voltage

    def compute_epr(self, binary_power: Dict[str, float], ternary_power: Dict[str, float]) -> float:
        """Energy Perf Ratio: binary_total / ternary_total (>1 means ternary more efficient)"""
        bin_total = binary_power.get('total', 1.0)
        tern_total = ternary_power.get('total', 1.0)
        if tern_total == 0:
            return float('inf')
        return bin_total / tern_total

    def sensitivity_scan(self, stats: SimStats, alpha_range: List[float] = None,
                         beta_range: List[float] = None) -> Dict[Tuple[float, float], float]:
        """Scan alpha/beta sensitivity and return EPR surface"""
        if alpha_range is None:
            alpha_range = [round(1.0 + i * 0.25, 2) for i in range(9)]  # 1.0-3.0
        if beta_range is None:
            beta_range = [round(1.0 + i * 0.25, 2) for i in range(9)]

        # Save original
        orig_alpha = {}
        orig_beta = {}
        for name, gate in self.gates.items():
            orig_alpha[name] = gate.alpha
            orig_beta[name] = gate.beta

        results = {}
        for alpha in alpha_range:
            for beta in beta_range:
                for name in self.gates:
                    self.gates[name].alpha = alpha
                    self.gates[name].beta = beta
                p = self.compute_power(stats)
                results[(alpha, beta)] = p['total']

        # Restore
        for name in self.gates:
            self.gates[name].alpha = orig_alpha[name]
            self.gates[name].beta = orig_beta[name]

        return results

    @staticmethod
    def format_power(power_dict: Dict[str, float]) -> str:
        """Format power output for display"""
        lines = ["Power Breakdown:"]
        for key in ['alu', 'decoder', 'regfile', 'forwarding', 'bpredictor',
                     'interconnect', 'clock_tree', 'leakage', 'total']:
            if key in power_dict:
                val = power_dict[key]
                if key == 'total':
                    lines.append(f"  {key:20s}: {val*1e3:8.2f} mW")
                else:
                    lines.append(f"  {key:20s}: {val*1e3:8.2f} mW  ({val/power_dict.get('total',1)*100:5.1f}%)")
        return "\n".join(lines)


# Example usage
if __name__ == "__main__":
    # Binary configuration
    arch_bin = ArchParams(name="RV32I", data_width=32, is_ternary=False)
    power_bin = PowerModel(arch_bin)

    # Ternary configuration (T20M)
    arch_ter = ArchParams(name="T20M", data_width=20, is_ternary=True)
    power_ter = PowerModel(arch_ter)

    # Sample statistics from a benchmark run
    stats = SimStats(
        cycles=1000000,
        instructions=950000,
        alu_ops=400000,
        mem_ops=200000,
        loads=120000,
        stores=80000,
        cache_misses_l1i=5000,
        cache_misses_l1d=15000,
        cache_accesses_l1i=950000,
        cache_accesses_l1d=350000,
        branch_ops=100000,
        branch_mispredicts=5000
    )

    p_bin = power_bin.compute_power(stats)
    p_ter = power_ter.compute_power(stats)
    epr = power_ter.compute_epr(p_bin, p_ter)

    print("=== Binary (RV32I) ===")
    print(PowerModel.format_power(p_bin))
    print("\n=== Ternary (T20M) ===")
    print(PowerModel.format_power(p_ter))
    print(f"\nEPR (binary / ternary) = {epr:.4f}")
    print("  > 1.0 means ternary is more energy-efficient")
    print("  < 1.0 means binary is more energy-efficient")
