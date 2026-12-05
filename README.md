# MMM_v.3.6
Multisectoral Micro-Macro Model Version 3.6 (Finance Augmented)

## THESIS BRANCH: INDUSTRIAL POLICY EXTENSION

This branch (`thesis-industrial-policy`) is a fork of the original model by Matheus Trotta Vianna. It adds industrial policy instruments and a Kaleckian markup rule for a master's thesis on industrial policy, market concentration, markups and the wage share. The original model description follows below, unchanged.

All policy parameters belong to the GOVERNMENT object. With `pol_begin = -1` every policy variable is zero or equal to its baseline counterpart.

### What was added
* Capital subsidy (`fun_policy.h`): rate times desired investment expenses, eligibility rule with a frozen median market share, additional part, clawback of the non additional part
* Dividend freeze for subsidy beneficiaries (firm level profit distribution rate)
* Financing of the subsidy: deficit, indirect tax, or direct tax on the class with the highest profit share
* Public procurement: reallocation of existing government demand among the firms of a sector (leaders, quality over price, catalytic)
* Kaleckian markup rule (`fun_firm_price.h`): the desired markup follows the firm's share in sector orders; the original rule is kept and is the default
* Outcome variables: CR4, top decile profit share, sales weighted markup, Lerner index, near-exit share, subsidy HHI

### Changes to the original code
* Stability guards: missing bank of a firm, switch values outside the documented range, divisions by zero
* Logic fixes: `else if` in `Government_Surplus_Rate_Target`, `&&` in `Sector_Entry_Condition`, `fabs` instead of `abs`
* Bug fix: capital goods firms plan production on their own orders (`Firm_Effective_Orders_Capital_Goods` returned the market share of the first firm of the sector for every firm). Results are therefore not comparable with the original code.

### Policy parameters
| Parameter | Meaning |
| --- | --- |
| `pol_begin` | first period of the policy; -1 = off |
| `pol_target_sector` | 0 = all sectors, 1 = consumption goods, 2 = capital goods, 3 = intermediate goods |
| `pol_subsidy_rate` | subsidy as a share of desired investment expenses |
| `pol_subsidy_rule` | 0 = all firms (H), 1 = market share above the sector median (L), 2 = below the median (D) |
| `pol_clawback_rate` | share of the non additional part of the subsidy recovered by the government |
| `pol_freeze_share` | share of the profit distribution rate that is frozen for beneficiaries |
| `pol_financing` | 0 = deficit (D0), 1 = indirect tax (D1), 2 = direct tax on the class with the highest profit share (D2) |
| `pol_proc_rule` | 0 = off, 1 = leaders (L), 2 = quality over price (QP), 3 = catalytic (KAT) |
| `pol_proc_share` | share of government demand for the sector allocated by the procurement rule |
| `pol_proc_top_share` | share of firms flagged as leaders in period `pol_begin - 1` |
| `pol_proc_kat_exponent`, `pol_proc_kat_floor` | exponent and market share floor of the catalytic rule |

The Kaleckian markup rule is switched on by a negative `sector_markup_adjustment`; the reaction parameter is kappa = -`sector_markup_adjustment`. A value of zero or above keeps the original rule.

### Configuration files
The `.lsd` files in the root of the repository are the original ones. They do not contain the policy parameters and variables, so they do not run with the code of this branch. A configuration for this branch needs:
* the parameters listed above in the GOVERNMENT object
* firm parameters `firm_pol_eligible`, `firm_pol_leader`, `firm_pol_entrant`, `firm_pol_constrained` and the sector parameter `sector_pol_median_share`
* the variables defined in `fun_policy.h`
* 2 lags of `Government_Subsidy_Expenses`, 12 lags of `Firm_Effective_Orders` and 8 lags of `Sector_Effective_Orders`

### Commits of the extension
| Commit | Content |
| --- | --- |
| `502f539`, `df25f92` | stability guards and logic fixes |
| `971f7e8` | capital subsidy, clawback, dividend freeze, outcome variables |
| `1f87d8a`, `f3c0f1b` | public procurement rules, tax financing of the subsidy |
| `286e132` | production plan of capital goods firms |
| `7abd00b` | Kaleckian markup rule |

## WHAT'S NEW?

Introduction of Banking System
* N number of Bank Agents
* Basileia-type Regulatory Rule
* Financial Fragility Sensitivity

Endogeneization of Firm's and Classes Financial Decisions
* Desired Debt Rate
* Liquidity Preference

Introduction of Financial Costs to Firms

Introduction of Interest Rate Structure
* Basic Interest Rate Following Possible Monetary Policy Rules
* Deposits Spread
* Short-Term Loans Spread
* Long-Term Loans Spread
* Individual Risk-Premium

Introduction of Some Analysis Variables
* Firm's Financial Positions (Hedge, Speculative, Ponzi)
* Bankrupt events counter
* Bank and Financial Sector Variables

For more information on previous versions: <https://thttnn.github.io/MMM_CORE/>

### BANKING SYSTEM:
The banking system is composed by a pre-determined number of banks, which collect deposits from firms and income classes and provide loans to them. 
The number of banks is fixed and they all start equally.
Firm-bank relationships are determined randomly at the beginning of the simulation run, but after, the probability is weighted by bank's market-share.
Firm-bank relationships are fixed for the simulation run.
Income classes deposits, interest and loans are distributed to banks by market-share.
Banks have a limit to total credit based on basileia-type regulatory rule, net worth and individual financial fragility sensitivities.
However, credit rationing affects bank's competitiveness negativelly, as well as defaulted loans. 

### INTEREST RATE STRUCTURE:
Banks set deposits and short-term interest rates by simply applying a markup or markdown on basis interest rate.
Long-term interest rates are adjusted by bank's market-share. Therefore, the higher the concentration, higher is the average long-term rate.
Basic Interest Rate depends on the monetary policy rule.

### FIRM'S FINANCIAL DECISIONS:
Firms can adjust (or not) desired debt rate and liquidity preference (as a share of capital) based on net profits growth.
Firms can adjust extra amortization (or not) based on current and desired debt rate.
Firms can incorporate (or not) financial costs to unit variable cost if current debt rate is higher than desired.
Income classes can also adjust desired debt rate and liquidity preference based on net income growth.


