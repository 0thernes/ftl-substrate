# Cube coverage

Generated from `spec/alife_cube_v3.csv` by `tools/gen_cube.py`. The owner badge is the v3 compatibility label (OK / ADAPT / EXCL / OVER). Substrate support is what this repository actually executes.

A cell is **native** only when the model primitive, the numeric format, and the geometry all have a native implementation. Otherwise it is **adapter** or **roadmap**, matching the weakest axis.

## Axis support

| axis | id | support | note |
| --- | --- | --- | --- |
| model | X0 LIF/AdEx | native | fsa_lif_step |
| model | X1 CfC | adapter | fsa_cfc_step scalar |
| model | X2 sLTC | roadmap | not the Vanhalle & Gielen model |
| model | X3 Mamba/S4 | adapter | fsa_scan_step diagonal recurrence |
| model | X4 Hopfield | adapter | fsa_hopfield_step, small m |
| model | X5 KAN | roadmap | no spline LUT network |
| model | X6 dCaAP | adapter | fsa_dcaap_xor truth table |
| model | X7 Active Inf | roadmap | no predictive-coding stack |
| model | X8 VSA | native | fsa_vsa_bind/bundle/permute |
| model | X9 NCA/Chemoton | adapter | chemoton counters + Wang/Life CA |
| precision | Y0 | native | packed bipolar dot |
| precision | Y1 | native | 5 trits/byte and 19-byte block |
| precision | Y2 | native | 28-byte int4 block |
| precision | Y3 | adapter | 16-level NF4 table |
| precision | Y4 | adapter | E2M1 codec, not a full MX kernel |
| precision | Y5 | native | int8 dot, int64 accumulator |
| precision | Y6 | adapter | E4M3 codec |
| precision | Y7 | adapter | fp16 and bf16 codecs |
| precision | Y8 | native | Q16.16 add/mul; FP32 is host IEEE |
| precision | Y9 | native | per-layer format tag + Philox rounding |
| geometry | Z0 | native | dense vectors |
| geometry | Z1 | adapter | uint16 delay on the block |
| geometry | Z2 | adapter | fsa_watts_strogatz |
| geometry | Z3 | roadmap | no hub-sphere router |
| geometry | Z4 | roadmap | no hyperbolic embedding |
| geometry | Z5 | native | toroidal Life grid |
| geometry | Z6 | adapter | SE(2) quarter-turn pose |
| geometry | Z7 | adapter | fsa_kwta |
| geometry | Z8 | roadmap | no sleep prune |
| geometry | Z9 | roadmap | no nested modules |

## Counts

- cells: 1000
- substrate native: 24
- substrate adapter: 396
- substrate roadmap: 580
- owner badges: [ADAPT] 274, [EXCL] 45, [OK] 661, [OVER] 20

EXCL and OVER are the owner's labels. We do not promote an excluded cell to native.

## Cells

