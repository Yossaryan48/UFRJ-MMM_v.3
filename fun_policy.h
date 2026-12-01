/*******************************************************************************
INDUSTRIAL POLICY INSTRUMENTS (thesis extension)

All policy parameters live in the GOVERNMENT object. With pol_begin = -1 (default)
every variable in this file is zero or equal to its baseline counterpart, so the
model reproduces the baseline.

Implemented in this file:
- capital subsidy (rate, qualification rule H/L/D with frozen median, additionality, clawback)
- firm level effective profit distribution rate (dividend freeze)
- financing of the subsidy: pol_financing 0 = deficit (D0), 1 = indirect tax (D1), 2 = direct tax on the class with the highest profit share (D2)
- public procurement: pol_proc_rule 0 = off, 1 = leaders (L), 2 = quality over price (QP), 3 = catalytic (KAT)
- outcome variables (CR4, top decile profit share, weighted markup, Lerner, near-exit share, subsidy HHI)
- retained profit coverage of financial obligations (control variable)

NOT implemented yet:
- procurement with extra demand equal to the cost of the subsidy
- direct channel from the instruments to the markup rule
- subsidy on the price of the capital good
*******************************************************************************/


/*****QUALIFICATION*****/

EQUATION("Sector_Policy_Qualification")
/*
Sector variable. Runs once, in period pol_begin-1.
Freezes the median market share of the sector and writes the firm flags:
firm_pol_eligible (subsidy rule: 0 = all firms, 1 = share above median, 2 = share below median)
firm_pol_leader   (largest firms, share of firms given by pol_proc_top_share)
firm_pol_entrant  (reset to zero for incumbents)
Returns 1 in the period it runs, 0 otherwise.
*/
	v[0]=VS(government, "pol_begin");
	v[9]=0;
	if(v[0]!=-1 && t==v[0]-1)
	{
		int pq_n=0, pq_a, pq_b, pq_l;
		double pq_sh[3000], pq_tmp, pq_med, pq_thr;
		CYCLE(cur, "FIRMS")
		{
			if(pq_n<3000)
			{
				pq_sh[pq_n]=VS(cur, "Firm_Market_Share");
				pq_n++;
			}
		}
		for(pq_a=1; pq_a<pq_n; pq_a++)							//insertion sort, ascending
		{
			pq_tmp=pq_sh[pq_a];
			pq_b=pq_a-1;
			while(pq_b>=0 && pq_sh[pq_b]>pq_tmp)
			{
				pq_sh[pq_b+1]=pq_sh[pq_b];
				pq_b--;
			}
			pq_sh[pq_b+1]=pq_tmp;
		}
		if(pq_n>0)
		{
			if(pq_n%2==1)
				pq_med=pq_sh[pq_n/2];
			else
				pq_med=(pq_sh[pq_n/2-1]+pq_sh[pq_n/2])/2;
			v[1]=VS(government, "pol_proc_top_share");
			pq_l=(int)(v[1]*pq_n+0.5);							//number of leaders
			if(pq_l<1)
				pq_l=1;
			if(pq_l>pq_n)
				pq_l=pq_n;
			pq_thr=pq_sh[pq_n-pq_l];							//smallest share among the leaders
			WRITE("sector_pol_median_share", pq_med);
			v[2]=VS(government, "pol_subsidy_rule");
			CYCLE(cur, "FIRMS")
			{
				v[3]=VS(cur, "Firm_Market_Share");
				v[4]=1;											//rule 0 (H): every firm
				if(v[2]==1)										//rule 1 (L): leaders
					v[4]=(v[3]>pq_med)? 1 : 0;
				if(v[2]==2)										//rule 2 (D): dispersed
					v[4]=(v[3]<pq_med)? 1 : 0;
				WRITES(cur, "firm_pol_eligible", v[4]);
				WRITES(cur, "firm_pol_leader", (v[3]>=pq_thr)? 1 : 0);
				WRITES(cur, "firm_pol_entrant", 0);
			}
		}
		v[9]=1;
	}
RESULT(v[9])


/*****CAPITAL SUBSIDY*****/

