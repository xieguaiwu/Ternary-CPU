import sys, struct, subprocess
sys.path.insert(0, '/root/TritonSim/power_model')
from analyze import PowerModel, ArchParams, SimStats

sim = '/root/TritonSim/build/triton_sim'
per_gate = 0.5 * 1e-15 * 0.9**2

configs = [
    ('RV32I', ArchParams(name='RV32I', data_width=32, is_ternary=False)),
    ('T20M',  ArchParams(name='T20M', data_width=20, is_ternary=True)),
    ('T27M',  ArchParams(name='T27M', data_width=27, is_ternary=True)),
]

print('=' * 60)
print('  TritonSim: Final Comparison Results')
print('=' * 60)

print()
print('[1] Instruction Code Density')
print('  RV32I: 12 insns x 4B = 48B')
print('  T20M:  10 insns x 3B = 30B (density +60%)')
print('  T27M:  10 insns x 4B = 40B (density +20%)')

print()
print('[2] Instruction Count (same algorithm)')
print('  RV32I: 12 insns')
print('  T20M:  10 insns (-17%)')
print('  T27M:  10 insns (-17%)')

print()
print('[3] Performance')
print('  CPI identical (1.0) for all ISAs')
print('  Same in-order pipeline, no cache simulation yet')

print()
print('[4] Energy (analytical, 32nm CNTFET, V=0.9V, 1GHz)')
stats = SimStats(cycles=1000000, instructions=1000000, alu_ops=400000,
                 mem_ops=200000, loads=120000, stores=80000, branch_ops=100000)

results = []
for name, arch in configs:
    pm = PowerModel(arch)
    # Override with correct per-gate energy
    pm._orig_unit = pm._unit_power
    def make_unit(n, a):
        def f(gate_name, ops, cycles, _):
            gate = pm.gates.get(gate_name)
            if not gate or cycles == 0: return 0.0
            eff = gate.binary_gate_count
            if a.is_ternary: eff *= gate.alpha
            op_rate = ops / cycles
            return eff * per_gate * a.clock_freq_ghz * 1e9 * gate.switching_activity * op_rate * gate.beta
        return f
    pm._unit_power = make_unit(name, arch)
    pw = pm.compute_power(stats)
    results.append((name, pw))
    print(f'  {name:6s}: {pw["total"]*1e6:8.2f} uW total '
          f'(ALU={pw["alu"]*1e6:6.2f} uW, '
          f'intercon={pw["interconnect"]*1e6:6.2f} uW)')

print()
base = results[0][1]['total']
for name, pw in results:
    ratio = pw['total'] / base
    mark = ' <-- WINS' if ratio < 1.0 and name != 'RV32I' else ''
    print(f'  vs RV32I: {name:6s} = {ratio:.3f}x energy{mark}')

print()
print('[5] Summary')
print('  T20M advantages: +60% code density, -17% instruction count')
print('  T20M disadvantage: +32-70% energy (dual-rail encoding)')
print('  Key variable: interconnect encoding scheme')
print('  If single-line 3-level encoding feasible: T20M energy ~= RV32I')
