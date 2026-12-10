[![Residue_4U CI](https://github.com/holodratic/Residue_4U/actions/workflows/verify-rns.yml/badge.svg)](https://github.com/holodratic/Residue_4U/actions/workflows/verify-rns.yml)

# Residue_4U

Minimal **0-FP, 0-divq, 0-malloc** Small-Moduli Residue Number System (RNS) C++17 library (`{3, 5, 7, 11}`, dynamic range `M = 1155`) for carry-free fixed-point and DSP arithmetic, paired with bare-`Init` **Lean 4.14.0** CRT basis proofs.

## Contents
- `src/small_moduli_rns.cpp` — Zero-division encode, add, multiply, and CRT decode (`rns4_encode`, `rns4_add`, `rns4_mul`, `rns4_decode`).
- `proofs/lean4/SmallModuliRNS.lean` — Kernel-verified orthogonality and modular homomorphism proofs.

## Quickstart & Local Verification
```bash
g++ -O3 -std=c++17 -mno-sse -mno-avx -shared -fPIC src/small_moduli_rns.cpp -o /tmp/residue_4u.so
objdump -d /tmp/residue_4u.so | grep -E '\b(div|idiv|divq|idivq|divl|idivl|xmm|ymm|zmm)\b'
lean proofs/lean4/SmallModuliRNS.lean
```

## License
MIT License — Copyright (c) 2026 Holodratic ([holodratic.com](https://holodratic.com)).