EQUATION("Firm_Subsidy_Gross")
/*
Firm variable. Gross capital subsidy: subsidy rate times desired investment expenses.
Also writes:
Firm_Subsidy_Additional = part of the subsidy that covers the financing gap (desired investment minus internal funds minus new loans)
Firm_Subsidy_Clawback   = share pol_clawback_rate of the non additional part, recovered by the government
Firm_Subsidy_Net        = gross minus clawback, added to the firm's total funds
Side tasks done here because this variable is computed for every firm in every period:
- firm_pol_constrained: 1 if, in the firm's last investment decision before the policy, desired investment was above available funds
- firms born in or after the qualification period are qualified against the frozen median, firm_pol_entrant stores their date of birth
*/
	v[0]=VS(government, "pol_begin");
	v[1]=VS(government, "pol_subsidy_rate");
	v[2]=VS(government, "pol_target_sector");
	v[3]=VS(government, "pol_clawback_rate");
	v[10]=v[11]=v[12]=v[13]=0;
	if(v[0]!=-1)
	{
		v[19]=V("Sector_Policy_Qualification");					//makes sure the median is frozen before it is used
		v[4]=V("Firm_Desired_Investment_Expenses");
		v[5]=V("Firm_Internal_Funds");
		v[6]=V("Firm_Effective_Loans");
		v[7]=V("firm_date_birth");
		v[8]=V("sector_investment_frequency");
		
		v[9]=0;													//is the firm's sector targeted?
		if(v[2]==0)
			v[9]=1;
		if(v[2]==1 && V("id_consumption_goods_sector")==1)
			v[9]=1;
		if(v[2]==2 && V("id_capital_goods_sector")==1)
			v[9]=1;
		if(v[2]==3 && V("id_intermediate_goods_sector")==1)
			v[9]=1;
		
		if(t<v[0] && t>=v[0]-v[8] && v[4]>0)					//last investment decision before the policy
			WRITE("firm_pol_constrained", (v[4]>v[5]+v[6])? 1 : 0);
		
		if(v[7]>=v[0]-1 && V("firm_pol_entrant")!=v[7])			//entrant not yet qualified (copied flags are not valid)
		{
			v[14]=VS(government, "pol_subsidy_rule");
			v[15]=V("sector_pol_median_share");
			v[16]=V("Firm_Market_Share");
			v[17]=1;
			if(v[14]==1)
				v[17]=(v[16]>v[15])? 1 : 0;
			if(v[14]==2)
				v[17]=(v[16]<v[15])? 1 : 0;
			WRITE("firm_pol_eligible", v[17]);
			WRITE("firm_pol_leader", 0);
			WRITE("firm_pol_constrained", 0);
			WRITE("firm_pol_entrant", v[7]);
		}
		
		if(t>=v[0] && v[1]>0 && v[9]==1 && v[4]>0 && V("firm_pol_eligible")==1)
		{
			v[10]=v[1]*v[4];									//gross subsidy
			v[18]=max(0, v[4]-v[5]-v[6]);						//financing gap before the subsidy
			v[11]=min(v[10], v[18]);							//additional part
			v[12]=v[3]*(v[10]-v[11]);							//clawback on the non additional part
			v[13]=v[10]-v[12];									//net subsidy
		}
	}
	WRITE("Firm_Subsidy_Additional", v[11]);
	WRITE("Firm_Subsidy_Clawback", v[12]);
	WRITE("Firm_Subsidy_Net", v[13]);
RESULT(v[10])

EQUATION_DUMMY("Firm_Subsidy_Additional", "Firm_Subsidy_Gross")
EQUATION_DUMMY("Firm_Subsidy_Clawback", "Firm_Subsidy_Gross")
EQUATION_DUMMY("Firm_Subsidy_Net", "Firm_Subsidy_Gross")


EQUATION("Firm_Effective_Distribution_Rate")
/*
Firm variable. Profit distribution rate used in Firm_Net_Profits.
Equals the sector rate, except for subsidy beneficiaries after the policy begins:
sector rate times (1 - pol_freeze_share).
Firms born in or after the qualification period always use the sector rate.
*/
	v[0]=V("sector_profits_distribution_rate");
	v[1]=VS(government, "pol_begin");
	v[6]=v[0];
	if(v[1]!=-1 && t>=v[1])
	{
		v[2]=VS(government, "pol_freeze_share");
		v[3]=VS(government, "pol_subsidy_rate");
		v[4]=VS(government, "pol_target_sector");
		v[5]=V("firm_date_birth");
		v[9]=0;
		if(v[4]==0)
			v[9]=1;
		if(v[4]==1 && V("id_consumption_goods_sector")==1)
			v[9]=1;
		if(v[4]==2 && V("id_capital_goods_sector")==1)
			v[9]=1;
		if(v[4]==3 && V("id_intermediate_goods_sector")==1)
			v[9]=1;
		if(v[2]>0 && v[3]>0 && v[9]==1 && v[5]<v[1]-1 && V("firm_pol_eligible")==1)
			v[6]=v[0]*(1-min(1, v[2]));
	}