| cell | model | precision | geometry | owner | substrate |
| --- | --- | --- | --- | --- | --- |
| X0Y0Z0 | LIF/AdEx SNN | Binary 1-bit | Metric Vector Sheet | [OK] | native |
| X1Y0Z0 | Closed-Form CfC | Binary 1-bit | Metric Vector Sheet | [OK] | adapter |
| X2Y0Z0 | Spiking sLTC | Binary 1-bit | Metric Vector Sheet | [OK] | roadmap |
| X3Y0Z0 | Mamba / S4 SSM | Binary 1-bit | Metric Vector Sheet | [ADAPT] | adapter |
| X4Y0Z0 | Modern Hopfield | Binary 1-bit | Metric Vector Sheet | [ADAPT] | adapter |
| X5Y0Z0 | KAN Spline-LUT | Binary 1-bit | Metric Vector Sheet | [EXCL] | roadmap |
| X6Y0Z0 | dCaAP 2-Comp | Binary 1-bit | Metric Vector Sheet | [OK] | adapter |
| X7Y0Z0 | Active Inf PC | Binary 1-bit | Metric Vector Sheet | [ADAPT] | roadmap |
| X8Y0Z0 | VSA / HDC Bind | Binary 1-bit | Metric Vector Sheet | [OK] | native |
| X9Y0Z0 | NCA / Chemoton | Binary 1-bit | Metric Vector Sheet | [ADAPT] | adapter |
| X0Y1Z0 | LIF/AdEx SNN | Ternary b1.58 | Metric Vector Sheet | [OK] | native |
| X1Y1Z0 | Closed-Form CfC | Ternary b1.58 | Metric Vector Sheet | [OK] | adapter |
| X2Y1Z0 | Spiking sLTC | Ternary b1.58 | Metric Vector Sheet | [OK] | roadmap |
| X3Y1Z0 | Mamba / S4 SSM | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | adapter |
| X4Y1Z0 | Modern Hopfield | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | adapter |
| X5Y1Z0 | KAN Spline-LUT | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | roadmap |
| X6Y1Z0 | dCaAP 2-Comp | Ternary b1.58 | Metric Vector Sheet | [OK] | adapter |
| X7Y1Z0 | Active Inf PC | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | roadmap |
| X8Y1Z0 | VSA / HDC Bind | Ternary b1.58 | Metric Vector Sheet | [OK] | native |
| X9Y1Z0 | NCA / Chemoton | Ternary b1.58 | Metric Vector Sheet | [ADAPT] | adapter |
| X0Y2Z0 | LIF/AdEx SNN | int4 Group | Metric Vector Sheet | [OK] | native |
| X1Y2Z0 | Closed-Form CfC | int4 Group | Metric Vector Sheet | [OK] | adapter |
| X2Y2Z0 | Spiking sLTC | int4 Group | Metric Vector Sheet | [OK] | roadmap |
| X3Y2Z0 | Mamba / S4 SSM | int4 Group | Metric Vector Sheet | [OK] | adapter |
| X4Y2Z0 | Modern Hopfield | int4 Group | Metric Vector Sheet | [OK] | adapter |
| X5Y2Z0 | KAN Spline-LUT | int4 Group | Metric Vector Sheet | [ADAPT] | roadmap |
| X6Y2Z0 | dCaAP 2-Comp | int4 Group | Metric Vector Sheet | [OK] | adapter |
| X7Y2Z0 | Active Inf PC | int4 Group | Metric Vector Sheet | [OK] | roadmap |
| X8Y2Z0 | VSA / HDC Bind | int4 Group | Metric Vector Sheet | [OK] | native |
| X9Y2Z0 | NCA / Chemoton | int4 Group | Metric Vector Sheet | [OK] | adapter |
| X0Y3Z0 | LIF/AdEx SNN | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X1Y3Z0 | Closed-Form CfC | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X2Y3Z0 | Spiking sLTC | NF4 Quantile | Metric Vector Sheet | [OK] | roadmap |
| X3Y3Z0 | Mamba / S4 SSM | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X4Y3Z0 | Modern Hopfield | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X5Y3Z0 | KAN Spline-LUT | NF4 Quantile | Metric Vector Sheet | [ADAPT] | roadmap |
| X6Y3Z0 | dCaAP 2-Comp | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X7Y3Z0 | Active Inf PC | NF4 Quantile | Metric Vector Sheet | [OK] | roadmap |
| X8Y3Z0 | VSA / HDC Bind | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X9Y3Z0 | NCA / Chemoton | NF4 Quantile | Metric Vector Sheet | [OK] | adapter |
| X0Y4Z0 | LIF/AdEx SNN | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X1Y4Z0 | Closed-Form CfC | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X2Y4Z0 | Spiking sLTC | MXFP4 Shared | Metric Vector Sheet | [OK] | roadmap |
| X3Y4Z0 | Mamba / S4 SSM | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X4Y4Z0 | Modern Hopfield | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X5Y4Z0 | KAN Spline-LUT | MXFP4 Shared | Metric Vector Sheet | [OK] | roadmap |
| X6Y4Z0 | dCaAP 2-Comp | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X7Y4Z0 | Active Inf PC | MXFP4 Shared | Metric Vector Sheet | [OK] | roadmap |
| X8Y4Z0 | VSA / HDC Bind | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X9Y4Z0 | NCA / Chemoton | MXFP4 Shared | Metric Vector Sheet | [OK] | adapter |
| X0Y5Z0 | LIF/AdEx SNN | int8 Symmetric | Metric Vector Sheet | [OK] | native |
| X1Y5Z0 | Closed-Form CfC | int8 Symmetric | Metric Vector Sheet | [OK] | adapter |
| X2Y5Z0 | Spiking sLTC | int8 Symmetric | Metric Vector Sheet | [OK] | roadmap |
| X3Y5Z0 | Mamba / S4 SSM | int8 Symmetric | Metric Vector Sheet | [OK] | adapter |
| X4Y5Z0 | Modern Hopfield | int8 Symmetric | Metric Vector Sheet | [OK] | adapter |
| X5Y5Z0 | KAN Spline-LUT | int8 Symmetric | Metric Vector Sheet | [OK] | roadmap |
| X6Y5Z0 | dCaAP 2-Comp | int8 Symmetric | Metric Vector Sheet | [OK] | adapter |
| X7Y5Z0 | Active Inf PC | int8 Symmetric | Metric Vector Sheet | [OK] | roadmap |
| X8Y5Z0 | VSA / HDC Bind | int8 Symmetric | Metric Vector Sheet | [OK] | native |
| X9Y5Z0 | NCA / Chemoton | int8 Symmetric | Metric Vector Sheet | [OK] | adapter |
| X0Y6Z0 | LIF/AdEx SNN | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X1Y6Z0 | Closed-Form CfC | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X2Y6Z0 | Spiking sLTC | FP8 / MXFP8 | Metric Vector Sheet | [OK] | roadmap |
| X3Y6Z0 | Mamba / S4 SSM | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X4Y6Z0 | Modern Hopfield | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X5Y6Z0 | KAN Spline-LUT | FP8 / MXFP8 | Metric Vector Sheet | [OK] | roadmap |
| X6Y6Z0 | dCaAP 2-Comp | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X7Y6Z0 | Active Inf PC | FP8 / MXFP8 | Metric Vector Sheet | [OK] | roadmap |
| X8Y6Z0 | VSA / HDC Bind | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X9Y6Z0 | NCA / Chemoton | FP8 / MXFP8 | Metric Vector Sheet | [OK] | adapter |
| X0Y7Z0 | LIF/AdEx SNN | FP16 / BF16 | Metric Vector Sheet | [OK] | adapter |
| X1Y7Z0 | Closed-Form CfC | FP16 / BF16 | Metric Vector Sheet | [OK] | adapter |
| X2Y7Z0 | Spiking sLTC | FP16 / BF16 | Metric Vector Sheet | [OK] | roadmap |
| X3Y7Z0 | Mamba / S4 SSM | FP16 / BF16 | Metric Vector Sheet | [OK] | adapter |
| X4Y7Z0 | Modern Hopfield | FP16 / BF16 | Metric Vector Sheet | [OK] | adapter |
| X5Y7Z0 | KAN Spline-LUT | FP16 / BF16 | Metric Vector Sheet | [OK] | roadmap |
| X6Y7Z0 | dCaAP 2-Comp | FP16 / BF16 | Metric Vector Sheet | [OK] | adapter |
| X7Y7Z0 | Active Inf PC | FP16 / BF16 | Metric Vector Sheet | [OK] | roadmap |
| X8Y7Z0 | VSA / HDC Bind | FP16 / BF16 | Metric Vector Sheet | [OVER] | adapter |
| X9Y7Z0 | NCA / Chemoton | FP16 / BF16 | Metric Vector Sheet | [OK] | adapter |
| X0Y8Z0 | LIF/AdEx SNN | FP32 / Q16.16 | Metric Vector Sheet | [OK] | native |
| X1Y8Z0 | Closed-Form CfC | FP32 / Q16.16 | Metric Vector Sheet | [OK] | adapter |
| X2Y8Z0 | Spiking sLTC | FP32 / Q16.16 | Metric Vector Sheet | [OK] | roadmap |
| X3Y8Z0 | Mamba / S4 SSM | FP32 / Q16.16 | Metric Vector Sheet | [OK] | adapter |
| X4Y8Z0 | Modern Hopfield | FP32 / Q16.16 | Metric Vector Sheet | [OK] | adapter |
| X5Y8Z0 | KAN Spline-LUT | FP32 / Q16.16 | Metric Vector Sheet | [OK] | roadmap |
| X6Y8Z0 | dCaAP 2-Comp | FP32 / Q16.16 | Metric Vector Sheet | [OK] | adapter |
| X7Y8Z0 | Active Inf PC | FP32 / Q16.16 | Metric Vector Sheet | [OK] | roadmap |
| X8Y8Z0 | VSA / HDC Bind | FP32 / Q16.16 | Metric Vector Sheet | [OVER] | native |
| X9Y8Z0 | NCA / Chemoton | FP32 / Q16.16 | Metric Vector Sheet | [OK] | adapter |
| X0Y9Z0 | LIF/AdEx SNN | Hetero + StochR | Metric Vector Sheet | [OK] | native |
| X1Y9Z0 | Closed-Form CfC | Hetero + StochR | Metric Vector Sheet | [OK] | adapter |
| X2Y9Z0 | Spiking sLTC | Hetero + StochR | Metric Vector Sheet | [OK] | roadmap |
| X3Y9Z0 | Mamba / S4 SSM | Hetero + StochR | Metric Vector Sheet | [OK] | adapter |
| X4Y9Z0 | Modern Hopfield | Hetero + StochR | Metric Vector Sheet | [OK] | adapter |
| X5Y9Z0 | KAN Spline-LUT | Hetero + StochR | Metric Vector Sheet | [OK] | roadmap |
| X6Y9Z0 | dCaAP 2-Comp | Hetero + StochR | Metric Vector Sheet | [OK] | adapter |
| X7Y9Z0 | Active Inf PC | Hetero + StochR | Metric Vector Sheet | [OK] | roadmap |
| X8Y9Z0 | VSA / HDC Bind | Hetero + StochR | Metric Vector Sheet | [OK] | native |
| X9Y9Z0 | NCA / Chemoton | Hetero + StochR | Metric Vector Sheet | [OK] | adapter |
| X0Y0Z1 | LIF/AdEx SNN | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y0Z1 | Closed-Form CfC | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y0Z1 | Spiking sLTC | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y0Z1 | Mamba / S4 SSM | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | adapter |
| X4Y0Z1 | Modern Hopfield | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | adapter |
| X5Y0Z1 | KAN Spline-LUT | Binary 1-bit | 3D Distance-Delay Wiring | [EXCL] | roadmap |
| X6Y0Z1 | dCaAP 2-Comp | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y0Z1 | Active Inf PC | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | roadmap |
| X8Y0Z1 | VSA / HDC Bind | Binary 1-bit | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y0Z1 | NCA / Chemoton | Binary 1-bit | 3D Distance-Delay Wiring | [ADAPT] | adapter |
| X0Y1Z1 | LIF/AdEx SNN | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y1Z1 | Closed-Form CfC | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y1Z1 | Spiking sLTC | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y1Z1 | Mamba / S4 SSM | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | adapter |
| X4Y1Z1 | Modern Hopfield | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | adapter |
| X5Y1Z1 | KAN Spline-LUT | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | roadmap |
| X6Y1Z1 | dCaAP 2-Comp | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y1Z1 | Active Inf PC | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | roadmap |
| X8Y1Z1 | VSA / HDC Bind | Ternary b1.58 | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y1Z1 | NCA / Chemoton | Ternary b1.58 | 3D Distance-Delay Wiring | [ADAPT] | adapter |
| X0Y2Z1 | LIF/AdEx SNN | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y2Z1 | Closed-Form CfC | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y2Z1 | Spiking sLTC | int4 Group | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y2Z1 | Mamba / S4 SSM | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y2Z1 | Modern Hopfield | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y2Z1 | KAN Spline-LUT | int4 Group | 3D Distance-Delay Wiring | [ADAPT] | roadmap |
| X6Y2Z1 | dCaAP 2-Comp | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y2Z1 | Active Inf PC | int4 Group | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y2Z1 | VSA / HDC Bind | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y2Z1 | NCA / Chemoton | int4 Group | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y3Z1 | LIF/AdEx SNN | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y3Z1 | Closed-Form CfC | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y3Z1 | Spiking sLTC | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y3Z1 | Mamba / S4 SSM | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y3Z1 | Modern Hopfield | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y3Z1 | KAN Spline-LUT | NF4 Quantile | 3D Distance-Delay Wiring | [ADAPT] | roadmap |
| X6Y3Z1 | dCaAP 2-Comp | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y3Z1 | Active Inf PC | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y3Z1 | VSA / HDC Bind | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y3Z1 | NCA / Chemoton | NF4 Quantile | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y4Z1 | LIF/AdEx SNN | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y4Z1 | Closed-Form CfC | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y4Z1 | Spiking sLTC | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y4Z1 | Mamba / S4 SSM | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y4Z1 | Modern Hopfield | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y4Z1 | KAN Spline-LUT | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | roadmap |
| X6Y4Z1 | dCaAP 2-Comp | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y4Z1 | Active Inf PC | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y4Z1 | VSA / HDC Bind | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y4Z1 | NCA / Chemoton | MXFP4 Shared | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y5Z1 | LIF/AdEx SNN | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y5Z1 | Closed-Form CfC | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y5Z1 | Spiking sLTC | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y5Z1 | Mamba / S4 SSM | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y5Z1 | Modern Hopfield | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y5Z1 | KAN Spline-LUT | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | roadmap |
| X6Y5Z1 | dCaAP 2-Comp | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y5Z1 | Active Inf PC | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y5Z1 | VSA / HDC Bind | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y5Z1 | NCA / Chemoton | int8 Symmetric | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y6Z1 | LIF/AdEx SNN | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y6Z1 | Closed-Form CfC | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y6Z1 | Spiking sLTC | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y6Z1 | Mamba / S4 SSM | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y6Z1 | Modern Hopfield | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y6Z1 | KAN Spline-LUT | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X6Y6Z1 | dCaAP 2-Comp | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y6Z1 | Active Inf PC | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y6Z1 | VSA / HDC Bind | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y6Z1 | NCA / Chemoton | FP8 / MXFP8 | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y7Z1 | LIF/AdEx SNN | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y7Z1 | Closed-Form CfC | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y7Z1 | Spiking sLTC | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y7Z1 | Mamba / S4 SSM | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y7Z1 | Modern Hopfield | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y7Z1 | KAN Spline-LUT | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X6Y7Z1 | dCaAP 2-Comp | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y7Z1 | Active Inf PC | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y7Z1 | VSA / HDC Bind | FP16 / BF16 | 3D Distance-Delay Wiring | [OVER] | adapter |
| X9Y7Z1 | NCA / Chemoton | FP16 / BF16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y8Z1 | LIF/AdEx SNN | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y8Z1 | Closed-Form CfC | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y8Z1 | Spiking sLTC | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y8Z1 | Mamba / S4 SSM | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y8Z1 | Modern Hopfield | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y8Z1 | KAN Spline-LUT | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X6Y8Z1 | dCaAP 2-Comp | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y8Z1 | Active Inf PC | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y8Z1 | VSA / HDC Bind | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OVER] | adapter |
| X9Y8Z1 | NCA / Chemoton | FP32 / Q16.16 | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y9Z1 | LIF/AdEx SNN | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X1Y9Z1 | Closed-Form CfC | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X2Y9Z1 | Spiking sLTC | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | roadmap |
| X3Y9Z1 | Mamba / S4 SSM | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X4Y9Z1 | Modern Hopfield | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X5Y9Z1 | KAN Spline-LUT | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | roadmap |
| X6Y9Z1 | dCaAP 2-Comp | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X7Y9Z1 | Active Inf PC | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | roadmap |
| X8Y9Z1 | VSA / HDC Bind | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X9Y9Z1 | NCA / Chemoton | Hetero + StochR | 3D Distance-Delay Wiring | [OK] | adapter |
| X0Y0Z2 | LIF/AdEx SNN | Binary 1-bit | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y0Z2 | Closed-Form CfC | Binary 1-bit | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y0Z2 | Spiking sLTC | Binary 1-bit | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y0Z2 | Mamba / S4 SSM | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | adapter |
| X4Y0Z2 | Modern Hopfield | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | adapter |
| X5Y0Z2 | KAN Spline-LUT | Binary 1-bit | Watts-Strogatz Small-World | [EXCL] | roadmap |
| X6Y0Z2 | dCaAP 2-Comp | Binary 1-bit | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y0Z2 | Active Inf PC | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | roadmap |
| X8Y0Z2 | VSA / HDC Bind | Binary 1-bit | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y0Z2 | NCA / Chemoton | Binary 1-bit | Watts-Strogatz Small-World | [ADAPT] | adapter |
| X0Y1Z2 | LIF/AdEx SNN | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y1Z2 | Closed-Form CfC | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y1Z2 | Spiking sLTC | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y1Z2 | Mamba / S4 SSM | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | adapter |
| X4Y1Z2 | Modern Hopfield | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | adapter |
| X5Y1Z2 | KAN Spline-LUT | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | roadmap |
| X6Y1Z2 | dCaAP 2-Comp | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y1Z2 | Active Inf PC | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | roadmap |
| X8Y1Z2 | VSA / HDC Bind | Ternary b1.58 | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y1Z2 | NCA / Chemoton | Ternary b1.58 | Watts-Strogatz Small-World | [ADAPT] | adapter |
| X0Y2Z2 | LIF/AdEx SNN | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y2Z2 | Closed-Form CfC | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y2Z2 | Spiking sLTC | int4 Group | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y2Z2 | Mamba / S4 SSM | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y2Z2 | Modern Hopfield | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y2Z2 | KAN Spline-LUT | int4 Group | Watts-Strogatz Small-World | [ADAPT] | roadmap |
| X6Y2Z2 | dCaAP 2-Comp | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y2Z2 | Active Inf PC | int4 Group | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y2Z2 | VSA / HDC Bind | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y2Z2 | NCA / Chemoton | int4 Group | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y3Z2 | LIF/AdEx SNN | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y3Z2 | Closed-Form CfC | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y3Z2 | Spiking sLTC | NF4 Quantile | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y3Z2 | Mamba / S4 SSM | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y3Z2 | Modern Hopfield | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y3Z2 | KAN Spline-LUT | NF4 Quantile | Watts-Strogatz Small-World | [ADAPT] | roadmap |
| X6Y3Z2 | dCaAP 2-Comp | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y3Z2 | Active Inf PC | NF4 Quantile | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y3Z2 | VSA / HDC Bind | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y3Z2 | NCA / Chemoton | NF4 Quantile | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y4Z2 | LIF/AdEx SNN | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y4Z2 | Closed-Form CfC | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y4Z2 | Spiking sLTC | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y4Z2 | Mamba / S4 SSM | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y4Z2 | Modern Hopfield | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y4Z2 | KAN Spline-LUT | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | roadmap |
| X6Y4Z2 | dCaAP 2-Comp | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y4Z2 | Active Inf PC | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y4Z2 | VSA / HDC Bind | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y4Z2 | NCA / Chemoton | MXFP4 Shared | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y5Z2 | LIF/AdEx SNN | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y5Z2 | Closed-Form CfC | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y5Z2 | Spiking sLTC | int8 Symmetric | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y5Z2 | Mamba / S4 SSM | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y5Z2 | Modern Hopfield | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y5Z2 | KAN Spline-LUT | int8 Symmetric | Watts-Strogatz Small-World | [OK] | roadmap |
| X6Y5Z2 | dCaAP 2-Comp | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y5Z2 | Active Inf PC | int8 Symmetric | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y5Z2 | VSA / HDC Bind | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y5Z2 | NCA / Chemoton | int8 Symmetric | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y6Z2 | LIF/AdEx SNN | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y6Z2 | Closed-Form CfC | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y6Z2 | Spiking sLTC | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y6Z2 | Mamba / S4 SSM | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y6Z2 | Modern Hopfield | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y6Z2 | KAN Spline-LUT | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | roadmap |
| X6Y6Z2 | dCaAP 2-Comp | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y6Z2 | Active Inf PC | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y6Z2 | VSA / HDC Bind | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y6Z2 | NCA / Chemoton | FP8 / MXFP8 | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y7Z2 | LIF/AdEx SNN | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y7Z2 | Closed-Form CfC | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y7Z2 | Spiking sLTC | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y7Z2 | Mamba / S4 SSM | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y7Z2 | Modern Hopfield | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y7Z2 | KAN Spline-LUT | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | roadmap |
| X6Y7Z2 | dCaAP 2-Comp | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y7Z2 | Active Inf PC | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y7Z2 | VSA / HDC Bind | FP16 / BF16 | Watts-Strogatz Small-World | [OVER] | adapter |
| X9Y7Z2 | NCA / Chemoton | FP16 / BF16 | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y8Z2 | LIF/AdEx SNN | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y8Z2 | Closed-Form CfC | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y8Z2 | Spiking sLTC | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y8Z2 | Mamba / S4 SSM | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y8Z2 | Modern Hopfield | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y8Z2 | KAN Spline-LUT | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | roadmap |
| X6Y8Z2 | dCaAP 2-Comp | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y8Z2 | Active Inf PC | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y8Z2 | VSA / HDC Bind | FP32 / Q16.16 | Watts-Strogatz Small-World | [OVER] | adapter |
| X9Y8Z2 | NCA / Chemoton | FP32 / Q16.16 | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y9Z2 | LIF/AdEx SNN | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X1Y9Z2 | Closed-Form CfC | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X2Y9Z2 | Spiking sLTC | Hetero + StochR | Watts-Strogatz Small-World | [OK] | roadmap |
| X3Y9Z2 | Mamba / S4 SSM | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X4Y9Z2 | Modern Hopfield | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X5Y9Z2 | KAN Spline-LUT | Hetero + StochR | Watts-Strogatz Small-World | [OK] | roadmap |
| X6Y9Z2 | dCaAP 2-Comp | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X7Y9Z2 | Active Inf PC | Hetero + StochR | Watts-Strogatz Small-World | [OK] | roadmap |
| X8Y9Z2 | VSA / HDC Bind | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X9Y9Z2 | NCA / Chemoton | Hetero + StochR | Watts-Strogatz Small-World | [OK] | adapter |
| X0Y0Z3 | LIF/AdEx SNN | Binary 1-bit | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y0Z3 | Closed-Form CfC | Binary 1-bit | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y0Z3 | Spiking sLTC | Binary 1-bit | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y0Z3 | Mamba / S4 SSM | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X4Y0Z3 | Modern Hopfield | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X5Y0Z3 | KAN Spline-LUT | Binary 1-bit | Hub-and-Sphere Modular | [EXCL] | roadmap |
| X6Y0Z3 | dCaAP 2-Comp | Binary 1-bit | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y0Z3 | Active Inf PC | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X8Y0Z3 | VSA / HDC Bind | Binary 1-bit | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y0Z3 | NCA / Chemoton | Binary 1-bit | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X0Y1Z3 | LIF/AdEx SNN | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y1Z3 | Closed-Form CfC | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y1Z3 | Spiking sLTC | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y1Z3 | Mamba / S4 SSM | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X4Y1Z3 | Modern Hopfield | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X5Y1Z3 | KAN Spline-LUT | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X6Y1Z3 | dCaAP 2-Comp | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y1Z3 | Active Inf PC | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X8Y1Z3 | VSA / HDC Bind | Ternary b1.58 | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y1Z3 | NCA / Chemoton | Ternary b1.58 | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X0Y2Z3 | LIF/AdEx SNN | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y2Z3 | Closed-Form CfC | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y2Z3 | Spiking sLTC | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y2Z3 | Mamba / S4 SSM | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y2Z3 | Modern Hopfield | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y2Z3 | KAN Spline-LUT | int4 Group | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X6Y2Z3 | dCaAP 2-Comp | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y2Z3 | Active Inf PC | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y2Z3 | VSA / HDC Bind | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y2Z3 | NCA / Chemoton | int4 Group | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y3Z3 | LIF/AdEx SNN | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y3Z3 | Closed-Form CfC | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y3Z3 | Spiking sLTC | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y3Z3 | Mamba / S4 SSM | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y3Z3 | Modern Hopfield | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y3Z3 | KAN Spline-LUT | NF4 Quantile | Hub-and-Sphere Modular | [ADAPT] | roadmap |
| X6Y3Z3 | dCaAP 2-Comp | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y3Z3 | Active Inf PC | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y3Z3 | VSA / HDC Bind | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y3Z3 | NCA / Chemoton | NF4 Quantile | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y4Z3 | LIF/AdEx SNN | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y4Z3 | Closed-Form CfC | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y4Z3 | Spiking sLTC | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y4Z3 | Mamba / S4 SSM | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y4Z3 | Modern Hopfield | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y4Z3 | KAN Spline-LUT | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X6Y4Z3 | dCaAP 2-Comp | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y4Z3 | Active Inf PC | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y4Z3 | VSA / HDC Bind | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y4Z3 | NCA / Chemoton | MXFP4 Shared | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y5Z3 | LIF/AdEx SNN | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y5Z3 | Closed-Form CfC | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y5Z3 | Spiking sLTC | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y5Z3 | Mamba / S4 SSM | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y5Z3 | Modern Hopfield | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y5Z3 | KAN Spline-LUT | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X6Y5Z3 | dCaAP 2-Comp | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y5Z3 | Active Inf PC | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y5Z3 | VSA / HDC Bind | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y5Z3 | NCA / Chemoton | int8 Symmetric | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y6Z3 | LIF/AdEx SNN | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y6Z3 | Closed-Form CfC | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y6Z3 | Spiking sLTC | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y6Z3 | Mamba / S4 SSM | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y6Z3 | Modern Hopfield | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y6Z3 | KAN Spline-LUT | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X6Y6Z3 | dCaAP 2-Comp | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y6Z3 | Active Inf PC | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y6Z3 | VSA / HDC Bind | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y6Z3 | NCA / Chemoton | FP8 / MXFP8 | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y7Z3 | LIF/AdEx SNN | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y7Z3 | Closed-Form CfC | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y7Z3 | Spiking sLTC | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y7Z3 | Mamba / S4 SSM | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y7Z3 | Modern Hopfield | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y7Z3 | KAN Spline-LUT | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X6Y7Z3 | dCaAP 2-Comp | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y7Z3 | Active Inf PC | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y7Z3 | VSA / HDC Bind | FP16 / BF16 | Hub-and-Sphere Modular | [OVER] | roadmap |
| X9Y7Z3 | NCA / Chemoton | FP16 / BF16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y8Z3 | LIF/AdEx SNN | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y8Z3 | Closed-Form CfC | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y8Z3 | Spiking sLTC | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y8Z3 | Mamba / S4 SSM | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y8Z3 | Modern Hopfield | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y8Z3 | KAN Spline-LUT | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X6Y8Z3 | dCaAP 2-Comp | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y8Z3 | Active Inf PC | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y8Z3 | VSA / HDC Bind | FP32 / Q16.16 | Hub-and-Sphere Modular | [OVER] | roadmap |
| X9Y8Z3 | NCA / Chemoton | FP32 / Q16.16 | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y9Z3 | LIF/AdEx SNN | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X1Y9Z3 | Closed-Form CfC | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X2Y9Z3 | Spiking sLTC | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X3Y9Z3 | Mamba / S4 SSM | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X4Y9Z3 | Modern Hopfield | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X5Y9Z3 | KAN Spline-LUT | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X6Y9Z3 | dCaAP 2-Comp | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X7Y9Z3 | Active Inf PC | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X8Y9Z3 | VSA / HDC Bind | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X9Y9Z3 | NCA / Chemoton | Hetero + StochR | Hub-and-Sphere Modular | [OK] | roadmap |
| X0Y0Z4 | LIF/AdEx SNN | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X1Y0Z4 | Closed-Form CfC | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X2Y0Z4 | Spiking sLTC | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X3Y0Z4 | Mamba / S4 SSM | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X4Y0Z4 | Modern Hopfield | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X5Y0Z4 | KAN Spline-LUT | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X6Y0Z4 | dCaAP 2-Comp | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X7Y0Z4 | Active Inf PC | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X8Y0Z4 | VSA / HDC Bind | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X9Y0Z4 | NCA / Chemoton | Binary 1-bit | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X0Y1Z4 | LIF/AdEx SNN | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X1Y1Z4 | Closed-Form CfC | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X2Y1Z4 | Spiking sLTC | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X3Y1Z4 | Mamba / S4 SSM | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X4Y1Z4 | Modern Hopfield | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X5Y1Z4 | KAN Spline-LUT | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X6Y1Z4 | dCaAP 2-Comp | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X7Y1Z4 | Active Inf PC | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X8Y1Z4 | VSA / HDC Bind | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X9Y1Z4 | NCA / Chemoton | Ternary b1.58 | Hyperbolic Tree Manifold | [EXCL] | roadmap |
| X0Y2Z4 | LIF/AdEx SNN | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X1Y2Z4 | Closed-Form CfC | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X2Y2Z4 | Spiking sLTC | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X3Y2Z4 | Mamba / S4 SSM | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X4Y2Z4 | Modern Hopfield | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X5Y2Z4 | KAN Spline-LUT | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X6Y2Z4 | dCaAP 2-Comp | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X7Y2Z4 | Active Inf PC | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X8Y2Z4 | VSA / HDC Bind | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X9Y2Z4 | NCA / Chemoton | int4 Group | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X0Y3Z4 | LIF/AdEx SNN | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X1Y3Z4 | Closed-Form CfC | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X2Y3Z4 | Spiking sLTC | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X3Y3Z4 | Mamba / S4 SSM | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X4Y3Z4 | Modern Hopfield | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X5Y3Z4 | KAN Spline-LUT | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X6Y3Z4 | dCaAP 2-Comp | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X7Y3Z4 | Active Inf PC | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X8Y3Z4 | VSA / HDC Bind | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X9Y3Z4 | NCA / Chemoton | NF4 Quantile | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X0Y4Z4 | LIF/AdEx SNN | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X1Y4Z4 | Closed-Form CfC | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X2Y4Z4 | Spiking sLTC | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X3Y4Z4 | Mamba / S4 SSM | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X4Y4Z4 | Modern Hopfield | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X5Y4Z4 | KAN Spline-LUT | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X6Y4Z4 | dCaAP 2-Comp | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X7Y4Z4 | Active Inf PC | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X8Y4Z4 | VSA / HDC Bind | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X9Y4Z4 | NCA / Chemoton | MXFP4 Shared | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X0Y5Z4 | LIF/AdEx SNN | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X1Y5Z4 | Closed-Form CfC | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X2Y5Z4 | Spiking sLTC | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X3Y5Z4 | Mamba / S4 SSM | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X4Y5Z4 | Modern Hopfield | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X5Y5Z4 | KAN Spline-LUT | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X6Y5Z4 | dCaAP 2-Comp | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X7Y5Z4 | Active Inf PC | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X8Y5Z4 | VSA / HDC Bind | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X9Y5Z4 | NCA / Chemoton | int8 Symmetric | Hyperbolic Tree Manifold | [ADAPT] | roadmap |
| X0Y6Z4 | LIF/AdEx SNN | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X1Y6Z4 | Closed-Form CfC | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X2Y6Z4 | Spiking sLTC | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X3Y6Z4 | Mamba / S4 SSM | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X4Y6Z4 | Modern Hopfield | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X5Y6Z4 | KAN Spline-LUT | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X6Y6Z4 | dCaAP 2-Comp | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X7Y6Z4 | Active Inf PC | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X8Y6Z4 | VSA / HDC Bind | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X9Y6Z4 | NCA / Chemoton | FP8 / MXFP8 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X0Y7Z4 | LIF/AdEx SNN | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X1Y7Z4 | Closed-Form CfC | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X2Y7Z4 | Spiking sLTC | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X3Y7Z4 | Mamba / S4 SSM | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X4Y7Z4 | Modern Hopfield | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X5Y7Z4 | KAN Spline-LUT | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X6Y7Z4 | dCaAP 2-Comp | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X7Y7Z4 | Active Inf PC | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X8Y7Z4 | VSA / HDC Bind | FP16 / BF16 | Hyperbolic Tree Manifold | [OVER] | roadmap |
| X9Y7Z4 | NCA / Chemoton | FP16 / BF16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X0Y8Z4 | LIF/AdEx SNN | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X1Y8Z4 | Closed-Form CfC | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X2Y8Z4 | Spiking sLTC | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X3Y8Z4 | Mamba / S4 SSM | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X4Y8Z4 | Modern Hopfield | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X5Y8Z4 | KAN Spline-LUT | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X6Y8Z4 | dCaAP 2-Comp | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X7Y8Z4 | Active Inf PC | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X8Y8Z4 | VSA / HDC Bind | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OVER] | roadmap |
| X9Y8Z4 | NCA / Chemoton | FP32 / Q16.16 | Hyperbolic Tree Manifold | [OK] | roadmap |
| X0Y9Z4 | LIF/AdEx SNN | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X1Y9Z4 | Closed-Form CfC | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X2Y9Z4 | Spiking sLTC | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X3Y9Z4 | Mamba / S4 SSM | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X4Y9Z4 | Modern Hopfield | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X5Y9Z4 | KAN Spline-LUT | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X6Y9Z4 | dCaAP 2-Comp | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X7Y9Z4 | Active Inf PC | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X8Y9Z4 | VSA / HDC Bind | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X9Y9Z4 | NCA / Chemoton | Hetero + StochR | Hyperbolic Tree Manifold | [OK] | roadmap |
| X0Y0Z5 | LIF/AdEx SNN | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | native |
| X1Y0Z5 | Closed-Form CfC | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | adapter |
| X2Y0Z5 | Spiking sLTC | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | roadmap |
| X3Y0Z5 | Mamba / S4 SSM | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | adapter |
| X4Y0Z5 | Modern Hopfield | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | adapter |
| X5Y0Z5 | KAN Spline-LUT | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | roadmap |
| X6Y0Z5 | dCaAP 2-Comp | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | adapter |
| X7Y0Z5 | Active Inf PC | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | roadmap |
| X8Y0Z5 | VSA / HDC Bind | Binary 1-bit | Toroidal / Ring Attractor | [OK] | native |
| X9Y0Z5 | NCA / Chemoton | Binary 1-bit | Toroidal / Ring Attractor | [EXCL] | adapter |
| X0Y1Z5 | LIF/AdEx SNN | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | native |
| X1Y1Z5 | Closed-Form CfC | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X2Y1Z5 | Spiking sLTC | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X3Y1Z5 | Mamba / S4 SSM | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X4Y1Z5 | Modern Hopfield | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X5Y1Z5 | KAN Spline-LUT | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X6Y1Z5 | dCaAP 2-Comp | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X7Y1Z5 | Active Inf PC | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X8Y1Z5 | VSA / HDC Bind | Ternary b1.58 | Toroidal / Ring Attractor | [OK] | native |
| X9Y1Z5 | NCA / Chemoton | Ternary b1.58 | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X0Y2Z5 | LIF/AdEx SNN | int4 Group | Toroidal / Ring Attractor | [ADAPT] | native |
| X1Y2Z5 | Closed-Form CfC | int4 Group | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X2Y2Z5 | Spiking sLTC | int4 Group | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X3Y2Z5 | Mamba / S4 SSM | int4 Group | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X4Y2Z5 | Modern Hopfield | int4 Group | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X5Y2Z5 | KAN Spline-LUT | int4 Group | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X6Y2Z5 | dCaAP 2-Comp | int4 Group | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X7Y2Z5 | Active Inf PC | int4 Group | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X8Y2Z5 | VSA / HDC Bind | int4 Group | Toroidal / Ring Attractor | [OK] | native |
| X9Y2Z5 | NCA / Chemoton | int4 Group | Toroidal / Ring Attractor | [ADAPT] | adapter |
| X0Y3Z5 | LIF/AdEx SNN | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X1Y3Z5 | Closed-Form CfC | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y3Z5 | Spiking sLTC | NF4 Quantile | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y3Z5 | Mamba / S4 SSM | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y3Z5 | Modern Hopfield | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y3Z5 | KAN Spline-LUT | NF4 Quantile | Toroidal / Ring Attractor | [ADAPT] | roadmap |
| X6Y3Z5 | dCaAP 2-Comp | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y3Z5 | Active Inf PC | NF4 Quantile | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y3Z5 | VSA / HDC Bind | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X9Y3Z5 | NCA / Chemoton | NF4 Quantile | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y4Z5 | LIF/AdEx SNN | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X1Y4Z5 | Closed-Form CfC | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y4Z5 | Spiking sLTC | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y4Z5 | Mamba / S4 SSM | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y4Z5 | Modern Hopfield | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y4Z5 | KAN Spline-LUT | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | roadmap |
| X6Y4Z5 | dCaAP 2-Comp | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y4Z5 | Active Inf PC | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y4Z5 | VSA / HDC Bind | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X9Y4Z5 | NCA / Chemoton | MXFP4 Shared | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y5Z5 | LIF/AdEx SNN | int8 Symmetric | Toroidal / Ring Attractor | [OK] | native |
| X1Y5Z5 | Closed-Form CfC | int8 Symmetric | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y5Z5 | Spiking sLTC | int8 Symmetric | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y5Z5 | Mamba / S4 SSM | int8 Symmetric | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y5Z5 | Modern Hopfield | int8 Symmetric | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y5Z5 | KAN Spline-LUT | int8 Symmetric | Toroidal / Ring Attractor | [OK] | roadmap |
| X6Y5Z5 | dCaAP 2-Comp | int8 Symmetric | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y5Z5 | Active Inf PC | int8 Symmetric | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y5Z5 | VSA / HDC Bind | int8 Symmetric | Toroidal / Ring Attractor | [OK] | native |
| X9Y5Z5 | NCA / Chemoton | int8 Symmetric | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y6Z5 | LIF/AdEx SNN | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X1Y6Z5 | Closed-Form CfC | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y6Z5 | Spiking sLTC | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y6Z5 | Mamba / S4 SSM | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y6Z5 | Modern Hopfield | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y6Z5 | KAN Spline-LUT | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | roadmap |
| X6Y6Z5 | dCaAP 2-Comp | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y6Z5 | Active Inf PC | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y6Z5 | VSA / HDC Bind | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X9Y6Z5 | NCA / Chemoton | FP8 / MXFP8 | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y7Z5 | LIF/AdEx SNN | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | adapter |
| X1Y7Z5 | Closed-Form CfC | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y7Z5 | Spiking sLTC | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y7Z5 | Mamba / S4 SSM | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y7Z5 | Modern Hopfield | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y7Z5 | KAN Spline-LUT | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | roadmap |
| X6Y7Z5 | dCaAP 2-Comp | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y7Z5 | Active Inf PC | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y7Z5 | VSA / HDC Bind | FP16 / BF16 | Toroidal / Ring Attractor | [OVER] | adapter |
| X9Y7Z5 | NCA / Chemoton | FP16 / BF16 | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y8Z5 | LIF/AdEx SNN | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | native |
| X1Y8Z5 | Closed-Form CfC | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y8Z5 | Spiking sLTC | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y8Z5 | Mamba / S4 SSM | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y8Z5 | Modern Hopfield | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y8Z5 | KAN Spline-LUT | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | roadmap |
| X6Y8Z5 | dCaAP 2-Comp | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y8Z5 | Active Inf PC | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y8Z5 | VSA / HDC Bind | FP32 / Q16.16 | Toroidal / Ring Attractor | [OVER] | native |
| X9Y8Z5 | NCA / Chemoton | FP32 / Q16.16 | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y9Z5 | LIF/AdEx SNN | Hetero + StochR | Toroidal / Ring Attractor | [OK] | native |
| X1Y9Z5 | Closed-Form CfC | Hetero + StochR | Toroidal / Ring Attractor | [OK] | adapter |
| X2Y9Z5 | Spiking sLTC | Hetero + StochR | Toroidal / Ring Attractor | [OK] | roadmap |
| X3Y9Z5 | Mamba / S4 SSM | Hetero + StochR | Toroidal / Ring Attractor | [OK] | adapter |
| X4Y9Z5 | Modern Hopfield | Hetero + StochR | Toroidal / Ring Attractor | [OK] | adapter |
| X5Y9Z5 | KAN Spline-LUT | Hetero + StochR | Toroidal / Ring Attractor | [OK] | roadmap |
| X6Y9Z5 | dCaAP 2-Comp | Hetero + StochR | Toroidal / Ring Attractor | [OK] | adapter |
| X7Y9Z5 | Active Inf PC | Hetero + StochR | Toroidal / Ring Attractor | [OK] | roadmap |
| X8Y9Z5 | VSA / HDC Bind | Hetero + StochR | Toroidal / Ring Attractor | [OK] | native |
| X9Y9Z5 | NCA / Chemoton | Hetero + StochR | Toroidal / Ring Attractor | [OK] | adapter |
| X0Y0Z6 | LIF/AdEx SNN | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | adapter |
| X1Y0Z6 | Closed-Form CfC | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | adapter |
| X2Y0Z6 | Spiking sLTC | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | roadmap |
| X3Y0Z6 | Mamba / S4 SSM | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | adapter |
| X4Y0Z6 | Modern Hopfield | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | adapter |
| X5Y0Z6 | KAN Spline-LUT | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | roadmap |
| X6Y0Z6 | dCaAP 2-Comp | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | adapter |
| X7Y0Z6 | Active Inf PC | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | roadmap |
| X8Y0Z6 | VSA / HDC Bind | Binary 1-bit | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X9Y0Z6 | NCA / Chemoton | Binary 1-bit | SE(2)/SE(3) Steerable | [EXCL] | adapter |
| X0Y1Z6 | LIF/AdEx SNN | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X1Y1Z6 | Closed-Form CfC | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X2Y1Z6 | Spiking sLTC | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X3Y1Z6 | Mamba / S4 SSM | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X4Y1Z6 | Modern Hopfield | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X5Y1Z6 | KAN Spline-LUT | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X6Y1Z6 | dCaAP 2-Comp | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X7Y1Z6 | Active Inf PC | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X8Y1Z6 | VSA / HDC Bind | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X9Y1Z6 | NCA / Chemoton | Ternary b1.58 | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X0Y2Z6 | LIF/AdEx SNN | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X1Y2Z6 | Closed-Form CfC | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X2Y2Z6 | Spiking sLTC | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X3Y2Z6 | Mamba / S4 SSM | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X4Y2Z6 | Modern Hopfield | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X5Y2Z6 | KAN Spline-LUT | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X6Y2Z6 | dCaAP 2-Comp | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X7Y2Z6 | Active Inf PC | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X8Y2Z6 | VSA / HDC Bind | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X9Y2Z6 | NCA / Chemoton | int4 Group | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X0Y3Z6 | LIF/AdEx SNN | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X1Y3Z6 | Closed-Form CfC | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X2Y3Z6 | Spiking sLTC | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X3Y3Z6 | Mamba / S4 SSM | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X4Y3Z6 | Modern Hopfield | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X5Y3Z6 | KAN Spline-LUT | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X6Y3Z6 | dCaAP 2-Comp | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X7Y3Z6 | Active Inf PC | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X8Y3Z6 | VSA / HDC Bind | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X9Y3Z6 | NCA / Chemoton | NF4 Quantile | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X0Y4Z6 | LIF/AdEx SNN | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X1Y4Z6 | Closed-Form CfC | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X2Y4Z6 | Spiking sLTC | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X3Y4Z6 | Mamba / S4 SSM | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X4Y4Z6 | Modern Hopfield | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X5Y4Z6 | KAN Spline-LUT | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X6Y4Z6 | dCaAP 2-Comp | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X7Y4Z6 | Active Inf PC | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | roadmap |
| X8Y4Z6 | VSA / HDC Bind | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X9Y4Z6 | NCA / Chemoton | MXFP4 Shared | SE(2)/SE(3) Steerable | [ADAPT] | adapter |
| X0Y5Z6 | LIF/AdEx SNN | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X1Y5Z6 | Closed-Form CfC | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X2Y5Z6 | Spiking sLTC | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X3Y5Z6 | Mamba / S4 SSM | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X4Y5Z6 | Modern Hopfield | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X5Y5Z6 | KAN Spline-LUT | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X6Y5Z6 | dCaAP 2-Comp | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X7Y5Z6 | Active Inf PC | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X8Y5Z6 | VSA / HDC Bind | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X9Y5Z6 | NCA / Chemoton | int8 Symmetric | SE(2)/SE(3) Steerable | [OK] | adapter |
| X0Y6Z6 | LIF/AdEx SNN | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X1Y6Z6 | Closed-Form CfC | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X2Y6Z6 | Spiking sLTC | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X3Y6Z6 | Mamba / S4 SSM | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X4Y6Z6 | Modern Hopfield | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X5Y6Z6 | KAN Spline-LUT | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X6Y6Z6 | dCaAP 2-Comp | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X7Y6Z6 | Active Inf PC | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X8Y6Z6 | VSA / HDC Bind | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X9Y6Z6 | NCA / Chemoton | FP8 / MXFP8 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X0Y7Z6 | LIF/AdEx SNN | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X1Y7Z6 | Closed-Form CfC | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X2Y7Z6 | Spiking sLTC | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X3Y7Z6 | Mamba / S4 SSM | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X4Y7Z6 | Modern Hopfield | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X5Y7Z6 | KAN Spline-LUT | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X6Y7Z6 | dCaAP 2-Comp | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X7Y7Z6 | Active Inf PC | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X8Y7Z6 | VSA / HDC Bind | FP16 / BF16 | SE(2)/SE(3) Steerable | [OVER] | adapter |
| X9Y7Z6 | NCA / Chemoton | FP16 / BF16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X0Y8Z6 | LIF/AdEx SNN | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X1Y8Z6 | Closed-Form CfC | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X2Y8Z6 | Spiking sLTC | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X3Y8Z6 | Mamba / S4 SSM | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X4Y8Z6 | Modern Hopfield | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X5Y8Z6 | KAN Spline-LUT | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X6Y8Z6 | dCaAP 2-Comp | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X7Y8Z6 | Active Inf PC | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X8Y8Z6 | VSA / HDC Bind | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OVER] | adapter |
| X9Y8Z6 | NCA / Chemoton | FP32 / Q16.16 | SE(2)/SE(3) Steerable | [OK] | adapter |
| X0Y9Z6 | LIF/AdEx SNN | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X1Y9Z6 | Closed-Form CfC | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X2Y9Z6 | Spiking sLTC | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X3Y9Z6 | Mamba / S4 SSM | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X4Y9Z6 | Modern Hopfield | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X5Y9Z6 | KAN Spline-LUT | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X6Y9Z6 | dCaAP 2-Comp | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X7Y9Z6 | Active Inf PC | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | roadmap |
| X8Y9Z6 | VSA / HDC Bind | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X9Y9Z6 | NCA / Chemoton | Hetero + StochR | SE(2)/SE(3) Steerable | [OK] | adapter |
| X0Y0Z7 | LIF/AdEx SNN | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y0Z7 | Closed-Form CfC | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y0Z7 | Spiking sLTC | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y0Z7 | Mamba / S4 SSM | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | adapter |
| X4Y0Z7 | Modern Hopfield | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | adapter |
| X5Y0Z7 | KAN Spline-LUT | Binary 1-bit | k-WTA 2% Sparse SDR | [EXCL] | roadmap |
| X6Y0Z7 | dCaAP 2-Comp | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y0Z7 | Active Inf PC | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | roadmap |
| X8Y0Z7 | VSA / HDC Bind | Binary 1-bit | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y0Z7 | NCA / Chemoton | Binary 1-bit | k-WTA 2% Sparse SDR | [ADAPT] | adapter |
| X0Y1Z7 | LIF/AdEx SNN | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y1Z7 | Closed-Form CfC | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y1Z7 | Spiking sLTC | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y1Z7 | Mamba / S4 SSM | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | adapter |
| X4Y1Z7 | Modern Hopfield | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | adapter |
| X5Y1Z7 | KAN Spline-LUT | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | roadmap |
| X6Y1Z7 | dCaAP 2-Comp | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y1Z7 | Active Inf PC | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | roadmap |
| X8Y1Z7 | VSA / HDC Bind | Ternary b1.58 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y1Z7 | NCA / Chemoton | Ternary b1.58 | k-WTA 2% Sparse SDR | [ADAPT] | adapter |
| X0Y2Z7 | LIF/AdEx SNN | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y2Z7 | Closed-Form CfC | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y2Z7 | Spiking sLTC | int4 Group | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y2Z7 | Mamba / S4 SSM | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y2Z7 | Modern Hopfield | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y2Z7 | KAN Spline-LUT | int4 Group | k-WTA 2% Sparse SDR | [ADAPT] | roadmap |
| X6Y2Z7 | dCaAP 2-Comp | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y2Z7 | Active Inf PC | int4 Group | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y2Z7 | VSA / HDC Bind | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y2Z7 | NCA / Chemoton | int4 Group | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y3Z7 | LIF/AdEx SNN | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y3Z7 | Closed-Form CfC | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y3Z7 | Spiking sLTC | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y3Z7 | Mamba / S4 SSM | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y3Z7 | Modern Hopfield | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y3Z7 | KAN Spline-LUT | NF4 Quantile | k-WTA 2% Sparse SDR | [ADAPT] | roadmap |
| X6Y3Z7 | dCaAP 2-Comp | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y3Z7 | Active Inf PC | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y3Z7 | VSA / HDC Bind | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y3Z7 | NCA / Chemoton | NF4 Quantile | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y4Z7 | LIF/AdEx SNN | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y4Z7 | Closed-Form CfC | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y4Z7 | Spiking sLTC | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y4Z7 | Mamba / S4 SSM | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y4Z7 | Modern Hopfield | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y4Z7 | KAN Spline-LUT | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X6Y4Z7 | dCaAP 2-Comp | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y4Z7 | Active Inf PC | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y4Z7 | VSA / HDC Bind | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y4Z7 | NCA / Chemoton | MXFP4 Shared | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y5Z7 | LIF/AdEx SNN | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y5Z7 | Closed-Form CfC | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y5Z7 | Spiking sLTC | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y5Z7 | Mamba / S4 SSM | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y5Z7 | Modern Hopfield | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y5Z7 | KAN Spline-LUT | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X6Y5Z7 | dCaAP 2-Comp | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y5Z7 | Active Inf PC | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y5Z7 | VSA / HDC Bind | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y5Z7 | NCA / Chemoton | int8 Symmetric | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y6Z7 | LIF/AdEx SNN | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y6Z7 | Closed-Form CfC | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y6Z7 | Spiking sLTC | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y6Z7 | Mamba / S4 SSM | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y6Z7 | Modern Hopfield | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y6Z7 | KAN Spline-LUT | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X6Y6Z7 | dCaAP 2-Comp | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y6Z7 | Active Inf PC | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y6Z7 | VSA / HDC Bind | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y6Z7 | NCA / Chemoton | FP8 / MXFP8 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y7Z7 | LIF/AdEx SNN | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y7Z7 | Closed-Form CfC | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y7Z7 | Spiking sLTC | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y7Z7 | Mamba / S4 SSM | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y7Z7 | Modern Hopfield | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y7Z7 | KAN Spline-LUT | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X6Y7Z7 | dCaAP 2-Comp | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y7Z7 | Active Inf PC | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y7Z7 | VSA / HDC Bind | FP16 / BF16 | k-WTA 2% Sparse SDR | [OVER] | adapter |
| X9Y7Z7 | NCA / Chemoton | FP16 / BF16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y8Z7 | LIF/AdEx SNN | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OVER] | adapter |
| X1Y8Z7 | Closed-Form CfC | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y8Z7 | Spiking sLTC | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OVER] | roadmap |
| X3Y8Z7 | Mamba / S4 SSM | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y8Z7 | Modern Hopfield | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y8Z7 | KAN Spline-LUT | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X6Y8Z7 | dCaAP 2-Comp | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y8Z7 | Active Inf PC | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y8Z7 | VSA / HDC Bind | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OVER] | adapter |
| X9Y8Z7 | NCA / Chemoton | FP32 / Q16.16 | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y9Z7 | LIF/AdEx SNN | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X1Y9Z7 | Closed-Form CfC | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X2Y9Z7 | Spiking sLTC | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X3Y9Z7 | Mamba / S4 SSM | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X4Y9Z7 | Modern Hopfield | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X5Y9Z7 | KAN Spline-LUT | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X6Y9Z7 | dCaAP 2-Comp | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X7Y9Z7 | Active Inf PC | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | roadmap |
| X8Y9Z7 | VSA / HDC Bind | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X9Y9Z7 | NCA / Chemoton | Hetero + StochR | k-WTA 2% Sparse SDR | [OK] | adapter |
| X0Y0Z8 | LIF/AdEx SNN | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X1Y0Z8 | Closed-Form CfC | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X2Y0Z8 | Spiking sLTC | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X3Y0Z8 | Mamba / S4 SSM | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X4Y0Z8 | Modern Hopfield | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X5Y0Z8 | KAN Spline-LUT | Binary 1-bit | Sleep-Pruned Dynamic Graph | [EXCL] | roadmap |
| X6Y0Z8 | dCaAP 2-Comp | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X7Y0Z8 | Active Inf PC | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X8Y0Z8 | VSA / HDC Bind | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X9Y0Z8 | NCA / Chemoton | Binary 1-bit | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X0Y1Z8 | LIF/AdEx SNN | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X1Y1Z8 | Closed-Form CfC | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X2Y1Z8 | Spiking sLTC | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X3Y1Z8 | Mamba / S4 SSM | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X4Y1Z8 | Modern Hopfield | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X5Y1Z8 | KAN Spline-LUT | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X6Y1Z8 | dCaAP 2-Comp | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X7Y1Z8 | Active Inf PC | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X8Y1Z8 | VSA / HDC Bind | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X9Y1Z8 | NCA / Chemoton | Ternary b1.58 | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X0Y2Z8 | LIF/AdEx SNN | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X1Y2Z8 | Closed-Form CfC | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X2Y2Z8 | Spiking sLTC | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X3Y2Z8 | Mamba / S4 SSM | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X4Y2Z8 | Modern Hopfield | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X5Y2Z8 | KAN Spline-LUT | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X6Y2Z8 | dCaAP 2-Comp | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X7Y2Z8 | Active Inf PC | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X8Y2Z8 | VSA / HDC Bind | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X9Y2Z8 | NCA / Chemoton | int4 Group | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X0Y3Z8 | LIF/AdEx SNN | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y3Z8 | Closed-Form CfC | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y3Z8 | Spiking sLTC | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y3Z8 | Mamba / S4 SSM | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y3Z8 | Modern Hopfield | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y3Z8 | KAN Spline-LUT | NF4 Quantile | Sleep-Pruned Dynamic Graph | [ADAPT] | roadmap |
| X6Y3Z8 | dCaAP 2-Comp | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y3Z8 | Active Inf PC | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y3Z8 | VSA / HDC Bind | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X9Y3Z8 | NCA / Chemoton | NF4 Quantile | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y4Z8 | LIF/AdEx SNN | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y4Z8 | Closed-Form CfC | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y4Z8 | Spiking sLTC | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y4Z8 | Mamba / S4 SSM | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y4Z8 | Modern Hopfield | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y4Z8 | KAN Spline-LUT | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X6Y4Z8 | dCaAP 2-Comp | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y4Z8 | Active Inf PC | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y4Z8 | VSA / HDC Bind | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X9Y4Z8 | NCA / Chemoton | MXFP4 Shared | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y5Z8 | LIF/AdEx SNN | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y5Z8 | Closed-Form CfC | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y5Z8 | Spiking sLTC | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y5Z8 | Mamba / S4 SSM | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y5Z8 | Modern Hopfield | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y5Z8 | KAN Spline-LUT | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X6Y5Z8 | dCaAP 2-Comp | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y5Z8 | Active Inf PC | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y5Z8 | VSA / HDC Bind | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X9Y5Z8 | NCA / Chemoton | int8 Symmetric | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y6Z8 | LIF/AdEx SNN | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y6Z8 | Closed-Form CfC | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y6Z8 | Spiking sLTC | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y6Z8 | Mamba / S4 SSM | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y6Z8 | Modern Hopfield | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y6Z8 | KAN Spline-LUT | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X6Y6Z8 | dCaAP 2-Comp | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y6Z8 | Active Inf PC | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y6Z8 | VSA / HDC Bind | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X9Y6Z8 | NCA / Chemoton | FP8 / MXFP8 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y7Z8 | LIF/AdEx SNN | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y7Z8 | Closed-Form CfC | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y7Z8 | Spiking sLTC | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y7Z8 | Mamba / S4 SSM | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y7Z8 | Modern Hopfield | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y7Z8 | KAN Spline-LUT | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X6Y7Z8 | dCaAP 2-Comp | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y7Z8 | Active Inf PC | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y7Z8 | VSA / HDC Bind | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OVER] | roadmap |
| X9Y7Z8 | NCA / Chemoton | FP16 / BF16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y8Z8 | LIF/AdEx SNN | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y8Z8 | Closed-Form CfC | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y8Z8 | Spiking sLTC | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y8Z8 | Mamba / S4 SSM | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y8Z8 | Modern Hopfield | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y8Z8 | KAN Spline-LUT | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X6Y8Z8 | dCaAP 2-Comp | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y8Z8 | Active Inf PC | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y8Z8 | VSA / HDC Bind | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OVER] | roadmap |
| X9Y8Z8 | NCA / Chemoton | FP32 / Q16.16 | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y9Z8 | LIF/AdEx SNN | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X1Y9Z8 | Closed-Form CfC | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X2Y9Z8 | Spiking sLTC | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X3Y9Z8 | Mamba / S4 SSM | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X4Y9Z8 | Modern Hopfield | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X5Y9Z8 | KAN Spline-LUT | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X6Y9Z8 | dCaAP 2-Comp | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X7Y9Z8 | Active Inf PC | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X8Y9Z8 | VSA / HDC Bind | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X9Y9Z8 | NCA / Chemoton | Hetero + StochR | Sleep-Pruned Dynamic Graph | [OK] | roadmap |
| X0Y0Z9 | LIF/AdEx SNN | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y0Z9 | Closed-Form CfC | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y0Z9 | Spiking sLTC | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y0Z9 | Mamba / S4 SSM | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y0Z9 | Modern Hopfield | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y0Z9 | KAN Spline-LUT | Binary 1-bit | Nested Brains-in-Brains | [EXCL] | roadmap |
| X6Y0Z9 | dCaAP 2-Comp | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y0Z9 | Active Inf PC | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y0Z9 | VSA / HDC Bind | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y0Z9 | NCA / Chemoton | Binary 1-bit | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y1Z9 | LIF/AdEx SNN | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y1Z9 | Closed-Form CfC | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y1Z9 | Spiking sLTC | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y1Z9 | Mamba / S4 SSM | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y1Z9 | Modern Hopfield | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y1Z9 | KAN Spline-LUT | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y1Z9 | dCaAP 2-Comp | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y1Z9 | Active Inf PC | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y1Z9 | VSA / HDC Bind | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y1Z9 | NCA / Chemoton | Ternary b1.58 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y2Z9 | LIF/AdEx SNN | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y2Z9 | Closed-Form CfC | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y2Z9 | Spiking sLTC | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y2Z9 | Mamba / S4 SSM | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y2Z9 | Modern Hopfield | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y2Z9 | KAN Spline-LUT | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y2Z9 | dCaAP 2-Comp | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y2Z9 | Active Inf PC | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y2Z9 | VSA / HDC Bind | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y2Z9 | NCA / Chemoton | int4 Group | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y3Z9 | LIF/AdEx SNN | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y3Z9 | Closed-Form CfC | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y3Z9 | Spiking sLTC | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y3Z9 | Mamba / S4 SSM | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y3Z9 | Modern Hopfield | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y3Z9 | KAN Spline-LUT | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y3Z9 | dCaAP 2-Comp | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y3Z9 | Active Inf PC | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y3Z9 | VSA / HDC Bind | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y3Z9 | NCA / Chemoton | NF4 Quantile | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y4Z9 | LIF/AdEx SNN | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y4Z9 | Closed-Form CfC | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y4Z9 | Spiking sLTC | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y4Z9 | Mamba / S4 SSM | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y4Z9 | Modern Hopfield | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y4Z9 | KAN Spline-LUT | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y4Z9 | dCaAP 2-Comp | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y4Z9 | Active Inf PC | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y4Z9 | VSA / HDC Bind | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y4Z9 | NCA / Chemoton | MXFP4 Shared | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y5Z9 | LIF/AdEx SNN | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y5Z9 | Closed-Form CfC | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y5Z9 | Spiking sLTC | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y5Z9 | Mamba / S4 SSM | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y5Z9 | Modern Hopfield | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y5Z9 | KAN Spline-LUT | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y5Z9 | dCaAP 2-Comp | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y5Z9 | Active Inf PC | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y5Z9 | VSA / HDC Bind | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y5Z9 | NCA / Chemoton | int8 Symmetric | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y6Z9 | LIF/AdEx SNN | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y6Z9 | Closed-Form CfC | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y6Z9 | Spiking sLTC | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y6Z9 | Mamba / S4 SSM | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y6Z9 | Modern Hopfield | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y6Z9 | KAN Spline-LUT | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y6Z9 | dCaAP 2-Comp | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y6Z9 | Active Inf PC | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y6Z9 | VSA / HDC Bind | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y6Z9 | NCA / Chemoton | FP8 / MXFP8 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y7Z9 | LIF/AdEx SNN | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y7Z9 | Closed-Form CfC | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y7Z9 | Spiking sLTC | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y7Z9 | Mamba / S4 SSM | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y7Z9 | Modern Hopfield | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y7Z9 | KAN Spline-LUT | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y7Z9 | dCaAP 2-Comp | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y7Z9 | Active Inf PC | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y7Z9 | VSA / HDC Bind | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y7Z9 | NCA / Chemoton | FP16 / BF16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y8Z9 | LIF/AdEx SNN | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X1Y8Z9 | Closed-Form CfC | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X2Y8Z9 | Spiking sLTC | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X3Y8Z9 | Mamba / S4 SSM | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X4Y8Z9 | Modern Hopfield | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X5Y8Z9 | KAN Spline-LUT | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X6Y8Z9 | dCaAP 2-Comp | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X7Y8Z9 | Active Inf PC | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X8Y8Z9 | VSA / HDC Bind | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X9Y8Z9 | NCA / Chemoton | FP32 / Q16.16 | Nested Brains-in-Brains | [ADAPT] | roadmap |
| X0Y9Z9 | LIF/AdEx SNN | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X1Y9Z9 | Closed-Form CfC | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X2Y9Z9 | Spiking sLTC | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X3Y9Z9 | Mamba / S4 SSM | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X4Y9Z9 | Modern Hopfield | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X5Y9Z9 | KAN Spline-LUT | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X6Y9Z9 | dCaAP 2-Comp | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X7Y9Z9 | Active Inf PC | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X8Y9Z9 | VSA / HDC Bind | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
| X9Y9Z9 | NCA / Chemoton | Hetero + StochR | Nested Brains-in-Brains | [OK] | roadmap |
