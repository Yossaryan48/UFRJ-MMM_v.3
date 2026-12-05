# Configurations of the thesis experiment

Each file is a complete LSD configuration for the code of this branch. A file runs one simulation of 500 periods (`SIM_NUM 1`, `MAX_STEP 500`) with the seed stored in the file (`SEED`). The other runs of a series use the same file with another seed.

All scenarios differ from the baseline `N8-B0.lsd` only in the policy parameters (`pol_*`), in `sector_markup_adjustment`, in `sector_passthrough_productivity` and in the seed. The policy starts in period 250 (`pol_begin`); in the baselines `pol_begin = -1`.

| File | Series | Seeds of the series | Scenario |
| --- | --- | --- | --- |
| `N2-B0.lsd` | k3 | 1-20 | baseline, kappa = 2 |
| `N2-L.lsd` | k3 | 1-20 | procurement, leaders (L), kappa = 2 |
| `N2-KAT10.lsd` | k3 | 1-20 | procurement, catalytic (KAT), kappa = 2 |
| `N8-B0.lsd` | k3 | 1-20 | baseline, kappa = 8 |
| `N8-L.lsd` | k3 | 1-20 | procurement, leaders (L) |
| `N8-KAT10.lsd` | k3 | 1-20 | procurement, catalytic (KAT) |
| `N8-SD.lsd` | k6 | 21-60 | subsidy 0.10, capital goods sector, firms below the median (D) |
| `N8-SH.lsd` | k6 | 21-60 | subsidy 0.10, capital goods sector, all firms (H) |
| `N8-SL.lsd` | k6 | 21-60 | subsidy 0.10, capital goods sector, firms above the median (L) |
| `N8-SDA.lsd` | k7 | 21-60 | subsidy 0.35, all sectors, firms below the median (D) |
| `N8-SHA.lsd` | k7 | 21-60 | subsidy 0.35, all sectors, all firms (H), deficit |
| `N8-SLA.lsd` | k7 | 21-60 | subsidy 0.35, all sectors, firms above the median (L) |
| `N8-SHA-D1.lsd` | k8 | 21-60 | as N8-SHA, financed by the indirect tax (D1) |
| `N8-SHA-D2.lsd` | k8 | 21-60 | as N8-SHA, financed by the direct tax (D2) |
| `N8-SHA-CF.lsd` | k8 | 21-60 | as N8-SHA, clawback 1 and dividend freeze 1 |
| `N8-SHA-C.lsd` | k9 | 21-60 | as N8-SHA, clawback 1 |
| `N8-SHA-D2-C.lsd` | k9 | 21-60 | as N8-SHA, direct tax (D2) and clawback 1 |
| `N8-SHA-F05.lsd` | k9 | 21-60 | as N8-SHA, dividend freeze 0.5 |
| `W5-B0.lsd` | k10 | 21-60 | baseline, wage passthrough of productivity 0.5 |
| `W5-L.lsd` | k10 | 21-60 | procurement, leaders (L), passthrough 0.5 |
| `W5-SHA.lsd` | k10 | 21-60 | subsidy 0.35, all sectors, all firms, passthrough 0.5 |
| `W10-B0.lsd` | k10 | 21-60 | baseline, wage passthrough of productivity 1 |
| `W10-L.lsd` | k10 | 21-60 | procurement, leaders (L), passthrough 1 |
| `W10-SHA.lsd` | k10 | 21-60 | subsidy 0.35, all sectors, all firms, passthrough 1 |

Common settings: `sector_markup_adjustment = -8` (kappa = 8) except in the `N2-*` files (kappa = 2); wage passthrough of productivity 0.8 except in the `W5-*` and `W10-*` files; procurement share `pol_proc_share = 0.8`, leaders are the top 25 per cent of firms (`pol_proc_top_share = 0.25`), catalytic exponent 1; procurement acts on the capital goods sector (`pol_target_sector = 2`).

Series k4 (seeds 21-60) repeats `N8-B0`, `N8-L` and `N8-KAT10`. Series k11 (seeds 61-100) repeats `N8-B0`, `N8-L`, `N8-SHA`, `N8-SHA-D2` and `N8-SHA-C`.