RESULT(v[6])


EQUATION("Firm_Retained_Coverage")
/*
Firm variable for analysis (control for the dividend freeze).
Retained share of operating profit over financial obligations.
Capped at 100. Equals 100 when the firm has no financial obligations.
The original Firm_Financial_Position is not changed.
*/
	v[0]=V("Firm_Net_Revenue");
	v[1]=V("Firm_Effective_Production");
	v[2]=V("Firm_Variable_Cost");
	v[3]=V("Firm_Effective_Distribution_Rate");
	v[4]=V("Firm_Financial_Obligations");
	v[5]=(1-v[3])*(v[0]-v[1]*v[2]);
	if(v[4]>0)
		v[6]=min(100, v[5]/v[4]);
	else
		v[6]=100;
RESULT(v[6])


/*****GOVERNMENT ACCOUNTING OF THE SUBSIDY*****/

EQUATION("Government_Subsidy_Gross")
/*
Sum of gross subsidies paid to firms. Also writes the sum of clawbacks.
*/
	v[0]=0;
	v[1]=0;
	CYCLES(country, cur, "SECTORS")
	{
		CYCLES(cur, cur1, "FIRMS")
		{
			v[0]=v[0]+VS(cur1, "Firm_Subsidy_Gross");
			v[1]=v[1]+VS(cur1, "Firm_Subsidy_Clawback");
		}
	}
	WRITE("Government_Subsidy_Clawback", v[1]);
RESULT(v[0])

EQUATION_DUMMY("Government_Subsidy_Clawback", "Government_Subsidy_Gross")


EQUATION("Government_Subsidy_Expenses")
/*
Net government expense with subsidies. It is outside the fiscal rule and enters Government_Nominal_Result.
*/
	v[0]=V("Government_Subsidy_Gross");
	v[1]=V("Government_Subsidy_Clawback");
RESULT(v[0]-v[1])


EQUATION("Government_Accumulated_Subsidy")
RESULT(CURRENT + V("Government_Subsidy_Expenses"))


EQUATION("Government_Policy_Tax_Rate")
/*
Government variable. Additional tax rate that pays for the net subsidy expense of the previous period.
pol_financing
0--> deficit (D0): the rate is zero
1--> indirect tax (D1): rate added to the indirect tax rate of every firm = last period subsidy expense over current total revenue of firms
2--> direct tax (D2): rate applied to the wage and distributed profit income of the class with the highest profit share = last period subsidy expense over that income
The tax collected in the current period equals the subsidy expense of the previous period (unless the rate hits the cap of 1).
Firm_Net_Revenue calls this variable only in D1 and Class_Nominal_Disposable_Income only in D2, which avoids a circular reference.
*/
	v[0]=V("pol_begin");
	v[1]=V("pol_financing");
	v[9]=0;
	if(v[0]!=-1 && t>v[0] && (v[1]==1 || v[1]==2))
	{
		v[2]=VL("Government_Subsidy_Expenses", 1);
		if(v[2]>0)
		{
			v[3]=0;
			if(v[1]==1)
			{
				CYCLES(country, cur, "SECTORS")
					v[3]=v[3]+SUMS(cur, "Firm_Revenue");
			}
			else
			{
				v[4]=-1;
				cur1=NULL;
				CYCLES(country, cur, "CLASSES")
				{
					v[5]=VS(cur, "class_profit_share");
					if(v[5]>v[4])
					{
						v[4]=v[5];
						cur1=cur;
					}
				}
				if(cur1!=NULL)
				{
					v[6]=VS(country, "Country_Distributed_Profits");
					v[7]=VS(country, "Country_Total_Wages");
					v[8]=VS(cur1, "class_wage_share");
					v[3]=max(0, (v[6]*v[4]+v[7]*v[8]));
				}
			}
			if(v[3]>0)
				v[9]=min(1, v[2]/v[3]);
		}
	}
RESULT(v[9])


/*****PUBLIC PROCUREMENT*****/

