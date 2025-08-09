# include "paper111.h"
# include <iostream>
# include <fstream>
# include <stdlib.h>
# include <math.h>
# include <conio.h>
# include <time.h>
# include <string.h>
using namespace std;
paper111::paper111()
{
    G = 5;//群体成员个数
    c = 1;//合作成本
    r = 2;//投资转化回报强度
    lamda = 1.5;
    epsilon = 0.5;
    tao = 0.9;
    K = 0.5;
    //P_government = 0.5;
    //P_report=0.5;
    //tao=0.5;
    A = new int* [M];
    A[0] = new int[M * M];
    for (int i = 1; i < M; i++)
        A[i] = A[i - 1] + M;
    if (A == NULL)
        exit(1);
    R = new double* [M];
    R[0] = new double[M * M];
    for (int i = 1; i < M; i++)
        R[i] = R[i - 1] + M;
    if (R == NULL)
        exit(1);
    H = new int* [M];
    H[0] = new int[M * M];
    for (int i = 1; i < M; i++)
        H[i] = H[i - 1] + M;
    if (H == NULL)
        exit(1);
    Report = new int* [M];
    Report[0] = new int[M * M];
    for (int i = 1; i < M; i++)
        Report[i] = Report[i - 1] + M;
    if (Report == NULL)
        exit(1);
    Pp = new int* [M];
    Pp[0] = new int[M * M];
    for (int i = 1; i < M; i++)
        Pp[i] = Pp[i - 1] + M;
    if (Pp == NULL)
        exit(1);
    ND = new int* [M];
    ND[0] = new int[M * M];
    for (int i = 1; i < M; i++)
        ND[i] = ND[i - 1] + M;
    if (ND == NULL)
        exit(1);
    NR = new int* [M];
    NR[0] = new int[M * M];
    for (int i = 1; i < M; i++)
        NR[i] = NR[i - 1] + M;
    if (NR == NULL)
        exit(1);
    E = new double* [M];
    E[0] = new double[M * M];
    for (int i = 1; i < M; i++)
        E[i] = E[i - 1] + M;
    if (E == NULL)
        exit(1);
}

paper111::~paper111()
{
    delete[]A;
    A = NULL;
    delete[]R;
    R = NULL;
    delete[]H;
    H = NULL;
    delete[]Report;
    Report = NULL;
    delete[]Pp;
    Pp = NULL;
    delete[]ND;
    ND = NULL;
    delete[]NR;
    NR = NULL;
    delete[]E;
    E = NULL;
}

void paper111::ini_s()//初始随机策略空间；
{
    double a1;
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < M; j++)
        {
            a1 = rand() / double(RAND_MAX);
            if (a1 <= 0.5)
                A[i][j] = 1;
            else
                A[i][j] = 0;
        }
    }
}

void paper111::individual_pay(int hh)
{
    int Lt, Rt, Tp, Bm, NC;
    double ra1, ra2;
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < M; j++)
        {
            Lt = j - 1; Rt = j + 1; Tp = i - 1; Bm = i + 1;
            if (i == 0)
                Tp = M - 1;
            if (i == (M - 1))
                Bm = 0;
            if (j == 0)
                Lt = M - 1;
            if (j == (M - 1))
                Rt = 0;
            NC = A[i][j] + A[Tp][j] + A[Bm][j] + A[i][Lt] + A[i][Rt];
            if (NC == G)
            {
                ND[i][j] = 0;
            }
            else
            {
                ND[i][j] = 1;
            }
            R[i][j] = NC * r * c / G;
            ra1 = rand() / double(RAND_MAX);
            ra2 = rand() / double(RAND_MAX);
            if (A[i][j] == 1)
            {
                if (ra1 <= P_report[hh])
                {
                    Report[i][j] = 1;
                    if (ra2 <= tao)
                        NR[i][j] = 1;
                    else
                        NR[i][j] = 0;
                }
                else
                {
                    Report[i][j] = 0;
                    NR[i][j] = 0;
                }
            }
            else
            {
                Report[i][j] = 0;
                NR[i][j] = 0;
            }
        }
    }
}

