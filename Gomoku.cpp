#include<iostream>
#include<windows.h>
#include<conio.h>
using namespace std;

void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOuput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(hOuput, scrn);
}

void sleep(int m)
{
    for(int j = 0; j < m * 21000; j++)
    {
    }
}

int Map2Dto1D(int ri,int ci)
{
    return (ri-1)*10+ci-1;
}

void init_array(char Field[])
{
   for(int i=0;i<=100;i++)
   {
       Field[i]=' ';
   }
}

void line_v()
{
    char ch='-';
    int row_s=3,row_e=23;

    for(int k=1;k<=6;k++)
    {
        for(int i=29;i<=67;i++)
        {
            gotoRowCol(row_s,i);
            cout << ch;
        }
        row_s+=2;

        for(int i=29;i<=67;i++)
        {
            gotoRowCol(row_e,i);
            cout << ch;
        }
        row_e-=2;
    }
}

void line_h()
{
    char ch='|';
    int col_s=28,col_e=68;

    for(int s=1;s<=6;s++)
    {
        for(int i=3;i<=23;i++)
        {
            gotoRowCol(i,col_s);
            cout << ch;
        }
        col_s+=4;

        for(int i=3;i<=23;i++)
        {
            gotoRowCol(i,col_e);
            cout << ch;
        }
        col_e-=4;
    }
}

void print_field(char Field[])
{
    for(int j=0;j<100;j++)
    {
        if(j%10==0)
        {
            cout << endl << endl;
            cout << "                              ";
        }

        cout << Field[j];
        cout << "   ";
    }

    line_h();
    line_v();
}

void turn_change(char &turn)
{
    switch(turn)
    {
        case 'X':
                turn='O';
                break;
        case 'O':
                turn='X';
    }
}

void Take_coordinates(int &ri,int &ci,char &turn)
{
    gotoRowCol(5,74);
    cout << "'" << turn << "'" << " Symbol Player Coordinates ";
    gotoRowCol(7,74);
    cout << "Row = " ;
    cin >> ri;
    gotoRowCol(8,74);
    cout << "Column = " ;
    cin >> ci;
}

bool check_legality(char Field[],int ri,int ci)
{
    if(ri<1 || ci<1 || ri>10 || ci>10)
    {
         gotoRowCol(10,78);
         cout << "Invalid Coordinates Enter Again";
         sleep(50000);
         return false;
    }
    int index=Map2Dto1D(ri,ci);
    if(Field[index]!=' ')
    {
         gotoRowCol(10,78);
         cout << "Invalid Coordinates Enter Again";
         sleep(50000);
         return false;
    }
    return true;
}

bool isdraw(char Field[])
{
    for(int ri=1;ri<=10;ri++)
    {
        for(int ci=1;ci<=10;ci++)
        {
            int index=Map2Dto1D(ri,ci);
            if(Field[index]==' ')
                return false;
        }
    }
    return true;
}

bool is_win(char Field[])
{
    int index,ri=1,ci,a=0,b=0;

    // For Horizontal Checking
    while(ri<=10)
    {
        for(ci=1;ci<=10;ci++)
        {
            index=Map2Dto1D(ri,ci);

            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
        }
        a=0;
        ri+=1;
    }

    // For Vertical Checking
    ri=1;
    ci=1;
    while(ci<=10)
    {
        for(ri=1;ri<=10;ri++)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
        }
        ci+=1;
        a=0;
    }

    // For Diagonals Checking
    // For Left diagonals Checking
    int row=1;
    ci=1;
    b=0; a=0;
    for(int repeat=1;repeat<=6;repeat++)
    {
        for(ri=row;ri<=10;ri++)
        {
            if(row==1)
            {
                ci=ri;
            }

            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            if(row!=1)
            {
                ci++;
            }
        }
        row+=1;
        ci=1;
    }

    // Left Diagonal Reverse
    row=10;
    ci=1;
    b=0; a=0;
    for(int repeat=1;repeat<=6;repeat++)
    {
        for(ri=row;ri>=1;ri--)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci++;
        }
        row-=1;
        ci=1;
    }

    // For Right Diagonals Checking
    a=0; b=0;
    row=1;
    ci=10;
    for(int repeat=1;repeat<=6;repeat++)
    {
        for(ri=row;ri<=10;ri++)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci-=1;
        }
        row+=1;
        ci=10;
    }

    // Right Diagonal Reverse
    a=0; b=0;
    row=10;
    ci=10;
    for(int repeat=1;repeat<=6;repeat++)
    {
        for(ri=row;ri>=1;ri--)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci-=1;
        }
        row-=1;
        ci=10;
    }

    // For Middle Diagonals Checking
    // Upper Diagonals Checking
    a=0; b=0;
    int col=2;
    for(int repeat=1;repeat<=6;repeat++)
    {
        ci=col;
        for(ri=1;ri<=5;ri++)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci+=1;
        }
        col+=1;
    }

    // Upper Diagonal Reverse
    a=0; b=0;
    col=9;
    for(int repeat=1;repeat<=6;repeat++)
    {
        ci=col;
        for(ri=1;ri<=5;ri++)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci-=1;
        }
        col-=1;
    }

    // Lower Diagonal Reverse
    a=0; b=0;
    col=2;
    for(int repeat=1;repeat<=6;repeat++)
    {
        ci=col;
        for(ri=10;ri>=5;ri--)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci+=1;
        }
        col+=1;
    }

    // Lower Diagonal Reverse (Second Set)
    a=0; b=0;
    col=9;
    for(int repeat=1;repeat<=6;repeat++)
    {
        ci=col;
        for(ri=10;ri>=5;ri--)
        {
            index=Map2Dto1D(ri,ci);
            if(Field[index]=='X')
            {
                a+=1;
                b=0;
            }
            else if(Field[index]=='O')
            {
                b+=1;
                a=0;
            }
            else
            {
                a=0;
                b=0;
            }
            if(a==5 || b==5)
            {
                return true;
            }
            ci-=1;
        }
        col-=1;
    }

    return false;
}

void Write_on_Field(char Field[],int ri,int ci,char turn)
{
    int index=Map2Dto1D(ri,ci);
    Field[index]=turn;
}

int main()
{
    char Field[100],turn='X';
    int ri,ci;

    init_array(Field);
    bool won=false;
    gotoRowCol(0,40);
    cout << "GOMOKU VERSION 11";

    cout << endl << endl;
    print_field(Field);

    do
    {
        cout << endl;
        do
        {
            Take_coordinates(ri,ci,turn);
        }
        while(check_legality(Field,ri,ci)==false);

        Write_on_Field(Field,ri,ci,turn);
        system("cls");
        gotoRowCol(0,40);
        cout << "GOMOKU VERSION 11";

        cout << endl << endl;
        print_field(Field);

        if(is_win(Field)==false)
            turn_change(turn);
                    else
            won = true;
    }
    while (isdraw(Field) == false && won == false);

    system("cls");
    gotoRowCol(0, 40);
    cout << "GOMOKU VERSION 11";
    cout << endl << endl;
    print_field(Field);

    if (won)
    {
        gotoRowCol(10, 80);
        cout << "'" << turn << "'" << " Symbol Player Win " << endl;
    }
    else
    {
        gotoRowCol(10, 80);
        cout << "Game Draw";
    }

    getch();
}