EQUATION("Sector_Government_Real_Demand")
/*
Sector variable. Real government demand of the sector that is allocated by the procurement rule (the procurement pool).
It is the share pol_proc_share of real government demand for the goods of the sector:
government consumption for the consumption goods sector, government investment for the capital goods sector, government inputs for the intermediate goods sector.
Zero when procurement is off (pol_begin = -1, t < pol_begin, pol_proc_rule = 0, pol_proc_share = 0 or sector not targeted).
The sector is targeted according to pol_target_sector (0 = all sectors).
*/
	v[0]=VS(government, "pol_begin");
	v[9]=0;
	if(v[0]!=-1 && t>=v[0])
	{
		v[1]=VS(government, "pol_proc_rule");
		v[2]=VS(government, "pol_proc_share");
		v[3]=VS(government, "pol_target_sector");
		if((v[1]==1 || v[1]==2 || v[1]==3) && v[2]>0)
		{
			v[4]=0;												//nominal government demand for the sector
			v[5]=0;												//is the sector targeted?
			if(V("id_consumption_goods_sector")==1)
			{
				v[4]=VS(government, "Government_Effective_Consumption");
				if(v[3]==0 || v[3]==1)
					v[5]=1;
			}
			if(V("id_capital_goods_sector")==1)
			{
				v[4]=VS(government, "Government_Effective_Investment");
				if(v[3]==0 || v[3]==2)
					v[5]=1;
			}
			if(V("id_intermediate_goods_sector")==1)
			{
				v[4]=VS(government, "Government_Effective_Inputs");
				if(v[3]==0 || v[3]==3)
					v[5]=1;
			}
			v[6]=V("Sector_Avg_Price");
			if(v[5]==1 && v[6]>0 && v[4]>0)
			{
				v[7]=min(1, v[2])*v[4]/v[6];
				v[8]=V("Sector_Effective_Orders");
				v[9]=max(0, min(v[7], v[8]));					//the pool can not be larger than the orders of the sector
			}
		}
	}
RESULT(v[9])


EQUATION("Firm_Procurement_Weight")
/*
Firm variable. Weight of the firm in the allocation of the procurement pool. The weights of a sector sum to one.
When procurement is off the weight is the market share, so the allocation is the baseline one.
pol_proc_rule
1--> L: equal weights for the leaders flagged in the qualification period (firm_pol_leader), entrants excluded
2--> QP: quality over price, both of the previous period
3--> KAT: (1/max(market share of the previous period, pol_proc_kat_floor)) to the power pol_proc_kat_exponent
If no firm has a positive raw weight (for instance all leaders exited), the weight is the market share.
*/
	v[0]=V("Sector_Government_Real_Demand");
	v[1]=V("Firm_Market_Share");
	v[9]=v[1];
	if(v[0]>0)
	{
		v[2]=VS(government, "pol_proc_rule");
		v[3]=VS(government, "pol_begin");
		v[4]=VS(government, "pol_proc_kat_exponent");
		v[5]=VS(government, "pol_proc_kat_floor");
		if(v[5]<=0)
			v[5]=0.001;
		v[10]=0;												//sum of raw weights of the sector
		v[11]=0;												//raw weight of this firm
		CYCLES(PARENT, cur, "FIRMS")
		{
			v[12]=0;
			if(v[2]==1)
			{
				if(VS(cur, "firm_pol_leader")==1 && VS(cur, "firm_date_birth")<v[3]-1)
					v[12]=1;
			}
			if(v[2]==2)
			{
				v[13]=VLS(cur, "Firm_Quality", 1);
				v[14]=VLS(cur, "Firm_Price", 1);
				if(v[13]>0 && v[14]>0)
					v[12]=v[13]/v[14];
			}
			if(v[2]==3)
			{
				v[15]=VLS(cur, "Firm_Market_Share", 1);
				v[12]=pow(1/max(v[15], v[5]), v[4]);
			}
			v[10]=v[10]+v[12];
			if(cur==p)
				v[11]=v[12];
		}
		if(v[10]>0)
			v[9]=v[11]/v[10];
	}
RESULT(v[9])


EQUATION("Firm_Procurement_Orders")
/*
Firm variable. Orders received by the firm from the procurement pool: weight times pool. Zero when procurement is off.
*/
	v[0]=V("Sector_Government_Real_Demand");
	v[1]=0;
	if(v[0]>0)
		v[1]=V("Firm_Procurement_Weight")*v[0];