void paper111::punishm(int tt)
{
    int Lt, Rt, Tp, Bm, nr;//分别表示左邻居，右邻居，上邻居，下邻居；
    double ra;
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < M; j++)
        {
            Lt = j - 1; Rt = j + 1; Tp = i - 1; Bm = i + 1;
            if (i == 0)
                Tp = M - 1;
            if (i == (M - 1))
                Bm = 0;
            if (j == 0)
                Lt = M - 1;
            if (j == (M - 1))
                Rt = 0;
            nr = NR[i][j] + NR[Tp][j] + NR[Bm][j] + NR[i][Lt] + NR[i][Rt];
            ra = rand() / double(RAND_MAX);
            if ((nr >= 1) || (ra <= P_government[tt]))
            {
                Pp[i][j] = 1;
            }
            else
            {
                Pp[i][j] = 0;
            }
        }
    }
}

void paper111::total_payoff()
{
    int Lt, Rt, Tp, Bm;
    double endowment, C_cost, D_fine;
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < M; j++)
        {
            Lt = j - 1; Rt = j + 1; Tp = i - 1; Bm = i + 1;
            if (i == 0)
                Tp = M - 1;
            if (i == (M - 1))
                Bm = 0;
            if (j == 0)
                Lt = M - 1;
            if (j == (M - 1))
                Rt = 0;
            endowment = R[i][j] + R[Tp][j] + R[Bm][j] + R[i][Lt] + R[i][Rt];
            C_cost = A[i][j] * (G * c + epsilon * Report[i][j] * (ND[i][j] + ND[Tp][j] + ND[Bm][j] + ND[i][Lt] + ND[i][Rt]));
            D_fine = (1 - A[i][j]) * lamda * (Pp[i][j] + Pp[Tp][j] + Pp[Bm][j] + Pp[i][Lt] + Pp[i][Rt]);
            E[i][j] = endowment - C_cost - D_fine;
        }
    }
}

void paper111::strategy_update()
{
    int Xch, A1X, A1Y, A1;
    double piss, num_rrr;
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < M; j++)
        {
            Xch = 1 + rand() % 4;//生成1-4之间的随机整数
            if (Xch == 1)//如果Xch是1表示随机选出了个体(i,j)左边的邻居
            {
                if (j == 0)
                {
                    A1 = A[i][M - 1]; A1X = i; A1Y = M - 1;
                }//将左边邻居的策略存储在A1中//将左边邻居的行坐标存储在A1X里//将左边邻居的纵坐标存储在A1Y里
                else
                {
                    A1 = A[i][j - 1]; A1X = i; A1Y = j - 1;
                }
            }
            if (Xch == 2)//选了右边
            {
                if (j == (M - 1))
                {
                    A1 = A[i][0]; A1X = i; A1Y = 0;
                }
                else
                {
                    A1 = A[i][j + 1]; A1X = i; A1Y = j + 1;
                }
            }
            if (Xch == 3)//如果Xch是3表示随机选出了个体(i,j)上边的邻居
            {
                if (i == 0)
                {
                    A1 = A[M - 1][j]; A1X = M - 1; A1Y = j;
                }//将上边邻居的策略存储在A1中//将上边邻居的行坐标存储在A1X里//将上边邻居的纵坐标存储在A1Y里
                else
                {
                    A1 = A[i - 1][j]; A1X = i - 1; A1Y = j;
                }//将上边邻居的策略存储在A1中//将上边邻居的行坐标存储A1X在里//将上边邻居的纵坐标存储在A1Y里
            }
            if (Xch == 4)//选了下边
            {
                if (i == (M - 1))
                {
                    A1 = A[0][j]; A1X = 0; A1Y = j;
                }
                else
                {
                    A1 = A[i + 1][j]; A1X = i + 1; A1Y = j;
                }
            }
            piss = 1 / (1 + exp((E[i][j] - E[A1X][A1Y]) / K));//个体(i,j)在下次博弈中采取随机选出的邻居的策略的概率，费米更新准则
            num_rrr = rand() / double(RAND_MAX);
            if (num_rrr <= piss)
                H[i][j] = A1;
            else
                H[i][j] = A[i][j];
        }
    }
}
