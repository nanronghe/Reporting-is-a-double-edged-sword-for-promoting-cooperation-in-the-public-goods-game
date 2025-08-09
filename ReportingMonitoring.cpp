# include <iostream>
# include <fstream>
# include <stdlib.h>
# include <math.h>
# include <conio.h>
# include <time.h>
# include <string.h>
# include "paper111.h"
using namespace std;
const int N = 33000;//循环的轮次
const int nn = 3000;//取平均数的次数
const int M = 100;//网络结构的阶数
const int Numb = 3;//程序跑的次数
int main()
{
    srand(time(NULL));
    int times1 = 0;
    paper111 T;
    ofstream file1;
    file1.open("./Cooperator.txt");
    double g1 = 0;
    double k1 = 0;
    for (int tt = 0; tt < 41; tt++)//lamda
    {
        for (int hh = 0; hh < 41; hh++)//sigma
        {
            for (int th = 0; th < Numb; th++)
            {
                T.ini_s();//产生初始策略-1-0-1二维数组
                for (int t = 0; t < N; t++)
                {
                    T.individual_pay(hh);
                    T.punishm(tt);
                    T.total_payoff();
                    T.strategy_update();
                    for (int i = 0; i < M; i++)
                    {
                        memcpy(T.A[i], T.H[i], M * sizeof(int));//保存上一次的资源量和个体收益);//保存上一次的资源量和个体收益
                    }
                    if (t >= (N - nn))
                    {
                        if (t == (N - 1))
                        {
                            g1 = g1 / nn;
                        }
                        else
                        {
                            for (int i = 0; i < M; i++)
                            {
                                for (int j = 0; j < M; j++)
                                {
                                    g1 = g1 + T.A[i][j];
                                }
                            }
                        }
                    }
                    else
                    {
                        for (int i = 0; i < M; i++)
                        {
                            for (int j = 0; j < M; j++)
                            {
                                g1 = g1 + T.A[i][j];
                            }
                        }
                        if (g1 == M * M)
                        {
                            break;
                        }
                        else if (g1 == 0)
                        {
                            break;
                        }
                        else
                        {
                            g1 = 0;
                        }
                    }
                }
                k1 = k1 + g1 / (Numb * M * M);
                g1 = 0;
            }
            file1 << k1 << " ";
            k1 = 0;
        }
        times1++;
        cout << times1 << endl;
        file1 << endl;
    }
    file1.close();
    return 0;
}