RESULT(v[1])


/*****OUTCOME VARIABLES*****/

EQUATION("Sector_CR4")
/*
Sum of the four largest market shares of the sector.
*/
	v[1]=v[2]=v[3]=v[4]=0;
	CYCLE(cur, "FIRMS")
	{
		v[0]=VS(cur, "Firm_Market_Share");
		if(v[0]>v[1])
		{
			v[4]=v[3]; v[3]=v[2]; v[2]=v[1]; v[1]=v[0];
		}
		else if(v[0]>v[2])
		{
			v[4]=v[3]; v[3]=v[2]; v[2]=v[0];
		}
		else if(v[0]>v[3])
		{
			v[4]=v[3]; v[3]=v[0];
		}
		else if(v[0]>v[4])
			v[4]=v[0];
	}
RESULT(v[1]+v[2]+v[3]+v[4])


EQUATION("Sector_Top_Decile_Profit_Share")
/*
Share of the sector's net profits earned by the top 10 per cent of firms ranked by market share (at least one firm).
Zero when total net profits of the sector are not positive.
*/
	v[9]=0;
	{
		int td_n=0, td_a, td_b, td_k, td_best;
		double td_sh[3000], td_pr[3000], td_tot=0, td_top=0;
		CYCLE(cur, "FIRMS")
		{
			if(td_n<3000)
			{
				td_sh[td_n]=VS(cur, "Firm_Market_Share");
				td_pr[td_n]=VS(cur, "Firm_Net_Profits");
				td_tot=td_tot+td_pr[td_n];
				td_n++;
			}
		}
		td_k=td_n/10;
		if(td_k<1)
			td_k=1;
		for(td_a=0; td_a<td_k && td_a<td_n; td_a++)				//pick the largest remaining share td_k times
		{
			td_best=-1;
			for(td_b=0; td_b<td_n; td_b++)
			{
				if(td_sh[td_b]>=0 && (td_best==-1 || td_sh[td_b]>td_sh[td_best]))
					td_best=td_b;
			}
			if(td_best!=-1)
			{
				td_top=td_top+td_pr[td_best];
				td_sh[td_best]=-1;								//mark as used
			}
		}
		if(td_tot>0)
			v[9]=td_top/td_tot;
	}
RESULT(v[9])


EQUATION("Sector_Sales_Weighted_Markup")
/*
Effective markup of the sector weighted by firm sales.
*/
	v[0]=0;
	v[1]=0;
	CYCLE(cur, "FIRMS")
	{
		v[2]=VS(cur, "Firm_Sales");
		v[3]=VS(cur, "Firm_Effective_Markup");
		v[0]=v[0]+v[2]*v[3];
		v[1]=v[1]+v[2];
	}
	v[4]= v[1]!=0? v[0]/v[1] : 0;
RESULT(v[4])


EQUATION("Sector_Lerner_Index")
/*
Market share weighted Lerner index: sum of share times (1 - 1/markup).
*/
	v[0]=0;
	CYCLE(cur, "FIRMS")
	{
		v[1]=VS(cur, "Firm_Market_Share");
		v[2]=VS(cur, "Firm_Effective_Markup");
		if(v[2]>0)
			v[0]=v[0]+v[1]*(1-1/v[2]);
	}
RESULT(v[0])


EQUATION("Sector_Near_Exit_Share")
/*
Share of firms with market share at or below 0.002, twice the exit threshold of 0.001.
*/
	v[0]=0;
	v[1]=0;
	CYCLE(cur, "FIRMS")
	{
		v[2]=VS(cur, "Firm_Market_Share");
		if(v[2]<=0.002)
			v[0]=v[0]+1;
		v[1]=v[1]+1;
	}
	v[3]= v[1]!=0? v[0]/v[1] : 0;
RESULT(v[3])


EQUATION("Sector_Subsidy_HHI")
/*
Concentration of gross subsidies among the firms of the sector (sum of squared shares). Zero when no subsidy is paid.
*/
	v[0]=0;
	v[1]=0;
	CYCLE(cur, "FIRMS")
	{
		v[2]=VS(cur, "Firm_Subsidy_Gross");
		v[0]=v[0]+v[2];
		v[1]=v[1]+v[2]*v[2];
	}
	v[3]= v[0]>0? v[1]/(v[0]*v[0]) : 0;
RESULT(v[3])
