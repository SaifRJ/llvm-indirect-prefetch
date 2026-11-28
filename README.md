# Indirect-Access Prefetching Pass in LLVM

An exploration of whether indirect memory accesses, such as `table[indices[i]]`,
can be sped up by an LLVM pass that automatically inserts software prefetches.
Based on the work of [Ainsworth & Jones (CGO 2017)](https://www.cl.cam.ac.uk/~sa614/papers/Software-Prefetching-CGO2017.pdf).

The goal of this project is to:
- Detect indirect loads (e.g. `table[indices[i]]`) in innermost loops
- Only target loads whose index array is read in a predictable order (verified with LLVM's ScalarEvolution analysis)
- Insert software prefetches into the LLVM IR ahead of each targeted load
- Benchmark whether the pass reduces runtime, using established indirect-access benchmarks alongside control cases where it should have no effect

## Why?

Hardware prefetchers can easily handle sequential memory access, but they generally cannot predict `table[indices[i]]` as the address of each read in memory depends on the value loaded just before it, meaning the CPU must on memory before every iteration. A compiler can see the pattern in the code and fetch ahead, but choosing how far ahead is hard, and may have the opposite effect by negatively affecting runtime if you fetch too far ahead (or not far enough). This project measures how well the technique works on modern hardware and compilers.

## Build & Run

Requires LLVM 22, CMake and Ninja (Linux or WSL2).
~~~
# configure the build
./dev.sh setup

# generate LLVM IR from a test file
./dev.sh ir test/sum.c  

 # build the pass and run it on test/sum.ll
./dev.sh run
~~~

## References

- S. Ainsworth and T. M. Jones. *Software Prefetching for Indirect Memory Accesses.* CGO 2017.
- S. Jamilan et al. *APT-GET: Profile-Guided Timely Software Prefetching.* EuroSys 2022.
- Y. Zhang et al. *RPG2: Robust Profile-Guided Runtime Prefetch Generation.* ASPLOS 2024.