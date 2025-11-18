FPGA Market Data Normalizer

Technologies: SystemVerilog, Quartus, ModelSim/QuestaSim, C++, UART/FIFO feed simulation

The FPGA Market Data Normalizer is a hardware-based low-latency feed handler designed to process structured tick messages similar to those used in modern electronic exchanges. The system ingests a stream of ticks—each containing fields such as symbol ID, bid/ask price, size, side, and timestamp—and converts them into a fixed-point, latency-stable internal representation for downstream strategy logic.

The design is implemented as a 3-stage pipelined hardware architecture:

Tick Parser:
A byte-level state machine extracts tick fields into internal registers using parallelized bit-slicing and field-extraction logic.

Normalizer:
Converts price and size into fixed-point formats, aligns timestamps, and applies symbol indexing. This stage ensures deterministic arithmetic operations, removing variability found in floating-point software implementations.

Output Formatter:
Packages normalized fields into a compact internal frame used by later trading-strategy blocks, and optionally streams the output over UART/FIFO for host analysis.

The pipeline achieves microsecond-class deterministic latency, supported by cycle-accurate data movement and zero-branch, fixed-pipeline depth. A matching C++ reference implementation was developed to validate correctness and measure relative performance. Benchmarks show an 8–12× throughput improvement over the CPU baseline due to parallel field extraction, fixed-point arithmetic, and elimination of software control-flow overhead.

This project provided experience with market microstructure concepts, deterministic data-path design, and the type of low-latency normalization workflows used in high-frequency trading systems, while building practical RTL expertise in pipelining, fixed-point math, and timing-closure-oriented hardware design.